#include "Color.h"
#include "Vectors.h"
#include "IntersectionRecord.h"
#include "Scene.h"
#include <algorithm>




Color Color::computeLighting(const IntersectionRecord& intersection, const Scene& scene)
{
	Color FinalColor = scene.AmbientColor;

	for (const auto& light : scene.GetLightSources())
	{
		Vec3f LightDir = light.Position - intersection.IntersectionPoint;
		LightDir.Normalize();

		float diffuse = std::max(LightDir.DotProduct(intersection.Normal), 0.f);

		FinalColor += (light.color * intersection.object->color * diffuse);
	}

	return FinalColor;
}
