#pragma once

#include <cmath>

class Vector
{
public:
	float x, y, z;
	Vector() = default;
	Vector(float X, float Y, float Z) : x(X), y(Y), z(Z) {}

	void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f)
	{
		x = ix;
		y = iy;
		z = iz;
	}

	float Length() const
	{
		return sqrt(x * x + y * y + z * z);
	}
	float LengthSqr() const
	{
		return x * x + y * y + z * z;
	}
	float Length2D() const
	{
		return sqrt(x * x + y * y);
	}

	Vector operator+(const Vector& v) const
	{
		return Vector(x + v.x, y + v.y, z + v.z);
	}
	Vector operator-(const Vector& v) const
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

	Vector& operator+=(const Vector& v)
	{
		x += v.x;
		y += v.y;
		z += v.z;
		return *this;
	}
	Vector& operator-=(const Vector& v)
	{
		x -= v.x;
		y -= v.y;
		z -= v.z;
		return *this;
	}
	Vector& operator*=(float fl)
	{
		x *= fl;
		y *= fl;
		z *= fl;
		return *this;
	}

	float Dot(const Vector& vOther) const
	{
		return x * vOther.x + y * vOther.y + z * vOther.z;
	}

	float& operator[](int i)
	{
		return ((float*)this)[i];
	}
	float operator[](int i) const
	{
		return ((float*)this)[i];
	}
};

struct alignas(16) VectorAligned : public Vector
{
	float w;
	VectorAligned() : Vector(), w(0.0f) {}
	VectorAligned(float X, float Y, float Z) : Vector(X, Y, Z), w(0.0f) {}
	VectorAligned(const Vector& vOther) : Vector(vOther.x, vOther.y, vOther.z), w(0.0f) {}
	VectorAligned& operator=(const Vector& vOther)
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
	QAngle(float X, float Y, float Z) : x(X), y(Y), z(Z) {}

	void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f)
	{
		x = ix;
		y = iy;
		z = iz;
	}

	float& operator[](int i)
	{
		return ((float*)this)[i];
	}
	float operator[](int i) const
	{
		return ((float*)this)[i];
	}
};
