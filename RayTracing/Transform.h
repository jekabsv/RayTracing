#pragma once
#include "Vectors.h"


class Transform
{
public:
	Vec3f Position = { 0.f, 0.f, 0.f };
	Vec3f Scale = { 1.f, 1.f, 1.f };
	// rotation
	constexpr Transform(const Vec3f& Position, const Vec3f& Scale = { 1.f, 1.f, 1.f }) : Position(Position), Scale(Scale) {};
	constexpr Transform() = default;


	static constexpr Transform UnitTransform();
};

inline constexpr Transform Transform::UnitTransform()
{
	return Transform({ 0.f, 0.f, 0.f }, { 1.f, 1.f, 1.f });
}