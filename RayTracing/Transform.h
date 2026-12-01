#pragma once
#include "Vectors.h"


class Transform
{
public:
	Vec3f Position = { 0.f, 0.f, 0.f };
	Vec3f Scale = { 1.f, 1.f, 1.f };
	// rotation
	Transform(const Vec3f& Position, const Vec3f& Scale = { 1.f, 1.f, 1.f }) : Position(Position), Scale(Scale) {};
	Transform() = default;
};