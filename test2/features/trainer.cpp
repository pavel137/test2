#include "features/trainer.h"

#include <algorithm>
#include <array>

#include "features/movement.h"
#include "features/config.h"
#include "game/math.h"
#include "offsets.h"

namespace
{
	constexpr float MIN_SPEED = 0.1f;
	constexpr float MAX_GAIN = 30.0f;
	constexpr int HISTORY_SIZE = 400;
	constexpr int GRAPH_TOP_OFFSET = 10;

	struct StrafeSample
	{
		float fraction;
		float gain;
	};

	std::array<StrafeSample, HISTORY_SIZE> s_history;

	void RecordSample(float currentGain, float maxGain, Vector velocity, Vector wishDir)
	{
		float fraction = maxGain > 0.0f ? std::clamp(currentGain / maxGain, -1.0f, 1.0f) : 0.0f;
		if (Math::AngleNormalize(Math::VectorYaw(velocity) - Math::VectorYaw(wishDir)) < 0.0f)
		{
			fraction = -fraction;
		}

		std::copy_backward(s_history.begin(), s_history.end() - 1, s_history.end());
		s_history.front() = StrafeSample(fraction, currentGain);
	}

	void DrawGraph(int screenWidth, int screenHeight)
	{
		int centerX = screenWidth / 2;
		int topY = screenHeight / 5 + GRAPH_TOP_OFFSET;
		int bottomY = topY + HISTORY_SIZE;
		float maxBarWidth = screenWidth / 16.0f;

		for (int i = 0; i < HISTORY_SIZE; i++)
		{
			StrafeSample &sample = s_history[i];
			int barWidth = static_cast<int>(maxBarWidth * sample.fraction);
			if (barWidth == 0)
			{
				continue;
			}

			if (sample.gain < 0.0f)
			{
				Interfaces::surface->DrawSetColor(255, 100, 0, 127);
			}
			else
			{
				Interfaces::surface->DrawSetColor(0, 100, 255, 127);
			}

			int y = bottomY - 1 - i;
			int endX = centerX + barWidth;
			auto [x0, x1] = std::minmax(centerX, endX);
			Interfaces::surface->DrawFilledRect(x0, y, x1, y + 1);
		}

		Interfaces::surface->DrawSetColor(0, 255, 0, 127);
		Interfaces::surface->DrawFilledRect(centerX - 1, topY, centerX + 1, bottomY);
	}
}

namespace Trainer
{
	void OnCreateMove(CUserCmd *cmd, CBasePlayer *local)
	{
		float maxSpeed = Movement::maxSpeed;
		float tickInterval = Interfaces::globalVars->interval_per_tick;
		float accelSpeed = maxSpeed * Cvars::sv_accelerate->GetFloat() * tickInterval * local->GetSurfaceFriction();
		bool onGround = (local->GetFlags() & FL_ONGROUND) && !(cmd->buttons & IN_JUMP);
		Vector velocity = local->GetVelocity();

		QAngle angles(0.0f, cmd->viewangles.y, 0.0f);
		Vector forward, right;
		Math::AngleVectors(angles, &forward, &right, nullptr);

		Vector wishDir = forward * cmd->forwardmove + right * cmd->sidemove;
		float wishSpeed = std::min(Math::VectorNormalize(wishDir), maxSpeed);

		float maxGain = MAX_GAIN;
		float speed = velocity.Length2D();
		if (onGround && speed > MIN_SPEED && wishSpeed > MIN_SPEED)
		{
			float stopSpeed = Cvars::sv_stopspeed->GetFloat();
			float friction = Cvars::sv_friction->GetFloat() * tickInterval * local->GetSurfaceFriction();
			float control = std::max(speed, stopSpeed);
			float drop = control * friction;

			float maxControl = std::max(maxSpeed, stopSpeed);
			maxGain = accelSpeed - maxControl * friction;

			float newSpeed = std::max(speed - drop, 0.0f);

			velocity *= newSpeed / speed;
			speed = newSpeed;
		}

		float currentGain = velocity.Dot(wishDir);
		if (onGround && speed > MIN_SPEED)
		{
			float minSpeed = maxSpeed - accelSpeed;
			if (wishSpeed > MIN_SPEED && speed >= minSpeed && maxGain > 0.0f)
			{
				currentGain -= minSpeed;
			}
			else
			{
				maxGain = MAX_GAIN;
				currentGain = 0.0f;
			}
		}

		RecordSample(currentGain, maxGain, velocity, wishDir);
	}

	void OnPaintTraverse(std::uintptr_t vguiPanel)
	{
		if (!Config::trainerEnabled || !Interfaces::engine->IsInGame())
		{
			return;
		}

		const char *panelName = Interfaces::panel->GetName(vguiPanel);
		if (!panelName || std::strcmp(panelName, Offsets::rootPanel))
		{
			return;
		}

		int screenWidth = 0;
		int screenHeight = 0;
		Interfaces::engine->GetScreenSize(screenWidth, screenHeight);
		DrawGraph(screenWidth, screenHeight);
	}
}
