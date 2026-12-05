#pragma once
#include <cfloat>
#include "Vectors.h"
#include "StringId.h"


class Object;

struct IntersectionRecord
{
	bool Intersected = false;
	float distance = FLT_MAX;
	Vec3f smoothNormal = { 0.f, 0.f, 0.f };
	Vec3f faceNormal = { 0.f, 0.f, 0.f };
	Vec3f IntersectionPoint = { 0, 0, 0 };
	const Object* object = nullptr;
	StringId material;
	int faceIndex = 0;
	bool entering = true;
};