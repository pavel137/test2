#include "game/hooks.h"

#include <MinHook.h>

#include "features/commands.h"
#include "features/movement.h"
#include "features/trainer.h"
#include "offsets.h"
#include "utils.h"

namespace
{
	using ClientCreateMoveFn = void (*)(void *, int, float, unsigned char);
	using ApplyMouseFn = void (*)(void *, QAngle *, CUserCmd *, float, float);
	using ControllerMoveFn = void (*)(void *, float, CUserCmd *);
	using CheckParametersFn = void (*)(CGameMovement *);
	using CbufAddTextFn = void (*)(const char *);
	using PaintTraverseFn = void (*)(void *, std::uintptr_t, unsigned char, unsigned char);

	ClientCreateMoveFn s_clientCreateMove = nullptr;
	ApplyMouseFn s_applyMouse = nullptr;
	ControllerMoveFn s_controllerMove = nullptr;
	CheckParametersFn s_checkParameters = nullptr;
	CbufAddTextFn s_cbufAddText = nullptr;
	PaintTraverseFn s_paintTraverse = nullptr;

	void HookedCreateMove(void *client, int sequence_number, float input_sample_frametime, unsigned char active)
	{
		s_clientCreateMove(client, sequence_number, input_sample_frametime, active);

		CUserCmd *cmd = &Interfaces::input->m_pCommands[sequence_number % MULTIPLAYER_BACKUP];
		CVerifiedUserCmd *verified = &Interfaces::input->m_pVerifiedCommands[sequence_number % MULTIPLAYER_BACKUP];

		CBasePlayer *local = SDK::GetLocalPlayer();
		if (!local)
		{
			return;
		}

		Movement::OnCreateMove(cmd, local);
		Trainer::OnCreateMove(cmd, local);

		verified->m_cmd = *cmd;
		verified->m_crc = cmd->GetChecksum();
	}

	void HookedApplyMouse(void *input, QAngle *viewangles, CUserCmd *cmd, float mouse_x, float mouse_y)
	{
		float frameTime = std::min(Movement::inputFrameTime, *SDK::hostFrameTime);
		*SDK::hostFrameTime -= frameTime;

		Movement::OnApplyMouse(mouse_x, frameTime, SDK::GetLocalPlayer());

		s_applyMouse(input, viewangles, cmd, mouse_x, mouse_y);
	}

	void HookedCheckParameters(CGameMovement *movement)
	{
		if (movement->mv)
		{
			movement->mv->m_nOldButtons &= ~IN_JUMP;
		}

		if (Cvars::sv_airaccelerate->GetFloat() < 100.0f)
		{
			Cvars::sv_airaccelerate->SetFloatDirect(1000.0f);
		}

		s_checkParameters(movement);

		if (movement->mv)
		{
			Movement::maxSpeed = movement->mv->m_flMaxSpeed;
		}
	}

	void HookedControllerMove(void *input, float frametime, CUserCmd *cmd)
	{
		Movement::inputFrameTime = frametime;

		s_controllerMove(input, frametime, cmd);
	}

	void HookedCbufAddText(const char *cmd)
	{
		if (!cmd || Commands::OnCbufAddText(cmd))
		{
			return;
		}

		s_cbufAddText(cmd);
	}

	void HookedPaintTraverse(void *panel, std::uintptr_t vguiPanel, unsigned char forceRepaint, unsigned char allowForce)
	{
		s_paintTraverse(panel, vguiPanel, forceRepaint, allowForce);

		Trainer::OnPaintTraverse(vguiPanel);
	}
}

namespace Hooks
{
	bool Init()
	{
		void *createMove = (*reinterpret_cast<void ***>(Interfaces::client))[Offsets::createMoveIdx];
		void *paintTraverse = (*reinterpret_cast<void ***>(Interfaces::panel))[Offsets::paintTraverseIdx];
		void *checkParameters = (*reinterpret_cast<void ***>(Interfaces::gameMovement))[Offsets::checkParametersIdx];

		void *applyMouse = Utils::FindSignature(Offsets::clientDll, Offsets::applyMouseSig).As<void *>();
		void *controllerMove = Utils::FindSignature(Offsets::clientDll, Offsets::controllerMoveSig).As<void *>();
		void *cbufAddText = Utils::FindSignature(Offsets::engineDll, Offsets::cbufAddTextSig).As<void *>();

		if (!applyMouse || !controllerMove || !cbufAddText)
		{
			return false;
		}

		MH_Initialize();
		MH_CreateHook(createMove, &HookedCreateMove, reinterpret_cast<void **>(&s_clientCreateMove));
		MH_CreateHook(paintTraverse, &HookedPaintTraverse, reinterpret_cast<void **>(&s_paintTraverse));
		MH_CreateHook(checkParameters, &HookedCheckParameters, reinterpret_cast<void **>(&s_checkParameters));
		MH_CreateHook(applyMouse, &HookedApplyMouse, reinterpret_cast<void **>(&s_applyMouse));
		MH_CreateHook(controllerMove, &HookedControllerMove, reinterpret_cast<void **>(&s_controllerMove));
		MH_CreateHook(cbufAddText, &HookedCbufAddText, reinterpret_cast<void **>(&s_cbufAddText));
		return MH_EnableHook(MH_ALL_HOOKS) == MH_OK;
	}

	void Shutdown()
	{
		MH_DisableHook(MH_ALL_HOOKS);
		MH_Uninitialize();
	}
}
