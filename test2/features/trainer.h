#pragma once

#include "game/sdk.h"

namespace Trainer
{
	void OnCreateMove(CUserCmd *cmd, CBasePlayer *local);
	void OnPaintTraverse(std::uintptr_t vguiPanel);
}
