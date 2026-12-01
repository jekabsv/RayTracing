#pragma once
#include "Constants.h"
#include <cmath>

class Transform;

class Vec3f
{
public:
	float x = 0.f, y = 0.f, z = 0.f;
	Vec3f(float x, float y, float z) : x(x), y(y), z(z) {};
	Vec3f() = default;
	Vec3f operator+(const Vec3f &other) const;
	Vec3f operator-(const Vec3f &other) const;
	Vec3f operator+=(const Vec3f &other);


	Vec3f operator+(const float scalar) const;
	Vec3f operator-(const float scalar) const;
	Vec3f operator*(const float scalar) const;
	Vec3f operator/(const float scalar) const;
	Vec3f operator+=(const float scalar);
	Vec3f operator*=(const float scalar);


	float MagnitudeSquare() const;
	float Magnitude() const;

	Vec3f GetNormalised() const;
	Vec3f Normalise();

	float DotProduct(const Vec3f &other) const;
	Vec3f CrossProduct(const Vec3f &other) const;
	bool IsNormalised() const;

	Vec3f GetTransformed(const Transform& transform) const;
};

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

	float MagnitudeSquare() const;
	float Magnitude() const;

	Vec2f GetNormalised() const;
	Vec2f Normalise();
};

class Ray
{
public:
	Vec3f Direction = { 0.f, 0.f, 0.f };
	Vec3f Origin = { 0.f, 0.f, 0.f };

	Ray(Vec3f Origin, Vec3f Direction) : Direction(Direction), Origin(Origin) {
		if (!Direction.IsNormalised())
			this->Direction.Normalise();
	}
	Ray() = default; // probably not safe as i can do not normalised, but oh well
};