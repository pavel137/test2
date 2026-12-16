#pragma once

enum Collision_Group_t
{
	COLLISION_GROUP_NONE = 0,
	COLLISION_GROUP_DEBRIS,
	COLLISION_GROUP_DEBRIS_TRIGGER,
	COLLISION_GROUP_INTERACTIVE_DEBRIS,
	COLLISION_GROUP_INTERACTIVE,
	COLLISION_GROUP_PLAYER,
	COLLISION_GROUP_BREAKABLE_GLASS,
	COLLISION_GROUP_VEHICLE,
	COLLISION_GROUP_PLAYER_MOVEMENT,
	COLLISION_GROUP_NPC,
	COLLISION_GROUP_IN_VEHICLE,
	COLLISION_GROUP_WEAPON,
	COLLISION_GROUP_VEHICLE_CLIP,
	COLLISION_GROUP_PROJECTILE,
	COLLISION_GROUP_DOOR_BLOCKER,
	COLLISION_GROUP_PASSABLE_DOOR,
	COLLISION_GROUP_DISSOLVING,
	COLLISION_GROUP_PUSHAWAY,

	COLLISION_GROUP_NPC_ACTOR,
	COLLISION_GROUP_NPC_SCRIPTED,

	LAST_SHARED_COLLISION_GROUP
};

using TraceFilterSimpleCtorFn = void (*)(void *trace, const void *passentity, int collisionGroup, void *pExtraShouldHitCheckFn);

struct Ray_t
{
	VectorAligned m_Start;
	VectorAligned m_Delta;
	VectorAligned m_StartOffset;
	VectorAligned m_Extents;
	bool m_IsRay;
	bool m_IsSwept;

	void Init(const Vector &start, const Vector &end, const Vector &mins, const Vector &maxs)
	{
		m_Delta = end - start;
		m_IsSwept = m_Delta.LengthSqr() != 0.0f;

		m_Extents = (maxs - mins) * 0.5f;
		m_IsRay = m_Extents.LengthSqr() < 1e-6;

		m_StartOffset = (mins + maxs) * 0.5f;
		m_Start = start + m_StartOffset;
		m_StartOffset *= -1.0f;
	}
};

class ITraceFilter
{
public:
	virtual bool ShouldHitEntity(void *pEntity, int contentsMask) = 0;
	virtual int GetTraceType() const = 0;
};

class CTraceFilterSimple : public ITraceFilter
{
public:
	const void *m_pPassEnt;
	int m_collisionGroup;
	void *m_pExtraShouldHitCheckFunction;

	CTraceFilterSimple(const void *passentity, int collisionGroup = COLLISION_GROUP_PLAYER_MOVEMENT);

	bool ShouldHitEntity(void *pHandleEntity, int contentsMask) override
	{
		return pHandleEntity != m_pPassEnt;
	}
	int GetTraceType() const override
	{
		return 0;
	}
};

struct csurface_t
{
	const char *name;
	short surfaceProps;
	unsigned short flags;
};

struct cplane_t
{
	Vector normal;
	float dist;
	unsigned char type;
	unsigned char signbits;
	unsigned char pad[2];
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
	virtual int GetPointContents(const Vector &vecAbsPosition, void *ppEntity = nullptr) = 0;
	virtual int GetPointContents_Collideable(void *pCollide, const Vector &vecAbsPosition) = 0;
	virtual void ClipRayToEntity(const Ray_t &ray, unsigned int fMask, void *pEnt, trace_t *pTrace) = 0;
	virtual void ClipRayToCollideable(const Ray_t &ray, unsigned int fMask, void *pCollide, trace_t *pTrace) = 0;
	virtual void TraceRay(const Ray_t &ray, unsigned int fMask, ITraceFilter *pTraceFilter, trace_t *pTrace) = 0;
};
