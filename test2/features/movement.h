#pragma once

#include "game/sdk.h"

namespace Movement
{
	inline float maxSpeed = 0.0f;
	inline float inputFrameTime = 0.0f;

	void OnCreateMove(CUserCmd *cmd, CBasePlayer *local);
	void OnApplyMouse(float &mouseX, float frameTime, CBasePlayer *local);
}
