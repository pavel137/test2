#pragma once
#include "sdk/sdk.h"

extern IEngineTrace *g_pEngineTrace;
extern IVEngineClient *g_pEngineClient;
extern IClientEntityList *g_pEntityList;
extern IPlayerInfoManager *g_pPlayerInfoManager;
extern ISurface *g_pSurface;
extern IPanel *g_pPanel;
extern IBaseClientDLL *g_pClient;
extern CInput *g_pInput;
extern CGlobalVars *g_pGlobalVars;
extern ICvar *g_pCvar;
extern IEngineTool *g_pEngineTool;

extern float *g_pHostFrameTime;

extern ConVar *sv_airaccelerate;
extern ConVar *sv_accelerate;
extern ConVar *sv_friction;
extern ConVar *sv_stopspeed;
extern ConVar *m_yaw;
extern ConVar *sensitivity;

typedef void (*MsgFn)(const char *pMsg, ...);
extern MsgFn Msg;

extern bool g_bBhopEnabled;
extern bool g_bAutostrafeEnabled;
extern bool g_bOptimizerEnabled;
extern bool g_bTrainerEnabled;

extern float g_flOptiGain;
extern float g_flOptiPower;
extern float g_flOptiRng;

extern float g_flClientFrameTime;
extern float g_flMaxSpeed;
