#include "hooks/hooks.h"
#include "core/globals.h"
#include "features/commands.h"
#include "features/movement.h"
#include "features/trainer.h"

void Hooked_ClientCreateMove(void *client, int sequence_number, float input_sample_frametime, unsigned char active)
{
	oClientCreateMove(client, sequence_number, input_sample_frametime, active);

	CUserCmd *cmd = &g_pInput->m_pCommands[sequence_number % MULTIPLAYER_BACKUP];
	CVerifiedUserCmd *verified = &g_pInput->m_pVerifiedCommands[sequence_number % MULTIPLAYER_BACKUP];

	CBasePlayer *pLocal = g_pEntityList->GetClientEntity(g_pEngineClient->GetLocalPlayer());

	if (!pLocal)
		return;

	Movement::OnCreateMove(cmd, pLocal);
	Trainer::Update(cmd, pLocal);

	memcpy(&verified->m_cmd, cmd, sizeof(CUserCmd));
	verified->m_crc = cmd->GetChecksum();
}

void Hooked_ApplyMouse(void *input, QAngle *viewangles, CUserCmd *cmd, float mouse_x, float mouse_y)
{
	float frameTime = fminf(g_flClientFrameTime, *g_pHostFrameTime);
	*g_pHostFrameTime -= frameTime;

	CBasePlayer *pLocal = g_pEntityList->GetClientEntity(g_pEngineClient->GetLocalPlayer());

	Movement::OnApplyMouse(mouse_x, frameTime, pLocal);

	oApplyMouse(input, viewangles, cmd, mouse_x, mouse_y);
}

void Hooked_CheckParameters(CGameMovement *movement)
{
	CMoveData *mv = movement->mv;

	if (mv)
	{
		mv->m_nOldButtons &= ~IN_JUMP;
	}

	if (sv_airaccelerate->GetFloat() < 100.0f)
	{
		sv_airaccelerate->SetFloatDirect(1000.0f);
	}

	oCheckParameters(movement);

	if (movement->mv)
	{
		g_flMaxSpeed = movement->mv->m_flMaxSpeed;
	}
}

void Hooked_ControllerMove(void *input, float frametime, CUserCmd *cmd)
{
	g_flClientFrameTime = frametime;
	oControllerMove(input, frametime, cmd);
}

void Hooked_Cbuf_AddText(const char *cmd)
{
	if (!cmd || Commands::Handle(cmd))
		return;

	oCbuf_AddText(cmd);
}

void Hooked_PaintTraverse(void *panel, uintptr_t vguiPanel, unsigned char forceRepaint, unsigned char allowForce)
{
	oPaintTraverse(panel, vguiPanel, forceRepaint, allowForce);

	const char *panelName = g_pPanel->GetName(vguiPanel);
	if (panelName && strcmp(panelName, "CounterStrike Root Panel") == 0)
	{
		Trainer::Render();
	}
}
