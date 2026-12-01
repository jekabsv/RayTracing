#pragma once
#include "Color.h"
#include "Object.h"
#include "LightSource.h"
#include <vector>

class Scene
{
	std::vector<Object> Objects;
	std::vector<LightSource> LightSources;
public:
	Color AmbientColor = { 0, 0, 0 };
	void AddObject(Object &object);
	void AddLightSource(const LightSource &light);
	const std::vector<Object>& GetObjects() const;
	const std::vector<LightSource>& GetLightSources() const;
};
