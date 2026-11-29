#include "minhook/include/MinHook.h"
#include "core/globals.h"
#include "hooks/hooks.h"
#include "utils/utils.h"
#include "sdk/sdk.h"

IEngineTrace *g_pEngineTrace = nullptr;
IVEngineClient *g_pEngineClient = nullptr;
IClientEntityList *g_pEntityList = nullptr;
IPlayerInfoManager *g_pPlayerInfoManager = nullptr;
ISurface *g_pSurface = nullptr;
IPanel *g_pPanel = nullptr;
IBaseClientDLL *g_pClient = nullptr;
CInput *g_pInput = nullptr;
CGlobalVars *g_pGlobalVars = nullptr;
ICvar *g_pCvar = nullptr;
IEngineTool *g_pEngineTool = nullptr;
CGameMovement *g_pGameMovement = nullptr;

float *g_pHostFrameTime = nullptr;

ConVar *sv_airaccelerate = nullptr;
ConVar *sv_accelerate = nullptr;
ConVar *sv_friction = nullptr;
ConVar *sv_stopspeed = nullptr;
ConVar *m_yaw = nullptr;
ConVar *sensitivity = nullptr;

ClientCreateMoveFn oClientCreateMove = nullptr;
ApplyMouseFn oApplyMouse = nullptr;
ControllerMoveFn oControllerMove = nullptr;
CheckParametersFn oCheckParameters = nullptr;
Cbuf_AddTextFn oCbuf_AddText = nullptr;
PaintTraverseFn oPaintTraverse = nullptr;

TraceFilterSimpleCtorFn g_pTraceFilterSimpleCtor = nullptr;
MsgFn Msg = nullptr;

bool g_bBhopEnabled = false;
bool g_bAutostrafeEnabled = false;
bool g_bOptimizerEnabled = false;
bool g_bTrainerEnabled = false;

float g_flOptiGain = 1.0f;
float g_flOptiPower = 0.0f;
float g_flOptiRng = 0.0f;

float g_flClientFrameTime = 0.0f;
float g_flMaxSpeed = 0.0f;

DWORD WINAPI StartAddress(LPVOID lpThreadParameter)
{
	HMODULE clientModule = nullptr;
	HMODULE engineModule = nullptr;
	HMODULE vstdlibModule = nullptr;
	HMODULE serverModule = nullptr;
	HMODULE surfaceModule = nullptr;
	HMODULE vgui2Module = nullptr;
	HMODULE tier0Module = nullptr;

	while (!(clientModule = GetModuleHandleA("client.dll")) ||
		   !(engineModule = GetModuleHandleA("engine.dll")) ||
		   !(serverModule = GetModuleHandleA("server.dll")) ||
		   !(vstdlibModule = GetModuleHandleA("vstdlib.dll")) ||
		   !(surfaceModule = GetModuleHandleA("vguimatsurface.dll")) ||
		   !(vgui2Module = GetModuleHandleA("vgui2.dll")) ||
		   !(tier0Module = GetModuleHandleA("tier0.dll")))
	{
		Sleep(100);
	}

	CreateInterfaceFn clientFactory = (CreateInterfaceFn)GetProcAddress(clientModule, "CreateInterface");
	CreateInterfaceFn engineFactory = (CreateInterfaceFn)GetProcAddress(engineModule, "CreateInterface");
	CreateInterfaceFn vstdlibFactory = (CreateInterfaceFn)GetProcAddress(vstdlibModule, "CreateInterface");
	CreateInterfaceFn serverFactory = (CreateInterfaceFn)GetProcAddress(serverModule, "CreateInterface");
	CreateInterfaceFn surfaceFactory = (CreateInterfaceFn)GetProcAddress(surfaceModule, "CreateInterface");
	CreateInterfaceFn vgui2Factory = (CreateInterfaceFn)GetProcAddress(vgui2Module, "CreateInterface");

	g_pEngineTrace = (IEngineTrace *)engineFactory("EngineTraceClient003", NULL);
	g_pClient = (IBaseClientDLL *)clientFactory("VClient017", NULL);
	g_pEngineClient = (IVEngineClient *)engineFactory("VEngineClient014", NULL);
	g_pEntityList = (IClientEntityList *)clientFactory("VClientEntityList003", NULL);
	g_pSurface = (ISurface *)surfaceFactory("VGUI_Surface030", NULL);
	g_pPanel = (IPanel *)vgui2Factory("VGUI_Panel009", NULL);
	g_pPlayerInfoManager = (IPlayerInfoManager *)serverFactory("PlayerInfoManager002", NULL);
	g_pGlobalVars = g_pPlayerInfoManager->GetGlobalVars();
	g_pCvar = (ICvar *)vstdlibFactory("VEngineCvar004", NULL);
	g_pEngineTool = (IEngineTool *)engineFactory("VENGINETOOL003", NULL);
	g_pGameMovement = (CGameMovement *)clientFactory("GameMovement001", NULL);

	void **clientVtable = *(void ***)g_pClient;
	void **panelVtable = *(void ***)g_pPanel;
	void **gameMovementVtable = *(void ***)g_pGameMovement;
	void **engineToolVtable = *(void ***)g_pEngineTool;

	g_pInput = *Address{ (uint8_t *)clientVtable[14] }.ResolveRel32(3).As<CInput **>();
	g_pHostFrameTime = Address{ (uint8_t *)engineToolVtable[35] }.ResolveRel32(4).As<float *>();

	sv_airaccelerate = g_pCvar->FindVar("sv_airaccelerate");
	sv_accelerate = g_pCvar->FindVar("sv_accelerate");
	sv_friction = g_pCvar->FindVar("sv_friction");
	sv_stopspeed = g_pCvar->FindVar("sv_stopspeed");
	m_yaw = g_pCvar->FindVar("m_yaw");
	sensitivity = g_pCvar->FindVar("sensitivity");

	void *clientCreateMove = clientVtable[21];
	void *panelPaintTraverse = panelVtable[41];
	void *checkParameters = gameMovementVtable[42];

	void *cbufAddText = FindSignature("engine.dll", "4C 8B DC 49 89 5B 08 49 89 6B 10 49 89 73 18 57 48 83 EC 70 48 8B 05 ? ? ? ? 48 8D 1D").As<void *>();
	void *applyMouse = FindSignature("client.dll", "48 8B C4 48 89 70 10 48 89 78 18 41 56").As<void *>();
	void *controllerMove = FindSignature("client.dll", "48 89 5C 24 08 57 48 83 EC 30 80").As<void *>();

	g_pTraceFilterSimpleCtor = FindSignature("client.dll", "48 8D 05 ? ? ? ? 48 89 51 08 48 89 01 48 8B C1 44 89 41 10").As<TraceFilterSimpleCtorFn>();

	if (!cbufAddText || !applyMouse || !controllerMove || !g_pTraceFilterSimpleCtor)
	{
		return 0;
	}

	MH_Initialize();
	MH_CreateHook(clientCreateMove, (LPVOID)Hooked_ClientCreateMove, (LPVOID *)&oClientCreateMove);
	MH_CreateHook(applyMouse, (LPVOID)Hooked_ApplyMouse, (LPVOID *)&oApplyMouse);
	MH_CreateHook(controllerMove, (LPVOID)Hooked_ControllerMove, (LPVOID *)&oControllerMove);
	MH_CreateHook(checkParameters, (LPVOID)Hooked_CheckParameters, (LPVOID *)&oCheckParameters);
	MH_CreateHook(cbufAddText, (LPVOID)Hooked_Cbuf_AddText, (LPVOID *)&oCbuf_AddText);
	MH_CreateHook(panelPaintTraverse, (LPVOID)Hooked_PaintTraverse, (LPVOID *)&oPaintTraverse);
	MH_EnableHook(MH_ALL_HOOKS);

	Msg = (MsgFn)GetProcAddress(tier0Module, "Msg");

	Msg("Bhop Multihack [03/28/17] (built for rogue)\n");

	return 0;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	if (fdwReason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(hinstDLL);
		CreateThread(nullptr, 0, StartAddress, nullptr, 0, nullptr);
	}
	else if (fdwReason == DLL_PROCESS_DETACH)
	{
		MH_DisableHook(MH_ALL_HOOKS);
		MH_Uninitialize();
	}
	return TRUE;
}
