#include <windows.h>

#include "game/sdk.h"
#include "game/hooks.h"

DWORD WINAPI StartAddress(LPVOID lpThreadParameter)
{
	if (!SDK::Init() || !Hooks::Init())
	{
		return 0;
	}

	Interfaces::cvar->ConsolePrintf("Bhop Multihack [03/28/17] (built for rogue)\n");

	return 0;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	if (fdwReason == DLL_PROCESS_ATTACH)
	{
		if (HANDLE thread = CreateThread(nullptr, 0, StartAddress, nullptr, 0, nullptr))
		{
			CloseHandle(thread);
		}
	}
	else if (fdwReason == DLL_PROCESS_DETACH)
	{
		Hooks::Shutdown();
	}

	return TRUE;
}
