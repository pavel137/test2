#pragma once

#include "game/crc32.h"
#include "game/vector.h"
#include "game/netvars.h"

#include "client.h"
#include "cvars.h"
#include "input.h"
#include "trace.h"
#include "entity.h"
#include "vgui.h"

using CreateInterfaceFn = void *(*)(const char *pName, int *pReturnCode);

namespace Interfaces
{
	inline IBaseClientDLL *client = nullptr;
	inline IVEngineClient *engine = nullptr;
	inline IClientEntityList *entityList = nullptr;
	inline IEngineTrace *engineTrace = nullptr;
	inline ICvar *cvar = nullptr;
	inline ISurface *surface = nullptr;
	inline IPanel *panel = nullptr;
	inline IEngineTool *engineTool = nullptr;
	inline IServerTools *serverTools = nullptr;
	inline CGlobalVarsBase *globalVars = nullptr;
	inline CInput *input = nullptr;
	inline IServerGameDLL *serverGameDLL = nullptr;
#if defined (BUILD_CSS)
	inline IPlayerInfoManager *playerInfoManager = nullptr;
	inline CGameMovement *gameMovement = nullptr;
#elif defined (BUILD_MOMENTUM)
	inline IMemAlloc *memAlloc = nullptr;
#endif
}

namespace Cvars
{
	inline ConVar *sv_airaccelerate = nullptr;
	inline ConVar *sv_accelerate = nullptr;
	inline ConVar *sv_friction = nullptr;
	inline ConVar *sv_stopspeed = nullptr;
	inline ConVar *m_yaw = nullptr;
	inline ConVar *sensitivity = nullptr;
	inline ConVar *cl_sidespeed = nullptr;
}

namespace SDK
{
	bool Init();
	CBasePlayer *GetLocalPlayer();

	inline float *hostFrameTime = nullptr;
	inline TraceFilterSimpleCtorFn traceFilterSimpleCtor = nullptr;
}
