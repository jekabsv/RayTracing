#pragma once
#include "Constants.h"
#include <cmath>
#include <iosfwd>


class Transform;

class Vec3f
{
public:
	float x = 0.f, y = 0.f, z = 0.f;

	constexpr Vec3f(float x, float y, float z) : x(x), y(y), z(z) {};
	constexpr Vec3f() = default;

	constexpr Vec3f operator+(const Vec3f& other) const;
	constexpr Vec3f operator-(const Vec3f& other) const;
	constexpr Vec3f operator*(const Vec3f& other) const;
	constexpr Vec3f operator/(const Vec3f& other) const;

	constexpr Vec3f operator+=(const Vec3f& other);
	constexpr Vec3f operator-=(const Vec3f& other);
	constexpr Vec3f operator*=(const Vec3f& other);
	constexpr Vec3f operator/=(const Vec3f& other);


	constexpr Vec3f operator+(const float scalar) const;
	constexpr Vec3f operator-(const float scalar) const;
	constexpr Vec3f operator*(const float scalar) const;
	constexpr Vec3f operator/(const float scalar) const;

	constexpr Vec3f operator+=(const float scalar);
	constexpr Vec3f operator-=(const float scalar);
	constexpr Vec3f operator*=(const float scalar);
	constexpr Vec3f operator/=(const float scalar);
	
	constexpr Vec3f operator-() const;
	constexpr Vec3f operator+() const;

	friend std::ostream& operator<<(std::ostream& os, const Vec3f& v);

	constexpr float MagnitudeSq() const;
	float Magnitude() const;

	Vec3f GetNormalized() const;
	Vec3f Normalize();

	constexpr float DotProduct(const Vec3f &other) const;
	constexpr Vec3f CrossProduct(const Vec3f &other) const;
	bool IsNormalized() const;

	const Vec3f Abs() const;

	Vec3f GetTransformed(const Transform& transform) const;
};

inline constexpr Vec3f Vec3f::operator+(const Vec3f& other) const
{
	return Vec3f(x + other.x, y + other.y, z + other.z);
}
inline constexpr Vec3f Vec3f::operator-(const Vec3f& other) const
{
	return Vec3f(x - other.x, y - other.y, z - other.z);
}
inline constexpr Vec3f Vec3f::operator*(const Vec3f& other) const
{
	return Vec3f(x * other.x, y * other.y, z * other.z);
}
inline constexpr Vec3f Vec3f::operator/(const Vec3f& other) const
{
	return Vec3f(x / other.x, y / other.y, z / other.z);
}

inline constexpr Vec3f Vec3f::operator+=(const Vec3f& other)
{
	*this = *this + other;
	return *this;
}
inline constexpr Vec3f Vec3f::operator-=(const Vec3f& other)
{
	*this = *this - other;
	return *this;
}
inline constexpr Vec3f Vec3f::operator*=(const Vec3f& other)
{
	*this = *this * other;
	return *this;
}
inline constexpr Vec3f Vec3f::operator/=(const Vec3f& other)
{
	*this = *this / other;
	return *this;
}

inline constexpr Vec3f Vec3f::operator+(const float scalar) const
{
	return Vec3f(x + scalar, y + scalar, z + scalar);
}
inline constexpr Vec3f Vec3f::operator-(const float scalar) const
{
	return Vec3f(x - scalar, y - scalar, z - scalar);
}
inline constexpr Vec3f Vec3f::operator*(const float scalar) const
{
	return Vec3f(scalar * x, scalar * y, scalar * z);
}
inline constexpr Vec3f Vec3f::operator/(const float scalar) const
{
	return Vec3f(x / scalar, y / scalar, z / scalar);
}

inline constexpr Vec3f Vec3f::operator+=(const float scalar)
{
	*this = *this + scalar;
	return *this;
}
inline constexpr Vec3f Vec3f::operator-=(const float scalar)
{
	*this = *this - scalar;
	return *this;
}
inline constexpr Vec3f Vec3f::operator*=(const float scalar)
{
	*this = *this * scalar;
	return *this;
}
inline constexpr Vec3f Vec3f::operator/=(const float scalar)
{
	*this = *this / scalar;
	return *this;
}

inline constexpr Vec3f Vec3f::operator-() const
{
	return Vec3f(-x, -y, -z);
}
inline constexpr Vec3f Vec3f::operator+() const
{
	return *this;
}

inline constexpr float Vec3f::MagnitudeSq() const
{
	return (x * x + y * y + z * z);
}
inline float Vec3f::Magnitude() const
{
	return std::sqrt(MagnitudeSq());
}

inline Vec3f Vec3f::GetNormalized() const
{
	const float len = Magnitude();
	if (len == 0)
		return Vec3f(0, 0, 0);
	return Vec3f(x / len, y / len, z / len);
}
inline Vec3f Vec3f::Normalize()
{
	*this = GetNormalized();
	return *this;
}
inline constexpr float Vec3f::DotProduct(const Vec3f& other) const
{
	return x * other.x + y * other.y + z * other.z;
}
inline constexpr Vec3f Vec3f::CrossProduct(const Vec3f& other) const
{
	return Vec3f(y * other.z - z * other.y,
		z * other.x - x * other.z,
		x * other.y - y * other.x);
}

inline bool Vec3f::IsNormalized() const
{
	return std::abs(MagnitudeSq() - 1) < TOLERANCE;
}

inline const Vec3f Vec3f::Abs() const
{
	return Vec3f(std::abs(x), std::abs(y), std::abs(z));
}




class Vec2f
{
public:
	float x = 0.f, y = 0.f;
	Vec2f(float x, float y) : x(x), y(y) {};
	Vec2f() = default;
	Vec2f operator+(const Vec2f &other) const;
	Vec2f operator-(const Vec2f &other) const;
	   
	Vec2f operator+(const float scalar) const;
	Vec2f operator-(const float scalar) const;
	Vec2f operator*(const float scalar) const;
	Vec2f operator/(const float scalar) const;

	float MagnitudeSq() const;
	float Magnitude() const;

	Vec2f GetNormalized() const;
	Vec2f Normalize();
};



class Vec2i
{
public:
	int x = 0, y = 0;

	constexpr Vec2i(int x, int y) : x(x), y(y) {};
	constexpr Vec2i() = default;
	constexpr Vec2i operator+(const Vec2i& other) const;
	constexpr Vec2i operator-(const Vec2i& other) const;

	constexpr Vec2i operator+(const int scalar) const;
	constexpr Vec2i operator-(const int scalar) const;
	constexpr Vec2i operator*(const int scalar) const;
	constexpr Vec2i operator/(const int scalar) const;

	/*float MagnitudeSq() const;
	float Magnitude() const;

	Vec2i GetNormalized() const;
	Vec2i Normalize();*/
};


inline constexpr Vec2i Vec2i::operator+(const Vec2i& other) const
{
	return Vec2i(x + other.x, y + other.y);
}
inline constexpr Vec2i Vec2i::operator-(const Vec2i& other) const
{
	return Vec2i(x - other.x, y - other.y);
}

inline constexpr Vec2i Vec2i::operator+(const int scalar) const
{
	return Vec2i(x + scalar, y + scalar);
}
inline constexpr Vec2i Vec2i::operator-(const int scalar) const
{
	return Vec2i(x - scalar, y - scalar);
}
inline constexpr Vec2i Vec2i::operator*(const int scalar) const
{
	return Vec2i(x * scalar, y * scalar);
}
inline constexpr Vec2i Vec2i::operator/(const int scalar) const
{
	return Vec2i(x / scalar, y / scalar);
}


