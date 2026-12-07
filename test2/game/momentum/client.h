#pragma once

#include <cstddef>
#include <cstdint>

#define MASK_PLAYERSOLID 33636363

struct ClientClass;
struct ServerClass;

enum MapLoadType_t
{
	MapLoad_NewGame = 0,
	MapLoad_LoadGame,
	MapLoad_Transition,
	MapLoad_Background,
};

struct CViewSetup
{
	char pad_00[0xC0];
	Vector origin;
	char pad_CC[0x8C];
};

class IVEngineClient
{
public:
	virtual void pad0() = 0;
	virtual void pad1() = 0;
	virtual void pad2() = 0;
	virtual void pad3() = 0;
	virtual void pad4() = 0;
	virtual void pad5() = 0;
	virtual void pad6() = 0;
	virtual void pad7() = 0;
	virtual void pad8() = 0;
	virtual void pad9() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual void pad12() = 0;
	virtual void pad13() = 0;
	virtual void pad14() = 0;
	virtual void pad15() = 0;
	virtual void pad16() = 0;
	virtual void pad17() = 0;
	virtual void pad18() = 0;
	virtual void pad19() = 0;
	virtual void pad20() = 0;
	virtual void pad21() = 0;
	virtual void pad22() = 0;
	virtual void pad23() = 0;
	virtual void pad24() = 0;
	virtual void pad25() = 0;
	virtual void pad26() = 0;
	virtual void pad27() = 0;
	virtual void pad28() = 0;
	virtual void pad29() = 0;
	virtual void pad30() = 0;
	virtual void pad31() = 0;
	virtual void pad32() = 0;
	virtual void pad33() = 0;
	virtual void pad34() = 0;
	virtual void pad35() = 0;
	virtual void pad36() = 0;
	virtual void pad37() = 0;
	virtual void pad38() = 0;
	virtual void GetScreenSize(int &width, int &height) = 0;
	virtual void pad40() = 0;
	virtual void pad41() = 0;
	virtual void pad42() = 0;
	virtual void pad43() = 0;
	virtual void pad44() = 0;
	virtual int GetLocalPlayer() = 0;
	virtual void pad46() = 0;
	virtual void pad47() = 0;
	virtual void pad48() = 0;
	virtual void pad49() = 0;
	virtual void pad50() = 0;
	virtual void pad51() = 0;
	virtual void pad52() = 0;
	virtual void pad53() = 0;
	virtual void pad54() = 0;
	virtual void pad55() = 0;
	virtual void pad56() = 0;
	virtual void pad57() = 0;
	virtual void pad58() = 0;
	virtual bool IsInGame() = 0;
};

class CGlobalVarsBase
{
public:
	float realtime;
	int framecount;
	float absoluteframetime;
	float absoluteframestarttimestddev;
	double realTimeStamp;
	float curtime;
	float frametime;
	int maxClients;
	int tickcount;
	float interval_per_tick;
	float interpolation_amount;
	int simTicksThisFrame;
	int network_protocol;
	void *pSaveData;
	bool m_bClient;
	int nTimestampNetworkingBase;
	int nTimestampRandomizeWindow;
};

class CGlobalVars : public CGlobalVarsBase
{
public:
	const char *mapname;
	int mapversion;
	const char *startspot;
	MapLoadType_t eLoadType;
	bool bMapLoadFailed;
	bool deathmatch;
	bool coop;
	bool teamplay;
	int maxEntities;
	int serverCount;
};

class IPlayerInfoManager
{
public:
	virtual void *pad0() = 0;
	virtual CGlobalVars *GetGlobalVars() = 0;
};

class IServerGameDLL
{
public:
	virtual void pad0() = 0;
	virtual void pad1() = 0;
	virtual void pad2() = 0;
	virtual void pad3() = 0;
	virtual void pad4() = 0;
	virtual void pad5() = 0;
	virtual void pad6() = 0;
	virtual void pad7() = 0;
	virtual void pad8() = 0;
	virtual void pad9() = 0;
	virtual const ServerClass *GetAllServerClasses() = 0;
};

class IEngineTool
{
public:
	virtual void pad0() = 0;
	virtual void pad1() = 0;
	virtual void pad2() = 0;
	virtual void pad3() = 0;
	virtual void pad4() = 0;
	virtual void pad5() = 0;
	virtual void pad6() = 0;
	virtual void pad7() = 0;
	virtual void pad8() = 0;
	virtual void pad9() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual void pad12() = 0;
	virtual void pad13() = 0;
	virtual void pad14() = 0;
	virtual void pad15() = 0;
	virtual void pad16() = 0;
	virtual void pad17() = 0;
	virtual void pad18() = 0;
	virtual void pad19() = 0;
	virtual void pad20() = 0;
	virtual void pad21() = 0;
	virtual void pad22() = 0;
	virtual void pad23() = 0;
	virtual void pad24() = 0;
	virtual void pad25() = 0;
	virtual void pad26() = 0;
	virtual void pad27() = 0;
	virtual float HostFrameTime() = 0;
};

class IBaseClientDLL
{
public:
	virtual void pad0() = 0;
	virtual void pad1() = 0;
	virtual void pad2() = 0;
	virtual void pad3() = 0;
	virtual void pad4() = 0;
	virtual void pad5() = 0;
	virtual void pad6() = 0;
	virtual void pad7() = 0;
	virtual const ClientClass *GetAllClasses() = 0;
	virtual void pad9() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual void pad12() = 0;
	virtual void pad13() = 0;
	virtual void pad14() = 0;
	virtual void pad15() = 0;
	virtual void IN_ActivateMouse() = 0;
	virtual void IN_DeactivateMouse() = 0;
	virtual void pad18() = 0;
	virtual void pad19() = 0;
	virtual void pad20() = 0;
	virtual void pad21() = 0;
	virtual void CreateMove(int sequence_number, float input_sample_frametime, bool active) = 0;
	virtual void pad23() = 0;
	virtual void pad24() = 0;
	virtual void pad25() = 0;
	virtual void pad26() = 0;
	virtual void pad27() = 0;
	virtual void pad28() = 0;
	virtual void pad29() = 0;
	virtual void pad30() = 0;
	virtual void pad31() = 0;
	virtual void pad32() = 0;
	virtual void pad33() = 0;
	virtual void pad34() = 0;
	virtual void pad35() = 0;
	virtual void pad36() = 0;
	virtual void pad37() = 0;
	virtual void pad38() = 0;
	virtual void pad39() = 0;
	virtual void pad40() = 0;
	virtual void pad41() = 0;
	virtual void pad42() = 0;
	virtual void pad43() = 0;
	virtual void pad44() = 0;
	virtual void pad45() = 0;
	virtual void pad46() = 0;
	virtual void pad47() = 0;
	virtual void pad48() = 0;
	virtual void pad49() = 0;
	virtual void pad50() = 0;
	virtual void pad51() = 0;
	virtual void pad52() = 0;
	virtual void pad53() = 0;
	virtual void pad54() = 0;
	virtual void pad55() = 0;
	virtual void pad56() = 0;
	virtual void pad57() = 0;
	virtual void pad58() = 0;
	virtual void pad59() = 0;
	virtual void pad60() = 0;
	virtual void pad61() = 0;
	virtual void pad62() = 0;
	virtual void pad63() = 0;
	virtual void pad64() = 0;
	virtual void pad65() = 0;
	virtual bool GetPlayerView(CViewSetup &playerView) = 0;
};
