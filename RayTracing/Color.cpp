#include <algorithm>
#include "Color.h"
#include "Vectors.h"
#include "IntersectionRecord.h"
#include "Scene.h"
#include "Material.h"
#include "AssetManager.h"


/*Color Color::computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene)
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
}*/

Color Color::computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene, const AssetManager& assets)
{
	Color FinalColor = scene.AmbientColor;

	for (const auto& light : scene.GetLightSources())
	{
		Vec3f LightDir = light.Position - intersection.IntersectionPoint;
		LightDir.Normalize();

		float diffuse = std::max(LightDir.DotProduct(intersection.Normal), 0.f);

		const Material* material = assets.GetMaterial(intersection.material);

		FinalColor += (light.color * material->albedo * diffuse);
	}

	return FinalColor;
}
