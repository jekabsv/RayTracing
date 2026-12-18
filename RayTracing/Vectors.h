#pragma once
#include "Constants.h"
#include <cmath>
#include <ostream>

class Transform;






template<typename T>
class Vec3
{
public:
	T x = {}, y = {}, z = {};
	constexpr Vec3<T>(T x, T y, T z) : x(x), y(y), z(z) {};
	constexpr Vec3<T>() = default;

	template<typename U>
	constexpr explicit Vec3(const Vec3<U>& other)
		: x(static_cast<T>(other.x)), y(static_cast<T>(other.y)), z(static_cast<T>(other.z)) {};

	constexpr Vec3<T> operator+(const Vec3<T>& other) const;
	constexpr Vec3<T> operator-(const Vec3<T>& other) const;
	constexpr Vec3<T> operator*(const Vec3<T>& other) const;
	constexpr Vec3<T> operator/(const Vec3<T>& other) const;

	constexpr Vec3<T> operator+=(const Vec3<T>& other);
	constexpr Vec3<T> operator-=(const Vec3<T>& other);
	constexpr Vec3<T> operator*=(const Vec3<T>& other);
	constexpr Vec3<T> operator/=(const Vec3<T>& other);

	constexpr Vec3<T> operator+(const T& scalar) const;
	constexpr Vec3<T> operator-(const T& scalar) const;
	constexpr Vec3<T> operator*(const T& scalar) const;
	constexpr Vec3<T> operator/(const T& scalar) const;

	friend constexpr Vec3<T> operator+(const T scalar, const Vec3<T>& v);
	friend constexpr Vec3<T> operator-(const T scalar, const Vec3<T>& v);
	friend constexpr Vec3<T> operator*(const T scalar, const Vec3<T>& v);
	friend constexpr Vec3<T> operator/(const T scalar, const Vec3<T>& v);

	constexpr Vec3<T> operator+=(const T& scalar);
	constexpr Vec3<T> operator-=(const T& scalar);
	constexpr Vec3<T> operator*=(const T& scalar);
	constexpr Vec3<T> operator/=(const T& scalar);

	friend constexpr Vec3<T> operator/(const T scalar, const Vec3<T>& v);

	constexpr Vec3<T> operator-() const;
	constexpr Vec3<T> operator+() const;

	friend std::ostream& operator<<(std::ostream& os, const Vec3& v) 
	{
		return os << '(' << v.x << ", " << v.y << ", " << v.z << ')';
	}

	constexpr T MagnitudeSq() const;
	T Magnitude() const;

	Vec3<T> GetNormalized() const;
	Vec3<T> Normalize();

	constexpr T DotProduct(const Vec3<T>& other) const;
	constexpr Vec3<T> CrossProduct(const Vec3<T>& other) const;
	bool IsNormalized() const;

	Vec3<T> Abs() const;

	Vec3<T> GetTransformed(const Transform& transform) const;
};

using Vec3f = Vec3<float>;
using Vec3d = Vec3<double>;
using Vec3i = Vec3<int>;

template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator+(const Vec3<T>& other) const
{
	return Vec3<T>(x + other.x, y + other.y, z + other.z);
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator-(const Vec3<T>& other) const
{
	return Vec3<T>(x - other.x, y - other.y, z - other.z);
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator*(const Vec3<T>& other) const
{
	return Vec3<T>(x * other.x, y * other.y, z * other.z);
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator/(const Vec3<T>& other) const
{
	return Vec3<T>(x / other.x, y / other.y, z / other.z);
}

template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator+=(const Vec3<T>& other)
{
	*this = *this + other;
	return *this;
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator-=(const Vec3<T>& other)
{
	*this = *this - other;
	return *this;
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator*=(const Vec3<T>& other)
{
	*this = *this * other;
	return *this;
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator/=(const Vec3<T>& other)
{
	*this = *this / other;
	return *this;
}

template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator+(const T& scalar) const
{
	return Vec3<T>(x + scalar, y + scalar, z + scalar);
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator-(const T& scalar) const
{
	return Vec3<T>(x - scalar, y - scalar, z - scalar);
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator*(const T& scalar) const
{
	return Vec3<T>(scalar * x, scalar * y, scalar * z);
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator/(const T& scalar) const
{
	return Vec3<T>(x / scalar, y / scalar, z / scalar);
}

template<typename T>
constexpr Vec3<T> operator+(const T scalar, const Vec3<T>& v)
{
	return v + scalar;
}
template<typename T>
inline constexpr Vec3<T> operator-(const T scalar, const Vec3<T>& v)
{
	return v - scalar;
}
template<typename T>
inline constexpr Vec3<T> operator*(const T scalar, const Vec3<T>& v)
{
	return v * scalar;
}
template<typename T>
inline constexpr Vec3<T> operator/(const T scalar, const Vec3<T>& v)
{
	return v / scalar;
}

template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator+=(const T& scalar)
{
	*this = *this + scalar;
	return *this;
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator-=(const T& scalar)
{
	*this = *this - scalar;
	return *this;
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator*=(const T& scalar)
{
	*this = *this * scalar;
	return *this;
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator/=(const T& scalar)
{
	*this = *this / scalar;
	return *this;
}

template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator-() const
{
	return Vec3<T>(-x, -y, -z);
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::operator+() const
{
	return *this;
}

template<typename T>
inline constexpr T Vec3<T>::MagnitudeSq() const
{
	return (x * x + y * y + z * z);
}
template<typename T>
inline T Vec3<T>::Magnitude() const
{
	return std::sqrt(MagnitudeSq());
}

template<typename T>
inline Vec3<T> Vec3<T>::GetNormalized() const
{
	const T len = Magnitude();
	if (len == 0)
		return Vec3<T>(T{}, T{}, T{});
	return Vec3<T>(x / len, y / len, z / len);
}
template<typename T>
inline Vec3<T> Vec3<T>::Normalize()
{
	*this = GetNormalized();
	return *this;
}
template<typename T>
inline constexpr T Vec3<T>::DotProduct(const Vec3<T>& other) const
{
	return x * other.x + y * other.y + z * other.z;
}
template<typename T>
inline constexpr Vec3<T> Vec3<T>::CrossProduct(const Vec3<T>& other) const
{
	return Vec3<T>(y * other.z - z * other.y,
		z * other.x - x * other.z,
		x * other.y - y * other.x);
}

template<typename T>
inline bool Vec3<T>::IsNormalized() const
{
	return std::abs(MagnitudeSq() - 1) < TOLERANCE;
}

template<typename T>
inline Vec3<T> Vec3<T>::Abs() const
{
	return Vec3<T>(std::abs(x), std::abs(y), std::abs(z));
}

template<typename T>
class Vec2
{
public:
	T x = {}, y = {};
	constexpr Vec2<T>(T x, T y) : x(x), y(y) {};
	constexpr Vec2<T>() = default;

	constexpr Vec2<T> operator+(const Vec2<T>& other) const;
	constexpr Vec2<T> operator-(const Vec2<T>& other) const;
	constexpr Vec2<T> operator*(const Vec2<T>& other) const;
	constexpr Vec2<T> operator/(const Vec2<T>& other) const;

	constexpr Vec2<T> operator+=(const Vec2<T>& other);
	constexpr Vec2<T> operator-=(const Vec2<T>& other);
	constexpr Vec2<T> operator*=(const Vec2<T>& other);
	constexpr Vec2<T> operator/=(const Vec2<T>& other);


	constexpr Vec2<T> operator+(const T scalar) const;
	constexpr Vec2<T> operator-(const T scalar) const;
	constexpr Vec2<T> operator*(const T scalar) const;
	constexpr Vec2<T> operator/(const T scalar) const;

	constexpr Vec2<T> operator+=(const T scalar);
	constexpr Vec2<T> operator-=(const T scalar);
	constexpr Vec2<T> operator*=(const T scalar);
	constexpr Vec2<T> operator/=(const T scalar);

	constexpr Vec2<T> operator-() const;
	constexpr Vec2<T> operator+() const;


	constexpr T MagnitudeSq() const;
	T Magnitude() const;

	Vec2<T> GetNormalized() const;
	Vec2<T> Normalize();
};

using Vec2f = Vec2<float>;
using Vec2i = Vec2<int>;

template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator+(const Vec2<T>& other) const
{
	return Vec2<T>(x + other.x, y + other.y);
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator-(const Vec2<T>& other) const
{
	return Vec2<T>(x - other.x, y - other.y);
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator*(const Vec2<T>& other) const
{
	return Vec2<T>(x * other.x, y * other.y);
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator/(const Vec2<T>& other) const
{
	return Vec2<T>(x / other.x, y / other.y);
}

template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator+=(const Vec2<T>& other)
{
	*this = *this + other;
	return *this;
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator-=(const Vec2<T>& other)
{
	*this = *this - other;
	return *this;
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator*=(const Vec2<T>& other)
{
	*this = *this * other;
	return *this;
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator/=(const Vec2<T>& other)
{
	*this = *this / other;
	return *this;
}

template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator+(const T scalar) const
{
	return Vec2<T>(x + scalar, y + scalar);
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator-(const T scalar) const
{
	return Vec2<T>(x - scalar, y - scalar);
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator*(const T scalar) const
{
	return Vec2<T>(x * scalar, y * scalar);
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator/(const T scalar) const
{
	return Vec2<T>(x / scalar, y / scalar);
}

template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator+=(const T scalar)
{
	*this = *this + scalar;
	return *this;
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator-=(const T scalar)
{
	*this = *this - scalar;
	return *this;
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator*=(const T scalar)
{
	*this = *this * scalar;
	return *this;
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator/=(const T scalar)
{
	*this = *this / scalar;
	return *this;
}

template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator-() const
{
	return Vec2<T>(-x, -y);
}
template<typename T>
inline constexpr Vec2<T> Vec2<T>::operator+() const
{
	return *this;
}

template<typename T>
inline constexpr T Vec2<T>::MagnitudeSq() const
{
	return (x * x + y * y);
}
template<typename T>
inline T Vec2<T>::Magnitude() const
{
	return std::sqrt(MagnitudeSq());
}

template<typename T>
inline Vec2<T> Vec2<T>::GetNormalized() const
{
	const T len = Magnitude();
	if (len == 0)
		return Vec2<T>(T{}, T{});
	return Vec2<T>(x / len, y / len);
}
template<typename T>
inline Vec2<T> Vec2<T>::Normalize()
{
	*this = GetNormalized();
	return *this;
}