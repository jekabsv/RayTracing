#pragma once
#include "Color.h"
#include "Object.h"
#include "LightSource.h"
#include <vector>

class Scene
{
public:
	std::vector<Object> Objects;
	std::vector<LightSource> LightSources;
	Color AmbientColor = { 0, 0, 0 };
};
