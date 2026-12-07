#include "features/movement.h"

#include <algorithm>

#include "features/config.h"
#include "game/math.h"

namespace
{
	constexpr float MAX_STRAFE_ANGLE = 4.2f;
	constexpr float MAX_WALL_STRAFE_ANGLE = 0.8f;
	constexpr float SPEED_THRESHOLD = 250.0f;
	constexpr float MAX_AIR_GAIN = 31.0f;

	Vector s_oldVelocity;
	CUserCmd s_oldCmd;
	std::uint32_t s_oldButtons;
	float s_mouseX;

	void AirAccelerate(Vector &velocity, const Vector &wishDir, float wishSpeed, float accel, float frameTime, bool halfAccel)
	{
		float wishSpd = std::min(wishSpeed, 30.0f);

		float currentSpeed = velocity.Dot(wishDir);
		float addSpeed = wishSpd - currentSpeed;
		if (addSpeed <= 0.0f)
		{
			return;
		}

		float accelSpeed = std::min(accel * wishSpeed * frameTime, addSpeed);

		if (halfAccel)
		{
			accelSpeed *= 0.5f;
		}

		velocity.x += accelSpeed * wishDir.x;
		velocity.y += accelSpeed * wishDir.y;
	}

	std::pair<float, bool> GetTargetYaw(CBasePlayer *local, const Vector &velocity, const Vector &wishDir, float wishSpeed, float sideMove)
	{
		Vector origin = local->GetOrigin();
		float tickInterval = Interfaces::globalVars->interval_per_tick;
		float airAccel = Cvars::sv_airaccelerate->GetFloat();

		Vector newVelocity = velocity;
		AirAccelerate(newVelocity, wishDir, wishSpeed, airAccel, tickInterval, false);

		Ray_t ray;
		ray.Init(origin, origin + newVelocity * tickInterval * local->GetLaggedMovementValue(), local->GetMins(), local->GetMaxs());

		trace_t trace;
		CTraceFilterSimple filter(local, COLLISION_GROUP_PLAYER_MOVEMENT);
		Interfaces::engineTrace->TraceRay(ray, MASK_PLAYERSOLID, &filter, &trace);

		float velocityYaw = Math::VectorYaw(velocity);
		if (trace.fraction >= 1.0f || trace.allsolid || trace.plane.normal.z >= 0.7f)
		{
			return std::pair(velocityYaw, false);
		}

		newVelocity = velocity;
		AirAccelerate(newVelocity, wishDir, wishSpeed, airAccel, tickInterval, true);

		float wallYaw = Math::AngleNormalize(Math::VectorYaw(trace.plane.normal) + Math::VectorYaw(wishDir) - Math::VectorYaw(newVelocity));

		if (sideMove * Math::AngleNormalize(velocityYaw - wallYaw) > 0.0f)
		{
			return std::pair(velocityYaw, false);
		}

		return std::pair(wallYaw, true);
	}

	void ApplyAutoStrafe(CUserCmd *cmd, CBasePlayer *local)
	{
		static QAngle oldAngles = cmd->viewangles;

		if (Config::autoStrafeEnabled && (cmd->buttons & IN_JUMP) && local->GetMoveType() < MOVETYPE_FLY)
		{
			float strafeDir = s_mouseX != 0.0f ? s_mouseX : Math::AngleNormalize(oldAngles.y - cmd->viewangles.y);

			if (strafeDir != 0.0f)
			{
				float sideSpeed = Cvars::cl_sidespeed->GetFloat();
				cmd->buttons &= ~(IN_MOVELEFT | IN_MOVERIGHT);
				cmd->buttons |= strafeDir > 0.0f ? IN_MOVERIGHT : IN_MOVELEFT;
				cmd->sidemove = strafeDir > 0.0f ? sideSpeed : -sideSpeed;
			}

			if (Config::optiPower == 0.0f)
			{
				std::swap(cmd->viewangles, oldAngles);
				return;
			}
		}

		oldAngles = cmd->viewangles;
	}

	void ApplyBunnyhop(CUserCmd *cmd, CBasePlayer *local)
	{
		static bool oldJump = false;

		if (!Config::bhopEnabled || !(cmd->buttons & IN_JUMP))
		{
			oldJump = false;
			return;
		}

		bool onGround = (local->GetFlags() & FL_ONGROUND) != 0;
		if (onGround && !oldJump)
		{
			oldJump = true;
		}
		else
		{
			oldJump = false;
			if (local->GetWaterLevel() <= 1 && local->GetMoveType() != MOVETYPE_LADDER)
			{
				cmd->buttons &= ~IN_JUMP;
			}
		}
	}

	void ApplyOptimizer(float &mouseX, float frameTime, CBasePlayer *local)
	{
		if (mouseX == 0.0f || (s_oldCmd.forwardmove == 0.0f && s_oldCmd.sidemove == 0.0f))
		{
			return;
		}

		float mYaw = Cvars::m_yaw->GetFloat();
		if (mYaw == 0.0f)
		{
			return;
		}

		QAngle angles(0, s_oldCmd.viewangles.y, 0);
		Vector forward, right;
		Math::AngleVectors(angles, &forward, &right, nullptr);

		Vector wishDir = forward * s_oldCmd.forwardmove + right * s_oldCmd.sidemove;
		float wishSpeed = Math::VectorNormalize(wishDir);
		if (s_oldVelocity.Dot(wishDir) >= MAX_AIR_GAIN)
		{
			return;
		}

		Vector velocity = local->GetVelocity();
		if (std::abs(velocity.x) < 0.001f) velocity.x = 0.0f;
		if (std::abs(velocity.y) < 0.001f) velocity.y = 0.0f;
		if (std::abs(velocity.z) < 0.001f) velocity.z = 0.0f;

		float speed = velocity.Length2D();
		float sens = Cvars::sensitivity->GetFloat();

		auto [targetYaw, useWallYaw] = GetTargetYaw(local, velocity, wishDir, wishSpeed, s_oldCmd.sidemove);

		float yawDiff = Math::AngleNormalize(targetYaw - Math::VectorYaw(wishDir));
		float angleDiff = (yawDiff < 0.0f ? -90.0f : 90.0f) - yawDiff;

		float speedCoeff = Config::optiPower == 1.0f ? 1.0f : std::min(speed / SPEED_THRESHOLD, 1.0f);
		float power = Config::optiPower * speedCoeff;

		if (Config::optiPower != 1.0f)
		{
			float absDiff = std::abs(angleDiff);

			if (absDiff > MAX_STRAFE_ANGLE)
			{
				power *= MAX_STRAFE_ANGLE / absDiff;
			}

			if (useWallYaw && absDiff > MAX_WALL_STRAFE_ANGLE)
			{
				power *= MAX_WALL_STRAFE_ANGLE / absDiff;
			}
		}

		frameTime *= Math::RandomFloat(1.0f - Config::optiRng, 1.0f + Config::optiRng);
		float targetMouseX = angleDiff * frameTime * Config::optiGain / mYaw / Interfaces::globalVars->interval_per_tick * speedCoeff;

		if ((targetMouseX * mouseX) < 0.0f && power != 1.0f)
		{
			if (useWallYaw)
			{
				power *= (Config::optiPower * Config::optiPower) * 0.5f;
			}
			else if (!Config::autoStrafeEnabled)
			{
				power *= (Config::optiPower * Config::optiPower);
			}
		}

		power *= speedCoeff;
		mouseX = (targetMouseX * power) + (1.0f - power) * mouseX;
		mouseX = std::round(mouseX / sens) * sens;
	}
}

namespace Movement
{
	void OnCreateMove(CUserCmd *cmd, CBasePlayer *local)
	{
		s_oldButtons = cmd->buttons;

		ApplyAutoStrafe(cmd, local);
		ApplyBunnyhop(cmd, local);

		s_mouseX = 0.0f;
		s_oldCmd = *cmd;
		s_oldVelocity = local->GetVelocity();
	}

	void OnApplyMouse(float &mouseX, float frameTime, CBasePlayer *local)
	{
		s_mouseX += mouseX;

		if (!Config::optimizerEnabled || !(s_oldButtons & IN_JUMP))
		{
			return;
		}

		if (!local || local->GetMoveType() > MOVETYPE_STEP)
		{
			return;
		}

		ApplyOptimizer(mouseX, frameTime, local);
	}
}
