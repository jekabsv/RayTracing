#pragma once
#include "Constants.h"
#include "algorithm"

class Vec3f
{
public:
	float x, y, z;
	Vec3f(float x, float y, float z) : x(x), y(y), z(z) {};
	Vec3f() = default;
	Vec3f operator+(const Vec3f &other) const;
	Vec3f operator-(const Vec3f &other) const;

	Vec3f operator+(const float scalar) const;
	Vec3f operator-(const float scalar) const;
	Vec3f operator*(const float scalar) const;
	Vec3f operator/(const float scalar) const;

	float MagnitudeSquare() const;
	float Magnitude() const;

	Vec3f GetNormalised() const;
	Vec3f Normalise();

	float DotProduct(const Vec3f &other) const;
	Vec3f CrossProduct(const Vec3f &other) const;
};

class Vec2f
{
public:
	float x, y;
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
	Vec3f Origin;
	Vec3f Direction;

	Ray(Vec3f Direction, Vec3f Origin) : Direction(Direction), Origin(Origin) {
		if (std::abs(this->Direction.MagnitudeSquare() - 1) >= TOLERANCE)
			this->Direction.Normalise();
	}
	Ray() = default; // probably not safe as i can do not normalised, but oh well
};