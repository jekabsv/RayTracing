#include "Scene.h"

void Scene::AddObject(Object& object)
{
	Objects.push_back(std::move(object));
}
void Scene::AddLightSource(const LightSource& light)
{
	LightSources.push_back(light);
}

const std::vector<Object>& Scene::GetObjects() const
{
	return Objects;
}
const std::vector<LightSource>& Scene::GetLightSources() const
{
	return LightSources;
}
