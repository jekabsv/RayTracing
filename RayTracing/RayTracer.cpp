#include "RayTracer.h"
#include "Vectors.h"
#include "Scene.h"
#include "IntersectionRecord.h"
#include "Window.h"
#include "Camera.h"
#include "AssetManager.h"
#include "Material.h"

std::optional<IntersectionRecord> RayTracer::CastRay(const Ray& ray, const Scene& scene, float maxDistance) const
{
	std::optional<IntersectionRecord> closest;

	for(const auto& x : scene.GetObjects())
	{
		if (!x.DoesRayIntersectCrude(ray))
			continue;
		if (auto hit = x.GetRayIntersection(ray, maxDistance))
		{
			closest = hit;
			maxDistance = hit->distance;
		}
	}
	return closest;
}
std::optional<IntersectionRecord> RayTracer::CastRay(const Vec3f& Origin, const Vec3f& Direction, const Scene& scene, float maxDistance) const
{
	return CastRay(Ray(Origin, Direction), scene, maxDistance);
}

bool RayTracer::CastSimpleShadowRay(const Ray& ray, const Scene& scene, float maxDistance) const
{
	for (const auto& x : scene.GetObjects())
	{
		if (!x.DoesRayIntersectCrude(ray))
			continue;
		
		if (x.DoesRayIntersect(ray, maxDistance))
			return true;
	}
	return false;
}
bool RayTracer::CastSimpleShadowRay(const Vec3f& Origin, const Vec3f& Direction, const Scene& scene, float maxDistance) const
{
	return CastSimpleShadowRay(Ray(Origin, Direction), scene, maxDistance);
}

bool RayTracer::IsLightSourceVisible(const Vec3f& Origin, const LightSource& lightSource, const Scene& scene, float maxDistance) const
{
	const Vec3f lightDir = (lightSource.Position - Origin).Normalize();
	return !CastSimpleShadowRay(Origin, lightDir, scene, maxDistance);
}

//Vec3f RayTracer::GetShadowTransmission(const Vec3f& Origin, const LightSource& lightSource, const Scene& scene, float maxDistance) const
//{
//	Color transmission(1.f);
//	const Vec3f lightDir = (lightSource.Position - Origin).Normalize();
//
//	Ray shadowRay(Origin, lightDir);
//
//	float RemainingDist = maxDistance;
//
//
//	return Vec3f();
//}

Color RayTracer::TraceRay(const Ray& ray, const Scene& scene, const AssetManager& assets, int depth, float maxDistance) const
{
	if (depth <= 0)
		return scene.AmbientColor;

	auto hit = CastRay(ray, scene);
	if (!hit)
		return scene.AmbientColor;

	const Material* material = assets.GetMaterial(hit->material);
	if (!material)
		return scene.AmbientColor;

	Vec3f normal = hit->Normal;
	const bool entering = hit->entering;
	//const bool entering = ray.Direction.DotProduct(n) < 0.f;
	if (!entering)
		normal = -normal;

	std::vector<const LightSource*> visibleSources;
	for (const auto& x : scene.GetLightSources())
	{
		Vec3f directionToLight = x.Position - hit->IntersectionPoint;
		float distToLight = directionToLight.Magnitude();

		const Vec3f shadowOrigin = hit->IntersectionPoint + normal * RAY_ORIGIN_OFFSET_BIAS;
		if (IsLightSourceVisible(shadowOrigin, x, scene, distToLight))
			visibleSources.push_back(&x);
	}
	
	IntersectionRecord shaded = *hit;
	shaded.Normal = normal;
	Color FinalColor = Color::computeLocalLighting(shaded, scene, material, visibleSources, -ray.Direction);

	const float reflectivity = 0.3f;

	if (reflectivity > 0.f)
	{
		Vec3f reflectedDir = ReflectDirection(ray.Direction, normal);
		Ray reflectedRay(hit->IntersectionPoint + normal * RAY_ORIGIN_OFFSET_BIAS, reflectedDir);

		FinalColor += TraceRay(reflectedRay, scene, assets, depth - 1, maxDistance) * reflectivity;
	}

	if (material->transmission > 0.f)
	{
		const float refractionRatio = entering ? 1.f / material->indexOfRefraction : material->indexOfRefraction;

		auto refractedDir = RefractDirection(ray.Direction, normal, refractionRatio);
		if (refractedDir)
		{
			Ray refractedRay(hit->IntersectionPoint - normal * RAY_ORIGIN_OFFSET_BIAS, refractedDir.value());
			//const Color refractionWeight = material->albedo * material->transmission;
			const Color refractionWeight = material->transmission;
			FinalColor += refractionWeight * TraceRay(refractedRay, scene, assets, depth - 1, maxDistance);
		}
		else
		{
			Vec3f reflectedDir = ReflectDirection(ray.Direction, normal);
			Ray reflectedRay(hit->IntersectionPoint + normal * RAY_ORIGIN_OFFSET_BIAS, reflectedDir);
			FinalColor += TraceRay(reflectedRay, scene, assets, depth - 1, maxDistance);
		}
	}

	return FinalColor;
}


Vec3f RayTracer::GetRayDirectionForPixel(int x, int y, const Window& window, const Camera& camera) const
{
	const float aspect = (float)window.GetDimensions().x / (float)window.GetDimensions().y;
	const float scale = std::tan(camera.GetFOV() * 0.5f);

	const float _x = (2.0f * (y + 0.5f) / window.GetDimensions().x - 1.0f) * aspect * scale;
	const float _y = (1.0f - 2.0f * (x + 0.5f) / window.GetDimensions().y) * scale;

	Vec3f direction(_x, _y, -1.0f);
	direction.Normalize();
	return direction;
}
Ray RayTracer::GetRayForPixel(int x, int y,const Window& window,const Camera& camera) const
{
	return Ray(camera.GetPosition(), GetRayDirectionForPixel(x, y, window, camera));
}

Vec3f RayTracer::ReflectDirection(const Vec3f& direction, const Vec3f& normal) const
{
	return direction - normal * (2.0f * direction.DotProduct(normal));
}
std::optional<Vec3f> RayTracer::RefractDirection(const Vec3f& direction, const Vec3f& normal, float refractionRatio) const
{
	float cosI = -normal.DotProduct(direction);
	float sin2Theta = refractionRatio * refractionRatio * (1.f - cosI * cosI);

	if (sin2Theta > 1.f)
		return std::nullopt;

	float cos2 = std::sqrt(1.f - sin2Theta);

	return Vec3f(direction * refractionRatio +  normal * (refractionRatio * cosI - cos2));
}

