#pragma once
#include "sdk/sdk.h"

typedef void (*ClientCreateMoveFn)(void *client, int sequence_number, float input_sample_frametime, unsigned char active);
typedef void (*ApplyMouseFn)(void *input, QAngle *viewangles, CUserCmd *cmd, float mouse_x, float mouse_y);
typedef void (*ControllerMoveFn)(void *input, float frametime, CUserCmd *cmd);
typedef void (*CheckParametersFn)(CGameMovement *movement);
typedef void (*Cbuf_AddTextFn)(const char *cmd);
typedef void (*PaintTraverseFn)(void *panel, uintptr_t vguiPanel, unsigned char forceRepaint, unsigned char allowForce);

extern ClientCreateMoveFn oClientCreateMove;
extern ApplyMouseFn oApplyMouse;
extern ControllerMoveFn oControllerMove;
extern CheckParametersFn oCheckParameters;
extern Cbuf_AddTextFn oCbuf_AddText;
extern PaintTraverseFn oPaintTraverse;

void Hooked_ClientCreateMove(void *client, int sequence_number, float input_sample_frametime, unsigned char active);
void Hooked_ApplyMouse(void *input, QAngle *viewangles, CUserCmd *cmd, float mouse_x, float mouse_y);
void Hooked_ControllerMove(void *input, float frametime, CUserCmd *cmd);
void Hooked_CheckParameters(CGameMovement *movement);
void Hooked_Cbuf_AddText(const char *cmd);
void Hooked_PaintTraverse(void *panel, uintptr_t vguiPanel, unsigned char forceRepaint, unsigned char allowForce);
