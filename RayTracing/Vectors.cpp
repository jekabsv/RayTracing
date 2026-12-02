#include "Vectors.h"
#include "Transform.h"
#include <cmath>
#include <ostream>






Vec3f Vec3f::GetTransformed(const Transform& transform) const
{
	Vec3f transformedPoint = *this;

	transformedPoint *= transform.Scale;

	// rotation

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

float Vec2f::MagnitudeSq() const
{
	return (x * x + y * y);
}
float Vec2f::Magnitude() const
{
	return std::sqrt(MagnitudeSq());
}

Vec2f Vec2f::GetNormalized() const
{
	const float len = Magnitude();
	return Vec2f(x / len, y / len);
}
Vec2f Vec2f::Normalize()
{
	const float len = Magnitude();
	x /= len;
	y /= len;
	return Vec2f(x, y);
}

std::ostream& operator<<(std::ostream& os, const Vec3f& v)
{
	return os << "( " << v.x << ", " << v.y << ", " << v.z << " )\n";
}
