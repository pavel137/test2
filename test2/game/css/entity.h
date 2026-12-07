#pragma once

#include "offsets.h"
#include "utils.h"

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

struct CMoveData
{
	char pad_28[0x28];
	int m_nOldButtons;
	char pad_10[0x10];
	float m_flMaxSpeed;
};

class CBasePlayer
{
public:
	NETVAR(Vector, GetVelocity, "DT_CSPlayer", "m_vecVelocity[0]")
	NETVAR(std::uint8_t, GetWaterLevel, "DT_CSPlayer", "m_nWaterLevel")
	NETVAR(Vector, GetOrigin, "DT_CSPlayer", "m_vecOrigin")
	NETVAR(int, GetFlags, "DT_CSPlayer", "m_fFlags")
	NETVAR(float, GetLaggedMovementValue, "DT_CSPlayer", "m_flLaggedMovementValue")
	NETVAR(Vector, GetViewOffset, "DT_CSPlayer", "m_vecViewOffset[0]")
	NETVAR(Vector, GetMins, "DT_CSPlayer", "m_vecMins")
	NETVAR(Vector, GetMaxs, "DT_CSPlayer", "m_vecMaxs")
	DATAMAP(std::uint8_t, GetMoveType, this, "m_MoveType")

	float GetSurfaceFriction()
	{
		return Utils::OffsetRef<float>(this, Offsets::surfaceFriction);
	}
};

struct CGameMovement
{
	char pad_8[0x08];
	CBasePlayer *player;
	CMoveData *mv;
};

class IServerTools
{
public:
	virtual ~IServerTools() = default;
	virtual CBasePlayer *GetIServerEntity(CBasePlayer *clientEntity) = 0;
};

class IClientEntityList
{
public:
	virtual void *GetClientNetworkable(int entnum) = 0;
	virtual void *pad1() = 0;
	virtual void *pad2() = 0;
	virtual CBasePlayer *GetClientEntity(int entnum) = 0;
};
