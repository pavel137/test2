#include "features/trainer.h"
#include "core/globals.h"
#include "sdk/math.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace
{
	constexpr float MIN_SPEED = 0.1f;
	constexpr float MAX_GAIN = 30.0f;

	struct StrafeSample
	{
		int widthPx;
		float gain;
	};

	std::array<StrafeSample, 400> s_history{};
	int s_screenWidth = 1;
	int s_screenHeight = 1;
}

namespace Trainer
{
	void Update(CUserCmd *cmd, CBasePlayer *pLocal)
	{
		float maxSpeed = g_flMaxSpeed;
		float tickInterval = g_pGlobalVars->interval_per_tick;
		float accelSpeed = maxSpeed * sv_accelerate->GetFloat() * tickInterval;
		bool onGround = (pLocal->GetFlags() & FL_ONGROUND) && !(cmd->buttons & IN_JUMP);
		Vector velocity = pLocal->GetVelocity();
		velocity.z = 0.0f;

		QAngle angles(0.0f, cmd->viewangles.y, 0.0f);
		Vector forward, right;
		AngleVectors(angles, &forward, &right, nullptr);

		Vector wishDir = forward * cmd->forwardmove + right * cmd->sidemove;
		float wishSpeed = VectorNormalize(wishDir);
		if (wishSpeed > maxSpeed)
		{
			wishSpeed = maxSpeed;
		}

		float maxGain = MAX_GAIN;
		float speed = velocity.Length2D();
		if (onGround && speed > MIN_SPEED && wishSpeed > MIN_SPEED)
		{
			float stopSpeed = sv_stopspeed->GetFloat();
			float friction = sv_friction->GetFloat() * tickInterval * pLocal->GetSurfaceFriction();
			float control = speed < stopSpeed ? stopSpeed : speed;
			float drop = control * friction;

			float maxControl = maxSpeed < stopSpeed ? stopSpeed : maxSpeed;
			maxGain = accelSpeed - maxControl * friction;

			float newSpeed = speed - drop;
			if (newSpeed < 0.0f)
			{
				newSpeed = 0.0f;
			}

			velocity *= newSpeed / speed;
			speed = velocity.Length2D();
		}

		float currentGain = velocity.Dot(wishDir);
		if (onGround && speed > MIN_SPEED)
		{
			float minSpeed = maxSpeed - accelSpeed;
			if (wishSpeed <= MIN_SPEED || speed < minSpeed || maxGain <= 0.0f)
			{
				maxGain = MAX_GAIN;
				currentGain = 0.0f;
			}
			else
			{
				currentGain -= minSpeed;
			}
		}

		float gain = currentGain;

		if (AngleNormalize(VectorYaw(velocity) - VectorYaw(wishDir)) < 0.0f)
		{
			gain = -gain;
		}

		if (fabsf(gain) > maxGain)
		{
			gain = copysign(maxGain, gain);
		}

		float maxWidth = s_screenWidth / 16.0f;
		int width = maxGain > 0.0f ? int(maxWidth * (gain / maxGain)) : 0;

		std::copy_backward(s_history.begin(), s_history.end() - 1, s_history.end());
		s_history.front() = { width, currentGain };
	}

	void Render()
	{
		if (!g_pEngineClient || !g_pEngineClient->IsInGame() || !g_bTrainerEnabled)
			return;

		g_pEngineClient->GetScreenSize(s_screenWidth, s_screenHeight);

		int centerX = s_screenWidth / 2 - 1;
		int sampleCount = int(s_history.size());
		int topY = s_screenHeight / 5 + 10;
		int bottomY = topY + sampleCount;

		for (int i = sampleCount - 1; i >= 0; --i)
		{
			StrafeSample &sample = s_history[i];
			bool loss = sample.gain < 0.0f;
			g_pSurface->DrawSetColor(loss ? 255 : 0, 100, loss ? 0 : 255, 127);

			if (sample.widthPx == 0)
				continue;

			int y = bottomY - 1 - i;
			int endX = centerX + sample.widthPx;
			if (sample.widthPx < 0)
			{
				g_pSurface->DrawFilledRect(endX, y, centerX, y + 1);
			}
			else
			{
				g_pSurface->DrawFilledRect(centerX, y, endX, y + 1);
			}
		}

		g_pSurface->DrawSetColor(0, 255, 0, 127);
		g_pSurface->DrawFilledRect(centerX - 1, topY, centerX + 1, bottomY);
	}
}
