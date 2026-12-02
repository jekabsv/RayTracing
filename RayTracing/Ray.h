#pragma once
#include "Vectors.h"

class Ray
{
public:
	Vec3f Direction = { 0.f, 0.f, 0.f };
	Vec3f Origin = { 0.f, 0.f, 0.f };

	Ray(Vec3f Origin, Vec3f Direction) : Direction(Direction), Origin(Origin) {
		if (!Direction.IsNormalized())
			this->Direction.Normalize();
	}
	Ray() = default; // probably not safe as i can do not Normalized, but oh well
};