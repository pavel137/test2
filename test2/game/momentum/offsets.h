#pragma once

namespace Offsets
{
	constexpr const char *clientDll = "client.dll";
	constexpr const char *engineDll = "engine.dll";
	constexpr const char *serverDll = "server.dll";
	constexpr const char *vstdlibDll = "vstdlib.dll";
	constexpr const char *surfaceDll = "vguimatsurface.dll";
	constexpr const char *vgui2Dll = "vgui2.dll";
	constexpr const char *tier0Dll = "tier0.dll";

	constexpr const char *engineTraceVer = "EngineTraceServer004";
	constexpr const char *clientVer = "VClient018";
	constexpr const char *engineClientVer = "VEngineClient015";
	constexpr const char *entityListVer = "VClientEntityList003";
	constexpr const char *surfaceVer = "VGUI_Surface031";
	constexpr const char *panelVer = "VGUI_Panel009";
	constexpr const char *cvarVer = "VEngineCvar007";
	constexpr const char *engineToolVer = "VENGINETOOL004";
	constexpr const char *serverToolsVer = "VSERVERTOOLS001";
	constexpr const char *serverGameDLLVer = "ServerGameDLL005";

	constexpr std::ptrdiff_t surfaceFriction = 0x17B0;

	constexpr std::size_t dataDescMapIdx = 13;
	constexpr std::size_t activateMouseIdx = 16;
	constexpr std::size_t createMoveIdx = 22;
	constexpr std::size_t hostFrameTimeIdx = 28;
	constexpr std::size_t paintTraverseIdx = 41;
	constexpr std::size_t clientCmdIdx = 41;
	constexpr std::size_t applyMouseIdx = 59;

	constexpr std::ptrdiff_t globalVars = 0x2C;
	constexpr std::ptrdiff_t cbufAddTextCall = 0x2D;

	constexpr const char *mouseMoveSig = "41 57 41 56 56 57 53 48 81 EC ? ? ? ? 44 0F 29 44 24 ? 0F 29 7C 24 ? 0F 29 74 24 ? 48 89 CE";
	constexpr const char *traceFilterSimpleCtorSig = "48 89 C8 4C 8D 15 ? ? ? ? 4C 89 10 48 89 50 08 44 89 40 10 4C 89 48 18 C3";
	constexpr const char *checkParametersSig = "56 57 48 83 EC ? 0F 29 7C 24 ? 0F 29 74 24 ? 48 8B 01 48 89 CE";

	constexpr const char *rootPanel = "SDK Root Panel";
}
