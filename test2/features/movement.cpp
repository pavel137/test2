#include "features/movement.h"
#include "core/globals.h"
#include "sdk/math.h"
#include <algorithm>

namespace
{
	constexpr float MAX_STRAFE_ANGLE = 4.2f;
	constexpr float MAX_WALL_ANGLE = 0.8f;
	constexpr float SPEED_THRESHOLD = 250.0f;
	constexpr float MAX_AIR_GAIN = 31.0f;

	Vector s_oldVelocity(0.0f, 0.0f, 0.0f);
	CUserCmd s_oldCmd;
	DWORD s_oldButtons = 0;
	float s_mouseX = 0.0f;

	void AirAccelerate(Vector &velocity, const Vector &wishDir, float wishSpeed, float accel, float frameTime, bool halfAccel)
	{
		float wishSpd = wishSpeed;
		if (wishSpd > 30.0f)
		{
			wishSpd = 30.0f;
		}

		float currentSpeed = velocity.Dot(wishDir);
		float addSpeed = wishSpd - currentSpeed;
		if (addSpeed <= 0.0f)
		{
			return;
		}

		float accelSpeed = accel * wishSpeed * frameTime;
		if (accelSpeed > addSpeed)
		{
			accelSpeed = addSpeed;
		}
		if (halfAccel)
		{
			accelSpeed *= 0.5f;
		}

		velocity.x += accelSpeed * wishDir.x;
		velocity.y += accelSpeed * wishDir.y;
	}

	std::pair<float, bool> TraceWall(CBasePlayer *pLocal, const Vector &velocity, const Vector &wishDir, float wishSpeed, float sideMove)
	{
		Vector origin = pLocal->GetOrigin();
		float tickInterval = g_pGlobalVars->interval_per_tick;
		float airAccel = sv_airaccelerate->GetFloat();

		Vector newVelocity = velocity;
		AirAccelerate(newVelocity, wishDir, wishSpeed, airAccel, tickInterval, false);

		float height = roundf((pLocal->GetViewOffset().z - 2.0f) * 10.0f) / 10.0f;
		Vector mins(-16.0f, -16.0f, 0.0f);
		Vector maxs(16.0f, 16.0f, height);

		Ray_t ray;
		ray.Init(origin, origin + newVelocity * tickInterval * pLocal->GetLaggedMovementValue(), mins, maxs);

		trace_t trace{};
		CTraceFilterSimple filter(pLocal, COLLISION_GROUP_PLAYER_MOVEMENT);
		g_pEngineTrace->TraceRay(ray, MASK_PLAYERSOLID, &filter, &trace);

		float velocityYaw = VectorYaw(velocity);
		if (!trace.DidHit() || trace.plane.normal.z >= 0.7f)
		{
			return { velocityYaw, false };
		}

		newVelocity = velocity;
		AirAccelerate(newVelocity, wishDir, wishSpeed, airAccel, tickInterval, true);

		float wallYaw = AngleNormalize(VectorYaw(trace.plane.normal) + VectorYaw(wishDir) - VectorYaw(newVelocity));

		if (sideMove * AngleNormalize(velocityYaw - wallYaw) > 0.0f)
		{
			return { velocityYaw, false };
		}

		return { wallYaw, true };
	}

	void ApplyAutostrafe(CUserCmd *cmd, CBasePlayer *pLocal)
	{
		static QAngle oldAngles = cmd->viewangles;

		if (g_bAutostrafeEnabled && (cmd->buttons & IN_JUMP) && pLocal->GetMoveType() < MOVETYPE_FLY)
		{
			float strafeDir = s_mouseX != 0.0f ? s_mouseX : AngleNormalize(oldAngles.y - cmd->viewangles.y);

			if (strafeDir != 0.0f)
			{
				bool moveRight = strafeDir > 0.0f;
				cmd->buttons &= ~(IN_MOVELEFT | IN_MOVERIGHT);
				cmd->buttons |= moveRight ? IN_MOVERIGHT : IN_MOVELEFT;
				cmd->sidemove = moveRight ? 400.0f : -400.0f;
			}

			if (g_flOptiPower == 0.0f)
			{
				std::swap(cmd->viewangles, oldAngles);
				return;
			}
		}

		oldAngles = cmd->viewangles;
	}

	void ApplyBunnyhop(CUserCmd *cmd, CBasePlayer *pLocal)
	{
		static bool oldJump = false;

		if (!g_bBhopEnabled || !(cmd->buttons & IN_JUMP))
		{
			oldJump = false;
			return;
		}

		bool onGround = (pLocal->GetFlags() & FL_ONGROUND) != 0;
		if (onGround && !oldJump)
		{
			oldJump = true;
		}
		else
		{
			oldJump = false;
			if (pLocal->GetWaterLevel() <= 1 && pLocal->GetMoveType() != MOVETYPE_LADDER)
			{
				cmd->buttons &= ~IN_JUMP;
			}
		}
	}

	void ApplyOptimizer(float &mouseX, float frameTime, CBasePlayer *pLocal)
	{
		if (mouseX == 0.0f || (s_oldCmd.forwardmove == 0.0f && s_oldCmd.sidemove == 0.0f))
			return;

		QAngle angles(0, s_oldCmd.viewangles.y, 0);
		Vector forward, right;
		AngleVectors(angles, &forward, &right, nullptr);

		Vector wishDir = forward * s_oldCmd.forwardmove + right * s_oldCmd.sidemove;
		float wishSpeed = VectorNormalize(wishDir);
		if (!(s_oldVelocity.Dot(wishDir) < MAX_AIR_GAIN))
			return;

		Vector velocity = pLocal->GetVelocity();
		if (fabsf(velocity.x) < 0.001f) velocity.x = 0.0f;
		if (fabsf(velocity.y) < 0.001f) velocity.y = 0.0f;
		if (fabsf(velocity.z) < 0.001f) velocity.z = 0.0f;

		float speed = velocity.Length2D();
		float mYaw = m_yaw->GetFloat();
		float sens = sensitivity->GetFloat();

		auto [targetYaw, useWallYaw] = TraceWall(pLocal, velocity, wishDir, wishSpeed, s_oldCmd.sidemove);
		float yawDiff = AngleNormalize(targetYaw - VectorYaw(wishDir));
		float angleDiff = (yawDiff < 0.0f ? -90.0f : 90.0f) - yawDiff;

		float speedCoeff = g_flOptiPower == 1.0f ? 1.0f : fminf(speed / SPEED_THRESHOLD, 1.0f);
		float power = g_flOptiPower * speedCoeff;

		if (g_flOptiPower != 1.0f)
		{
			float absDiff = fabsf(angleDiff);

			if (absDiff > MAX_STRAFE_ANGLE)
			{
				power *= MAX_STRAFE_ANGLE / absDiff;
			}

			if (useWallYaw && absDiff > MAX_WALL_ANGLE)
			{
				power *= MAX_WALL_ANGLE / absDiff;
			}
		}

		frameTime *= RandomFloat(1.0f - g_flOptiRng, 1.0f + g_flOptiRng);
		float targetMouseX = angleDiff * frameTime * g_flOptiGain / mYaw / g_pGlobalVars->interval_per_tick * speedCoeff;

		if ((targetMouseX * mouseX) < 0.0f && power != 1.0f)
		{
			if (useWallYaw)
			{
				power *= (g_flOptiPower * g_flOptiPower) * 0.5f;
			}
			else if (!g_bAutostrafeEnabled)
			{
				power *= (g_flOptiPower * g_flOptiPower);
			}
		}

		power *= speedCoeff;
		mouseX = (targetMouseX * power) + (1.0f - power) * mouseX;
		mouseX = roundf(mouseX / sens) * sens;
	}
}

namespace Movement
{
	void OnCreateMove(CUserCmd *cmd, CBasePlayer *pLocal)
	{
		s_oldButtons = cmd->buttons;

		ApplyAutostrafe(cmd, pLocal);
		ApplyBunnyhop(cmd, pLocal);

		s_mouseX = 0.0f;
		s_oldCmd = *cmd;
		s_oldVelocity = pLocal->GetVelocity();
	}

	void OnApplyMouse(float &mouseX, float frameTime, CBasePlayer *pLocal)
	{
		s_mouseX += mouseX;

		if (!g_bOptimizerEnabled || !(s_oldButtons & IN_JUMP))
			return;

		if (!pLocal || pLocal->GetMoveType() > MOVETYPE_STEP)
			return;

		ApplyOptimizer(mouseX, frameTime, pLocal);
	}
}
