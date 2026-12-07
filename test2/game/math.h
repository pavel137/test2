#pragma once

#include <cmath>
#include <cstdlib>

#include "vector.h"

#define M_PI 3.14159265358979323846
#define RAD2DEG(x) ((float)(x) * (float)(180.0 / M_PI))
#define DEG2RAD(x) ((float)(x) * (float)(M_PI / 180.0))

namespace Math
{
	inline float VectorYaw(const Vector &vector)
	{
		return RAD2DEG(std::atan2(vector.y, vector.x));
	}

	inline void SinCos(float radians, float *sine, float *cosine)
	{
		*sine = std::sin(radians);
		*cosine = std::cos(radians);
	}

	inline float RandomFloat(float minValue, float maxValue)
	{
		float range = maxValue - minValue;
		return std::rand() / (1.0f * RAND_MAX) * range + minValue;
	}

	float AngleNormalize(float angle);
	void AngleVectors(const QAngle &angles, Vector *forward, Vector *right, Vector *up);
	void VectorAngles(const Vector &forward, QAngle &angles);
	float VectorNormalize(Vector &vec);
}
