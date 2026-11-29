#pragma once
#include "sdk/sdk.h"

namespace Movement
{
	void OnCreateMove(CUserCmd *cmd, CBasePlayer *pLocal);
	void OnApplyMouse(float &mouseX, float frameTime, CBasePlayer *pLocal);
}
