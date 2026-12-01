#include "Vectors.h"
#include "Transform.h"
#include <cmath>


Vec3f Vec3f::operator+(const Vec3f &other) const
{
	return Vec3f(x + other.x, y + other.y, z + other.z);
}
Vec3f Vec3f::operator-(const Vec3f &other) const
{
	return Vec3f(x - other.x, y - other.y, z - other.z);
}
Vec3f Vec3f::operator+=(const Vec3f& other)
{
	*this = *this + other;
	return *this;
}

Vec3f Vec3f::operator+(const float scalar) const
{
	return Vec3f(x + scalar, y + scalar, z + scalar);
}
Vec3f Vec3f::operator-(const float scalar) const
{
	return Vec3f(x - scalar, y - scalar, z - scalar);
}
Vec3f Vec3f::operator*(const float scalar) const
{
	return Vec3f(scalar * x, scalar * y, scalar * z);
}
Vec3f Vec3f::operator/(const float scalar) const
{
	return Vec3f(x / scalar, y / scalar, z / scalar);
}
Vec3f Vec3f::operator+=(const float scalar)
{
	x += scalar;
	y += scalar;
	z += scalar;
	return *this;
}
Vec3f Vec3f::operator*=(const float scalar)
{
	x *= scalar;
	y *= scalar;
	z *= scalar;
	return *this;
}

float Vec3f::MagnitudeSquare() const
{
	return (x * x + y * y + z * z);
}
float Vec3f::Magnitude() const
{
	return std::sqrt(MagnitudeSquare());
}

Vec3f Vec3f::GetNormalised() const
{
	const float len = Magnitude();
	if (len == 0)
		return Vec3f(0, 0, 0);
	return Vec3f(x / len, y / len, z / len);
}
Vec3f Vec3f::Normalise()
{
	*this = GetNormalised();
	return *this;
}

float Vec3f::DotProduct(const Vec3f &other) const
{
	return x * other.x + y * other.y + z * other.z;
}
Vec3f Vec3f::CrossProduct(const Vec3f &other) const
{
	return Vec3f(y * other.z - z * other.y,
		z * other.x - x * other.z,
		x * other.y - y * other.x);
}

bool Vec3f::IsNormalised() const
{
	return std::abs(MagnitudeSquare() - 1) < TOLERANCE;
}

Vec3f Vec3f::GetTransformed(const Transform& transform) const
{
	Vec3f transformedPoint = *this;
	// rotation
	transformedPoint.x *= transform.Scale.x;
	transformedPoint.y *= transform.Scale.y;
	transformedPoint.z *= transform.Scale.z;

	transformedPoint += transform.Position;
	
	return transformedPoint;
}


Vec2f Vec2f::operator+(const Vec2f &other) const
{
	return Vec2f(x + other.x, y + other.y);
}
Vec2f Vec2f::operator-(const Vec2f &other) const
{
	return Vec2f(x - other.x, y - other.y);
}

Vec2f Vec2f::operator+(const float scalar) const
{
	return Vec2f(x + scalar, y + scalar);
}
Vec2f Vec2f::operator-(const float scalar) const
{
	return Vec2f(x - scalar, y - scalar);
}
Vec2f Vec2f::operator*(const float scalar) const
{
	return Vec2f(x * scalar, y * scalar);
}
Vec2f Vec2f::operator/(const float scalar) const
{
	return Vec2f(x / scalar, y / scalar);
}

float Vec2f::MagnitudeSquare() const
{
	return (x * x + y * y);
}
float Vec2f::Magnitude() const
{
	return std::sqrt(MagnitudeSquare());
}

Vec2f Vec2f::GetNormalised() const
{
	const float len = Magnitude();
	return Vec2f(x / len, y / len);
}
Vec2f Vec2f::Normalise()
{
	const float len = Magnitude();
	x /= len;
	y /= len;
	return Vec2f(x, y);
}
