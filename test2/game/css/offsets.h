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

	constexpr const char *engineTraceVer = "EngineTraceClient003";
	constexpr const char *clientVer = "VClient017";
	constexpr const char *engineClientVer = "VEngineClient014";
	constexpr const char *entityListVer = "VClientEntityList003";
	constexpr const char *surfaceVer = "VGUI_Surface030";
	constexpr const char *panelVer = "VGUI_Panel009";
	constexpr const char *playerInfoVer = "PlayerInfoManager002";
	constexpr const char *cvarVer = "VEngineCvar004";
	constexpr const char *engineToolVer = "VENGINETOOL003";
	constexpr const char *gameMovementVer = "GameMovement001";
	constexpr const char *serverGameDLLVer = "ServerGameDLL012";

	constexpr std::ptrdiff_t surfaceFriction = 0x1868;

	constexpr std::size_t dataDescMapIdx = 15;
	constexpr std::size_t activateMouseIdx = 14;
	constexpr std::size_t createMoveIdx = 21;
	constexpr std::size_t hostFrameTimeIdx = 35;
	constexpr std::size_t paintTraverseIdx = 41;
	constexpr std::size_t checkParametersIdx = 42;

	constexpr const char *cbufAddTextSig = "4C 8B DC 49 89 5B 08 49 89 6B 10 49 89 73 18 57 48 83 EC 70 48 8B 05 ? ? ? ? 48 8D 1D";
	constexpr const char *applyMouseSig = "48 8B C4 48 89 70 10 48 89 78 18 41 56";
	constexpr const char *controllerMoveSig = "48 89 5C 24 08 57 48 83 EC 30 80";
	constexpr const char *traceFilterSimpleCtorSig = "48 8D 05 ? ? ? ? 48 89 51 08 48 89 01 48 8B C1 44 89 41 10";

	constexpr const char *rootPanel = "CounterStrike Root Panel";
}
