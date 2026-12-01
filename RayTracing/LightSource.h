#pragma once
#include "Vectors.h"
#include "Color.h"

class LightSource
{
public:
	Vec3f Position = { 0.f, 0.f, 0.f };
	Color color = { 0.f, 0.f, 0.f };
};
