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

	constexpr std::ptrdiff_t globalVars = 0x2C;
	constexpr std::ptrdiff_t cbufAddTextCall = 0x2D;

	constexpr const char *applyMouseSig = "41 57 41 56 56 57 55 53 48 83 EC 68 44 0F 29 4C 24 50 44 0F 29 44 24 40 0F 29 7C 24 30 0F 29 74 24 20 4C";
	constexpr const char *mouseMoveSig = "41 57 41 56 56 57 53 48 81 EC 80 00 00 00 44 0F 29 44 24 70 0F 29 7C 24 60 0F 29 74 24 50 48";
	constexpr const char *traceFilterSimpleCtorSig = "48 89 C8 4C 8D 15 ? ? ? ? 4C 89 10 48 89 50 08 44 89 40 10 4C";
	constexpr const char *checkParametersSig = "56 57 48 83 EC 68 0F 29 7C 24 50 0F 29 74 24 40 48 8B 01";

	constexpr const char *rootPanel = "SDK Root Panel";
}
