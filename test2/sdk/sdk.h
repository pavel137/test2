#pragma once
#include "crc32.h"
#include "cvar.h"
#include <cstdint>
#include <math.h>
#include <windows.h>

#define IN_ATTACK (1 << 0)
#define IN_JUMP (1 << 1)
#define IN_DUCK (1 << 2)
#define IN_FORWARD (1 << 3)
#define IN_BACK (1 << 4)
#define IN_USE (1 << 5)
#define IN_CANCEL (1 << 6)
#define IN_LEFT (1 << 7)
#define IN_RIGHT (1 << 8)
#define IN_MOVELEFT (1 << 9)
#define IN_MOVERIGHT (1 << 10)
#define IN_ATTACK2 (1 << 11)
#define IN_RUN (1 << 12)
#define IN_RELOAD (1 << 13)
#define IN_ALT1 (1 << 14)
#define IN_ALT2 (1 << 15)
#define IN_SCORE (1 << 16)
#define IN_SPEED (1 << 17)
#define IN_WALK (1 << 18)
#define IN_ZOOM (1 << 19)
#define IN_WEAPON1 (1 << 20)
#define IN_WEAPON2 (1 << 21)
#define IN_BULLRUSH (1 << 22)

#define FL_ONGROUND (1 << 0)
#define FL_DUCKING (1 << 1)
#define FL_WATERJUMP (1 << 2)
#define FL_ONTRAIN (1 << 3)
#define FL_INRAIN (1 << 4)
#define FL_FROZEN (1 << 5)
#define FL_ATCONTROLS (1 << 6)
#define FL_CLIENT (1 << 7)
#define FL_FAKECLIENT (1 << 8)

enum MoveType_t
{
	MOVETYPE_NONE = 0,
	MOVETYPE_ISOMETRIC,
	MOVETYPE_WALK,
	MOVETYPE_STEP,
	MOVETYPE_FLY,
	MOVETYPE_FLYGRAVITY,
	MOVETYPE_VPHYSICS,
	MOVETYPE_PUSH,
	MOVETYPE_NOCLIP,
	MOVETYPE_LADDER,
	MOVETYPE_OBSERVER,
	MOVETYPE_CUSTOM,
};

enum MapLoadType_t
{
	MapLoad_NewGame = 0,
	MapLoad_LoadGame,
	MapLoad_Transition,
	MapLoad_Background,
};

#define MASK_PLAYERSOLID 33636363

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define RAD2DEG(x) ((float)(x) * (float)(180.0 / M_PI))
#define DEG2RAD(x) ((float)(x) * (float)(M_PI / 180.0))

class Vector
{
public:
	float x, y, z;
	Vector() = default;
	Vector(float X, float Y, float Z) : x(X), y(Y), z(Z) { }

	float Length() const
	{
		return sqrtf(x * x + y * y + z * z);
	}
	float LengthSqr() const
	{
		return x * x + y * y + z * z;
	}
	float Length2D() const
	{
		return sqrtf(x * x + y * y);
	}

	Vector operator+(const Vector &v) const
	{
		return Vector(x + v.x, y + v.y, z + v.z);
	}
	Vector operator-(const Vector &v) const
	{
		return Vector(x - v.x, y - v.y, z - v.z);
	}
	Vector operator*(float fl) const
	{
		return Vector(x * fl, y * fl, z * fl);
	}
	Vector operator/(float fl) const
	{
		return Vector(x / fl, y / fl, z / fl);
	}

	Vector &operator+=(const Vector &v)
	{
		x += v.x;
		y += v.y;
		z += v.z;
		return *this;
	}
	Vector &operator-=(const Vector &v)
	{
		x -= v.x;
		y -= v.y;
		z -= v.z;
		return *this;
	}
	Vector &operator*=(float fl)
	{
		x *= fl;
		y *= fl;
		z *= fl;
		return *this;
	}

	float Dot(const Vector &vOther) const
	{
		return x * vOther.x + y * vOther.y + z * vOther.z;
	}

	float &operator[](int i)
	{
		return ((float *)this)[i];
	}
	float operator[](int i) const
	{
		return ((float *)this)[i];
	}
};

struct alignas(16) VectorAligned : public Vector
{
	float w;
	VectorAligned() : Vector(), w(0.0f) { }
	VectorAligned(float X, float Y, float Z) : Vector(X, Y, Z), w(0.0f) { }
	VectorAligned(const Vector &vOther) : Vector(vOther.x, vOther.y, vOther.z), w(0.0f) { }
	VectorAligned &operator=(const Vector &vOther)
	{
		x = vOther.x;
		y = vOther.y;
		z = vOther.z;
		w = 0.0f;
		return *this;
	}
};

class QAngle
{
public:
	float x, y, z;
	QAngle() = default;
	QAngle(float X, float Y, float Z) : x(X), y(Y), z(Z) { }

	float &operator[](int i)
	{
		return ((float *)this)[i];
	}
	float operator[](int i) const
	{
		return ((float *)this)[i];
	}
};

struct CViewSetup
{
	char pad_00[0x40];
	Vector origin;
	char pad_4C[0x7C];
};

class CUserCmd
{
public:
	virtual ~CUserCmd() { }

	CRC32_t GetChecksum() const
	{
		CRC32_t crc;
		CRC32_Init(&crc);
		CRC32_ProcessBuffer(&crc, &command_number, sizeof(command_number));
		CRC32_ProcessBuffer(&crc, &tick_count, sizeof(tick_count));
		CRC32_ProcessBuffer(&crc, &viewangles, sizeof(viewangles));
		CRC32_ProcessBuffer(&crc, &forwardmove, sizeof(forwardmove));
		CRC32_ProcessBuffer(&crc, &sidemove, sizeof(sidemove));
		CRC32_ProcessBuffer(&crc, &upmove, sizeof(upmove));
		CRC32_ProcessBuffer(&crc, &buttons, sizeof(buttons));
		CRC32_ProcessBuffer(&crc, &impulse, sizeof(impulse));
		CRC32_ProcessBuffer(&crc, &weaponselect, sizeof(weaponselect));
		CRC32_ProcessBuffer(&crc, &weaponsubtype, sizeof(weaponsubtype));
		CRC32_ProcessBuffer(&crc, &random_seed, sizeof(random_seed));
		CRC32_ProcessBuffer(&crc, &mousedx, sizeof(mousedx));
		CRC32_ProcessBuffer(&crc, &mousedy, sizeof(mousedy));
		CRC32_Final(&crc);
		return crc;
	}

	int command_number;
	int tick_count;
	QAngle viewangles;
	float forwardmove;
	float sidemove;
	float upmove;
	int buttons;
	unsigned char impulse;
	int weaponselect;
	int weaponsubtype;
	int random_seed;
	short mousedx;
	short mousedy;
	bool hasbeenpredicted;
	char pad_41[7];
};

struct CVerifiedUserCmd
{
	CUserCmd m_cmd;
	CRC32_t m_crc;
	char pad_4C[4];
};

#define MULTIPLAYER_BACKUP 90

class CInput
{
public:
	char pad_00[0x108];
	CUserCmd *m_pCommands;
	CVerifiedUserCmd *m_pVerifiedCommands;
};

struct CMoveData
{
	char pad_00[0x28];
	DWORD m_nOldButtons;
	char pad_2C[0x10];
	float m_flMaxSpeed;
};

class CBasePlayer
{
private:
	template <typename T>
	T &Offset(ptrdiff_t offset)
	{
		auto *base = reinterpret_cast<uint8_t *>(this);
		return *reinterpret_cast<T *>(base + offset);
	}

public:
	Vector &GetVelocity()
	{
		return Offset<Vector>(0x148);
	}
	uint8_t GetMoveType()
	{
		return Offset<uint8_t>(0x1F4);
	}
	uint8_t GetWaterLevel()
	{
		return Offset<uint8_t>(0x1F8);
	}
	Vector &GetOrigin()
	{
		return Offset<Vector>(0x428);
	}
	int GetFlags()
	{
		return Offset<int>(0x440);
	}
	float GetSurfaceFriction()
	{
		return Offset<float>(0x1868);
	}
	float GetLaggedMovementValue()
	{
		return Offset<float>(0x1828);
	}
	Vector &GetViewOffset()
	{
		return Offset<Vector>(0x13C);
	}
};

struct CGameMovement
{
	char pad_00[0x08];
	CBasePlayer *player;
	CMoveData *mv;
};

struct cplane_t
{
	Vector normal;
	float dist;
	BYTE type;
	BYTE signbits;
	BYTE pad[2];
};

struct Ray_t
{
	VectorAligned m_Start;
	VectorAligned m_Delta;
	VectorAligned m_StartOffset;
	VectorAligned m_Extents;
	bool m_IsRay;
	bool m_IsSwept;

	void Init(const Vector &start, const Vector &end, const Vector &mins, const Vector &maxs);
};

class ITraceFilter
{
public:
	virtual bool ShouldHitEntity(void *pEntity, int contentsMask) = 0;
	virtual int GetTraceType() const = 0;
};

typedef void (*TraceFilterSimpleCtorFn)(void *thisPtr, const void *passentity, int collisionGroup, void *pExtraShouldHitCheckFn);
extern TraceFilterSimpleCtorFn g_pTraceFilterSimpleCtor;

#define COLLISION_GROUP_NONE 0
#define COLLISION_GROUP_DEBRIS 1
#define COLLISION_GROUP_DEBRIS_TRIGGER 2
#define COLLISION_GROUP_PLAYER 4
#define COLLISION_GROUP_PLAYER_MOVEMENT 8

class CTraceFilterSimple : public ITraceFilter
{
public:
	const void *m_pPassEnt;
	int m_collisionGroup;
	void *m_pExtraShouldHitCheckFunction;

	CTraceFilterSimple(
		const void *passentity,
		int collisionGroup = COLLISION_GROUP_PLAYER_MOVEMENT)
		: m_pPassEnt(passentity),
		  m_collisionGroup(collisionGroup),
		  m_pExtraShouldHitCheckFunction(nullptr)
	{
		if (g_pTraceFilterSimpleCtor)
		{
			g_pTraceFilterSimpleCtor(this, passentity, collisionGroup, nullptr);
		}
	}

	bool ShouldHitEntity(void *pHandleEntity, int contentsMask) override
	{
		return pHandleEntity != m_pPassEnt;
	}
	int GetTraceType() const override
	{
		return 0;
	}
};

typedef CTraceFilterSimple CCustomTraceFilter;

struct csurface_t
{
	const char *name;
	short surfaceProps;
	unsigned short flags;
};

struct trace_t
{
	Vector startpos;
	Vector endpos;
	cplane_t plane;
	float fraction;
	int contents;
	unsigned short dispFlags;
	bool allsolid;
	bool startsolid;
	float fractionleftsolid;
	csurface_t surface;
	int physicsbone;
	unsigned short worldSurfaceIndex;
	void *m_pEnt;
	int hitbox;

	bool DidHit() const
	{
		return fraction < 1.0f || allsolid || startsolid;
	}
};

class IEngineTrace
{
public:
	virtual int GetPointContents(const Vector &vecAbsPosition, void *ppEntity = NULL) = 0;
	virtual int GetPointContents_Collideable(void *pCollide, const Vector &vecAbsPosition) = 0;
	virtual void ClipRayToEntity(const Ray_t &ray, unsigned int fMask, void *pEnt, trace_t *pTrace) = 0;
	virtual void ClipRayToCollideable(const Ray_t &ray, unsigned int fMask, void *pCollide, trace_t *pTrace) = 0;
	virtual void TraceRay(const Ray_t &ray, unsigned int fMask, ITraceFilter *pTraceFilter, trace_t *pTrace) = 0;
};

class IVEngineClient
{
public:
	virtual void pad0() = 0;
	virtual void pad1() = 0;
	virtual void pad2() = 0;
	virtual void pad3() = 0;
	virtual void pad4() = 0;
	virtual void GetScreenSize(int &width, int &height) = 0;
	virtual void pad6() = 0;
	virtual void pad7() = 0;
	virtual void pad8() = 0;
	virtual void pad9() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual int GetLocalPlayer() = 0;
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
	virtual bool IsInGame() = 0;
};

class CGlobalVarsBase
{
public:
	float realtime;
	int framecount;
	float absoluteframetime;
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

class IClientEntityList
{
public:
	virtual void *GetClientNetworkable(int entnum) = 0;
	virtual void *pad1() = 0;
	virtual void *pad2() = 0;
	virtual CBasePlayer *GetClientEntity(int entnum) = 0;
};

class ISurface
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
	virtual void DrawSetColor(int r, int g, int b, int a) = 0;
	virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0;
};

class IPanel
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
	virtual const char *GetName(uintptr_t vguiPanel) = 0;
};

class IPlayerInfoManager
{
public:
	virtual void *pad0() = 0;
	virtual CGlobalVars *GetGlobalVars() = 0;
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
	virtual void pad28() = 0;
	virtual void pad29() = 0;
	virtual void pad30() = 0;
	virtual void pad31() = 0;
	virtual void pad32() = 0;
	virtual void pad33() = 0;
	virtual void pad34() = 0;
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
	virtual void pad8() = 0;
	virtual void pad9() = 0;
	virtual void pad10() = 0;
	virtual void pad11() = 0;
	virtual void pad12() = 0;
	virtual void pad13() = 0;
	virtual void IN_ActivateMouse() = 0;
	virtual void IN_DeactivateMouse() = 0;
	virtual void pad16() = 0;
	virtual void pad17() = 0;
	virtual void pad18() = 0;
	virtual void pad19() = 0;
	virtual void pad20() = 0;
	virtual void CreateMove(int sequence_number, float input_sample_frametime, bool active) = 0;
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
	virtual bool GetPlayerView(CViewSetup &playerView) = 0;
};