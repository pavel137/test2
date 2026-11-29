#pragma once
#include "sdk/sdk.h"
#include <cstdlib>

inline float VectorYaw(const Vector &vector)
{
	return RAD2DEG(atan2(vector.y, vector.x));
}

inline void SinCos(float radians, float *sine, float *cosine)
{
	*sine = sinf(radians);
	*cosine = cosf(radians);
}

inline float RandomFloat(float minValue, float maxValue)
{
	float range = maxValue - minValue;
	return rand() / (1.0 * RAND_MAX) * range + minValue;
}

float AngleNormalize(float angle);
void AngleVectors(const QAngle &angles, Vector *forward, Vector *right, Vector *up);
void VectorAngles(const Vector &forward, QAngle &angles);
float VectorNormalize(Vector &vec);
