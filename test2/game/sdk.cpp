#include "game/sdk.h"

#include <windows.h>

#include "offsets.h"

CTraceFilterSimple::CTraceFilterSimple(const void *passentity, int collisionGroup)
{
	SDK::traceFilterSimpleCtor(this, passentity, collisionGroup, nullptr);
}

#if defined (BUILD_MOMENTUM)
IMemAlloc *GetMemAlloc()
{
	return Interfaces::memAlloc;
}
#endif

namespace
{
	template <typename T>
	T *GetInterface(HMODULE module, const char *version)
	{
		CreateInterfaceFn factory = reinterpret_cast<CreateInterfaceFn>(GetProcAddress(module, "CreateInterface"));
		return static_cast<T *>(factory(version, nullptr));
	}
}

namespace SDK
{
	CBasePlayer *GetLocalPlayer()
	{
		CBasePlayer *local = Interfaces::entityList->GetClientEntity(Interfaces::engine->GetLocalPlayer());
#if defined (BUILD_CSS)
		return local;
#elif defined (BUILD_MOMENTUM)
		return Interfaces::serverTools->GetIServerEntity(local);
#endif
	}

	bool Init()
	{
		HMODULE clientModule = nullptr;
		HMODULE engineModule = nullptr;
		HMODULE vstdlibModule = nullptr;
		HMODULE serverModule = nullptr;
		HMODULE surfaceModule = nullptr;
		HMODULE vgui2Module = nullptr;
		HMODULE tier0Module = nullptr;

		while (!(clientModule = GetModuleHandleA(Offsets::clientDll)) ||
			!(engineModule = GetModuleHandleA(Offsets::engineDll)) ||
			!(serverModule = GetModuleHandleA(Offsets::serverDll)) ||
			!(vstdlibModule = GetModuleHandleA(Offsets::vstdlibDll)) ||
			!(surfaceModule = GetModuleHandleA(Offsets::surfaceDll)) ||
			!(vgui2Module = GetModuleHandleA(Offsets::vgui2Dll)) ||
			!(tier0Module = GetModuleHandleA(Offsets::tier0Dll)))
		{
			Sleep(100);
		}

		Interfaces::engineTrace = GetInterface<IEngineTrace>(engineModule, Offsets::engineTraceVer);
		Interfaces::client = GetInterface<IBaseClientDLL>(clientModule, Offsets::clientVer);
		Interfaces::engine = GetInterface<IVEngineClient>(engineModule, Offsets::engineClientVer);
		Interfaces::entityList = GetInterface<IClientEntityList>(clientModule, Offsets::entityListVer);
		Interfaces::surface = GetInterface<ISurface>(surfaceModule, Offsets::surfaceVer);
		Interfaces::panel = GetInterface<IPanel>(vgui2Module, Offsets::panelVer);
		Interfaces::cvar = GetInterface<ICvar>(vstdlibModule, Offsets::cvarVer);
		Interfaces::engineTool = GetInterface<IEngineTool>(engineModule, Offsets::engineToolVer);
		Interfaces::serverGameDLL = GetInterface<IServerGameDLL>(serverModule, Offsets::serverGameDLLVer);

		void **clientVtable = *reinterpret_cast<void ***>(Interfaces::client);
		void **engineToolVtable = *reinterpret_cast<void ***>(Interfaces::engineTool);

#if defined (BUILD_CSS)
		SDK::traceFilterSimpleCtor = Utils::FindSignature(Offsets::clientDll, Offsets::traceFilterSimpleCtorSig).As<TraceFilterSimpleCtorFn>();
		Interfaces::gameMovement = GetInterface<CGameMovement>(clientModule, Offsets::gameMovementVer);
		Interfaces::playerInfoManager = GetInterface<IPlayerInfoManager>(serverModule, Offsets::playerInfoVer);
		Interfaces::globalVars = Interfaces::playerInfoManager->GetGlobalVars();
#elif defined (BUILD_MOMENTUM)
		SDK::traceFilterSimpleCtor = Utils::FindSignature(Offsets::serverDll, Offsets::traceFilterSimpleCtorSig).As<TraceFilterSimpleCtorFn>();
		Interfaces::memAlloc = *reinterpret_cast<IMemAlloc **>(GetProcAddress(tier0Module, "g_pMemAlloc"));
		Interfaces::serverTools = GetInterface<IServerTools>(serverModule, Offsets::serverToolsVer);

		Interfaces::globalVars = *Utils::Address(static_cast<std::uint8_t *>(clientVtable[0]))
			.Add(Offsets::globalVars)
			.ResolveRel32(3)
			.As<CGlobalVarsBase **>();

		Interfaces::cvar->FindVar("m_rawinput")->SetValue(2);
#endif

		Interfaces::input = *Utils::Address(static_cast<std::uint8_t *>(clientVtable[Offsets::activateMouseIdx]))
			.ResolveRel32(3)
			.As<CInput **>();

		SDK::hostFrameTime = Utils::Address(static_cast<std::uint8_t *>(engineToolVtable[Offsets::hostFrameTimeIdx]))
			.ResolveRel32(4)
			.As<float *>();

		Cvars::sv_airaccelerate = Interfaces::cvar->FindVar("sv_airaccelerate");
		Cvars::sv_accelerate = Interfaces::cvar->FindVar("sv_accelerate");
		Cvars::sv_friction = Interfaces::cvar->FindVar("sv_friction");
		Cvars::sv_stopspeed = Interfaces::cvar->FindVar("sv_stopspeed");
		Cvars::m_yaw = Interfaces::cvar->FindVar("m_yaw");
		Cvars::sensitivity = Interfaces::cvar->FindVar("sensitivity");
		Cvars::cl_sidespeed = Interfaces::cvar->FindVar("cl_sidespeed");

		if (!SDK::traceFilterSimpleCtor)
		{
			return false;
		}

		return true;
	}
}
