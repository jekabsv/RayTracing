#pragma once
#include <cfloat>
#include "Vectors.h"

class Object;

struct IntersectionRecord
{
	bool Intersected = false;
	float distance = FLT_MAX;
	Vec3f Normal;
	Vec3f IntersectionPoint = { 0, 0, 0 };
	const Object* object = nullptr;
	int faceIndex = 0;
};