#include "game/math.h"

#include <xmmintrin.h>

namespace Math
{
	float AngleNormalize(float angle)
	{
		angle = std::fmod(angle, 360.0f);
		if (angle > 180)
		{
			angle -= 360;
		}
		if (angle < -180)
		{
			angle += 360;
		}
		return angle;
	}

	void AngleVectors(const QAngle &angles, Vector *forward, Vector *right, Vector *up)
	{
		float sr, sp, sy, cr, cp, cy;

		SinCos(DEG2RAD(angles.y), &sy, &cy);
		SinCos(DEG2RAD(angles.x), &sp, &cp);
		SinCos(DEG2RAD(angles.z), &sr, &cr);

		if (forward)
		{
			forward->x = cp * cy;
			forward->y = cp * sy;
			forward->z = -sp;
		}

		if (right)
		{
			right->x = (-1.0f * sr * sp * cy + -1.0f * cr * -sy);
			right->y = (-1.0f * sr * sp * sy + -1.0f * cr * cy);
			right->z = -1.0f * sr * cp;
		}

		if (up)
		{
			up->x = (cr * sp * cy + -sr * -sy);
			up->y = (cr * sp * sy + -sr * cy);
			up->z = cr * cp;
		}
	}

	void VectorAngles(const Vector &forward, QAngle &angles)
	{
		float tmp, yaw, pitch;

		if (forward.y == 0 && forward.x == 0)
		{
			yaw = 0;
			if (forward.z > 0)
				pitch = 270;
			else
				pitch = 90;
		}
		else
		{
			yaw = std::atan2(forward.y, forward.x) * 180 / M_PI;
			if (yaw < 0)
				yaw += 360;

			tmp = std::sqrt(forward.x * forward.x + forward.y * forward.y);
			pitch = std::atan2(-forward.z, tmp) * 180 / M_PI;
			if (pitch < 0)
				pitch += 360;
		}

		angles.x = pitch;
		angles.y = yaw;
		angles.z = 0;
	}

	float VectorNormalize(Vector &vec)
	{
		float sqrlen = vec.Dot(vec) + 1e-10f;
		__m128 squaredLength = _mm_set_ss(sqrlen);
		__m128 estimate = _mm_rsqrt_ss(squaredLength);
		__m128 ratio = _mm_mul_ss(_mm_mul_ss(estimate, estimate), squaredLength);
		__m128 correction = _mm_mul_ss(_mm_sub_ss(_mm_set_ss(3.0f), ratio), _mm_set_ss(0.5f));
		float invlen = _mm_cvtss_f32(_mm_mul_ss(estimate, correction));
		vec *= invlen;
		return sqrlen * invlen;
	}
}
