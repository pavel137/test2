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
	using ApplyMouseFn = void (*)(void *, int, QAngle *, CUserCmd *, float, float);
	using MouseMoveFn = void (*)(void *, int, float, CUserCmd *);
	using CheckParametersFn = void (*)(CGameMovement *);
	using CbufAddTextFn = void (*)(int, const char *, int, int, int);
	using PaintTraverseFn = void (*)(void *, std::uintptr_t, unsigned char, unsigned char);

	ClientCreateMoveFn s_clientCreateMove = nullptr;
	ApplyMouseFn s_applyMouse = nullptr;
	MouseMoveFn s_mouseMove = nullptr;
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

	void HookedApplyMouse(void *input, int nSlot, QAngle *viewangles, CUserCmd *cmd, float mouse_x, float mouse_y)
	{
		float frameTime = std::min(Movement::inputFrameTime, *SDK::hostFrameTime);
		*SDK::hostFrameTime -= frameTime;

		Movement::OnApplyMouse(mouse_x, frameTime, SDK::GetLocalPlayer());

		s_applyMouse(input, nSlot, viewangles, cmd, mouse_x, mouse_y);
	}

	void HookedCheckParameters(CGameMovement *movement)
	{
		s_checkParameters(movement);

		if (movement->mv && movement->player && movement->player == SDK::GetLocalPlayer())
		{
			Movement::maxSpeed = movement->mv->m_flMaxSpeed;
		}
	}

	void HookedMouseMove(void *input, int nSlot, float frametime, CUserCmd *cmd)
	{
		Movement::inputFrameTime = frametime;

		s_mouseMove(input, nSlot, frametime, cmd);
	}

	void HookedCbufAddText(int eTarget, const char *pText, int cmdSource, int nTickDelay, int unk)
	{
		if (!pText || Commands::OnCbufAddText(pText))
		{
			return;
		}

		s_cbufAddText(eTarget, pText, cmdSource, nTickDelay, unk);
	}

	void HookedPaintTraverse(void *panel, std::uintptr_t vguiPanel, unsigned char forceRepaint, unsigned char allowForce)
	{
		Trainer::OnPaintTraverse(vguiPanel);

		s_paintTraverse(panel, vguiPanel, forceRepaint, allowForce);
	}
}

namespace Hooks
{
	bool Init()
	{
		void *createMove = (*reinterpret_cast<void ***>(Interfaces::client))[Offsets::createMoveIdx];
		void *paintTraverse = (*reinterpret_cast<void ***>(Interfaces::panel))[Offsets::paintTraverseIdx];

		void *applyMouse = Utils::FindSignature(Offsets::clientDll, Offsets::applyMouseSig).As<void *>();
		void *mouseMove = Utils::FindSignature(Offsets::clientDll, Offsets::mouseMoveSig).As<void *>();
		void *checkParameters = Utils::FindSignature(Offsets::serverDll, Offsets::checkParametersSig).As<void *>();

		void *cbufAddText = Utils::Address((*reinterpret_cast<std::uint8_t ***>(Interfaces::engine))[Offsets::clientCmdIdx])
			.Add(Offsets::cbufAddTextCall)
			.ResolveCallRel32()
			.As<void *>();

		if (!applyMouse || !mouseMove || !cbufAddText || !checkParameters)
		{
			return false;
		}

		MH_Initialize();
		MH_CreateHook(createMove, &HookedCreateMove, reinterpret_cast<void **>(&s_clientCreateMove));
		MH_CreateHook(paintTraverse, &HookedPaintTraverse, reinterpret_cast<void **>(&s_paintTraverse));
		MH_CreateHook(applyMouse, &HookedApplyMouse, reinterpret_cast<void **>(&s_applyMouse));
		MH_CreateHook(mouseMove, &HookedMouseMove, reinterpret_cast<void **>(&s_mouseMove));
		MH_CreateHook(cbufAddText, &HookedCbufAddText, reinterpret_cast<void **>(&s_cbufAddText));
		MH_CreateHook(checkParameters, &HookedCheckParameters, reinterpret_cast<void **>(&s_checkParameters));
		return MH_EnableHook(MH_ALL_HOOKS) == MH_OK;
	}

	void Shutdown()
	{
		MH_DisableHook(MH_ALL_HOOKS);
		MH_Uninitialize();
	}
}
