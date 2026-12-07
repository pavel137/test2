#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

using TraceFilterSimpleCtorFn = void (*)(void *trace, const void *passentity, int collisionGroup, void *pExtraShouldHitCheckFn);

struct matrix3x4_t;

struct Ray_t
{
	VectorAligned m_Start;
	VectorAligned m_Delta;
	VectorAligned m_StartOffset;
	Vector m_Extents;
	bool m_IsRay;
	bool m_IsSwept;
	unsigned char unk1[2];
	matrix3x4_t *m_pWorldAxisTransform;
	unsigned char unk2[0x14];

	void Init(const Vector &start, const Vector &end, const Vector &mins, const Vector &maxs)
	{
		m_Delta = end - start;
		m_IsSwept = m_Delta.LengthSqr() != 0.0f;

		m_Extents = (maxs - mins) * 0.5f;
		m_IsRay = m_Extents.LengthSqr() < 1e-6;

		m_StartOffset = (mins + maxs) * 0.5f;
		m_Start = start + m_StartOffset;
		m_StartOffset *= -1.0f;

		std::memset(unk1, 0, sizeof(unk1));
		m_pWorldAxisTransform = nullptr;
		std::memset(unk2, 0, sizeof(unk2));
	}
};

class ITraceFilter
{
public:
	virtual bool ShouldHitEntity(void *pEntity, int contentsMask) = 0;
	virtual int GetTraceType() const = 0;
	virtual int GetTraceOptions() const = 0;
};

enum Collision_Group_t
{
	COLLISION_GROUP_NONE = 0,
	COLLISION_GROUP_DEBRIS,
	COLLISION_GROUP_DEBRIS_TRIGGER,
	COLLISION_GROUP_PLAYER = 4,
	COLLISION_GROUP_PLAYER_MOVEMENT = 8
};

class CTraceFilterSimple : public ITraceFilter
{
public:
	const void *m_pPassEnt;
	int m_collisionGroup;
	void *m_pExtraShouldHitCheckFunction;

	CTraceFilterSimple(const void *passentity, int collisionGroup = COLLISION_GROUP_PLAYER_MOVEMENT);

	bool ShouldHitEntity(void *pHandleEntity, int) override
	{
		return pHandleEntity != m_pPassEnt;
	}
	int GetTraceType() const override
	{
		return 0;
	}
	int GetTraceOptions() const override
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
	unsigned char pad20[0x20];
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
	virtual int GetPointContents(const Vector &vecAbsPosition, int contentsMask = -1, void **ppEntity = nullptr) = 0;
	virtual int GetPointContents_WorldOnly(const Vector &vecAbsPosition, int contentsMask = -1) = 0;
	virtual int GetPointContents_Collideable(void *pCollide, const Vector &vecAbsPosition) = 0;
	virtual void ClipRayToEntity(const Ray_t &ray, unsigned int fMask, void *pEnt, trace_t *pTrace) = 0;
	virtual void ClipRayToCollideable(const Ray_t &ray, unsigned int fMask, void *pCollide, trace_t *pTrace) = 0;
	virtual void TraceRay(const Ray_t &ray, unsigned int fMask, ITraceFilter *pTraceFilter, trace_t *pTrace) = 0;
};
