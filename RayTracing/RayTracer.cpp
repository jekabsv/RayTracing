#include "RayTracer.h"
#include "Vectors.h"
#include "Scene.h"
#include "IntersectionRecord.h"
#include "Window.h"
#include "Camera.h"
#include "AssetManager.h"
#include "Material.h"

#include <algorithm>


static Color Background(const Vec3f& d, const Vec3f& o)
{
	if (d.y < -1e-4f) {
		float t = (-3.f - o.y) / d.y;
		float x = o.x + d.x * t, z = o.z + d.z * t;
		bool odd = ((int)std::floor(x) + (int)std::floor(z)) & 1;
		return odd ? Color(0.9f) : Color(0.15f, 0.15f, 0.2f);
	}
	float k = std::clamp(d.y, 0.f, 1.f);
	return Color(0.75f, 0.85f, 1.f) * (1.f - k) + Color(0.25f, 0.45f, 0.85f) * k;
}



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

generator<IntersectionRecord> RayTracer::IntersectRay(Ray ray, const Scene& scene, float maxDistance) const
{
	for (const auto& x : scene.GetObjects())
	{
		if (!x.DoesRayIntersectCrude(ray))
			continue;
		if (auto hit = x.GetRayIntersection(ray, maxDistance))
		{
			co_yield hit.value();
		}
	}
}

generator<IntersectionRecord> RayTracer::IntersectRay(Vec3f Origin, Vec3f Direction, const Scene& scene, float maxDistance) const
{
	for (const auto &x : IntersectRay(Ray(Origin, Direction), scene, maxDistance))
	{
		co_yield x;
	}
}

std::vector<IntersectionRecord> RayTracer::GetAllRayIntersections(const Ray& ray, const Scene& scene, float maxDistance) const
{
	std::vector<IntersectionRecord> intersections;
	for (auto hit : IntersectRay(ray, scene, maxDistance))
	{
		intersections.push_back(hit);
	}
	return intersections;
}
std::vector<IntersectionRecord> RayTracer::GetAllRayIntersections(const Vec3f& Origin, const Vec3f& Direction, const Scene& scene, float maxDistance) const
{
	return GetAllRayIntersections(Ray(Origin, Direction), scene, maxDistance);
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

Color RayTracer::GetShadowTransmission(Ray ray, const Scene& scene, const AssetManager& assets, float maxDistance) const
{
	Color finalTransmission(1.f);
	for (const auto &hit : IntersectRay(ray, scene, maxDistance))
	{
		const Material* material = assets.GetMaterial(hit.material);
		if (!material)
			continue;

		if (material->transmission == 0.0f)
			return Color(0.f);

		finalTransmission = finalTransmission * material->transmission * material->glassTint;

		if(finalTransmission.MaxComponent() <= 0.01)
			return Color(0.f);
	}
	return finalTransmission;
}
Color RayTracer::GetShadowTransmission(const Vec3f& Origin, const LightSource& lightSource, const Scene& scene, const AssetManager& assets, float maxDistance) const
{
	const Vec3f lightDir = (lightSource.Position - Origin).Normalize();
	return GetShadowTransmission(Ray(Origin, lightDir), scene, assets, maxDistance);
}

Color RayTracer::TraceRay(const Ray& ray, const Scene& scene, const AssetManager& assets, int depth, float maxDistance) const
{
	if (depth <= 0)
		return scene.AmbientColor;

	auto hit = CastRay(ray, scene);
	if (!hit)
		return Background(ray.Direction, ray.Origin);

	const Material* material = assets.GetMaterial(hit->material);
	if (!material)
		return scene.AmbientColor;

	

	Vec3f dir = ray.Direction;
	const bool entering = hit->entering;


	Vec3f normal = entering ? hit->smoothNormal : -hit->smoothNormal;
	if (dir.DotProduct(normal) >= 0.f)
		normal = entering ? hit->faceNormal : -hit->faceNormal;



	float cosI = std::clamp(-dir.DotProduct(normal), 0.0f, 1.0f);
	const Vec3f view = -dir;

	Color finalColor(0.0f);


	/*std::vector<const LightSource*> visibleSources;
	for (const auto& x : scene.GetLightSources())
	{
		Vec3f directionToLight = x.Position - hit->IntersectionPoint;
		float distToLight = directionToLight.Magnitude();

		const Vec3f shadowOrigin = hit->IntersectionPoint + normal * RAY_ORIGIN_OFFSET_BIAS;
		if (IsLightSourceVisible(shadowOrigin, x, scene, distToLight))
			visibleSources.push_back(&x);
	}*/

	struct LightSample
	{
		const LightSource* source;
		Color transmission;
	};
	std::vector<LightSample> visibleSources;
	for (const auto& x : scene.GetLightSources())
	{
		Vec3f directionToLight = x.Position - hit->IntersectionPoint;
		float distToLight = directionToLight.Magnitude();
		Vec3f lightDir = directionToLight / distToLight;

		const Vec3f shadowOrigin = hit->IntersectionPoint + normal * RAY_ORIGIN_OFFSET_BIAS;
		Ray shadowRay(shadowOrigin, lightDir);

		Color transmission = GetShadowTransmission(shadowRay, scene, assets, distToLight);

		if (transmission.MaxComponent() > 0.01f)
		{
			visibleSources.push_back({ &x, transmission });
		}
	}
	

	if (entering && material->transmission < 1.f) //Reflection
	{
		Color local = scene.AmbientColor * material->albedo + material->emission;
		for (const auto &x : visibleSources)
		{
			Vec3f lightDir = (x.source->Position - hit->IntersectionPoint).Normalize();
			Vec3f halfDir = (view + lightDir).Normalize();

			float nDotL = normal.DotProduct(lightDir);
			float nDotH = normal.DotProduct(halfDir);
			float vDotH = view.DotProduct(halfDir);

			local += (Color::Diffuse(x.source->color, material->albedo, nDotL) +
				Color::Highlight(x.source->color, material->specular, vDotH, nDotH, nDotL, material->shininess))
				* x.transmission;
		}
		Color fo = Color::GetSchlik(material->specular, cosI);
		Color reflection(0.f);

		if (material->specular.MaxComponent() > 0.f)
		{
			Vec3f reflectedDir = ReflectDirection(dir, normal);
			Ray reflectedRay(hit->IntersectionPoint + normal * RAY_ORIGIN_OFFSET_BIAS, reflectedDir);
			reflection = TraceRay(reflectedRay, scene, assets, depth - 1, maxDistance);
		}
		finalColor += (local + fo * reflection) * (1.0f - material->transmission);
	}



	if (material->transmission > 0.f)
	{
		float n1 = entering ? 1.0f : material->indexOfRefraction;
		float n2 = entering ? material->indexOfRefraction : 1.0f;
		float eta = n1 / n2;

		float sqrtF0 = (n1 - n2) / (n1 + n2);
		float f0g = sqrtF0 * sqrtF0;

		float sin2T = eta * eta * (1.0f - cosI * cosI);
		float f = 1.0f;

		if (sin2T <= 1.0f)
		{
			float cosT = std::sqrt(1.0f - sin2T);
			float c = (n1 <= n2) ? cosI : cosT;
			f = f0g + (1.0f - f0g) * std::pow(1.0f - c, 5.0f);
		}

		Vec3f reflectedDir = ReflectDirection(dir, normal);
		Ray reflectedRay(hit->IntersectionPoint + normal * RAY_ORIGIN_OFFSET_BIAS, reflectedDir);
		Color reflected = TraceRay(reflectedRay, scene, assets, depth - 1, maxDistance);

		Color refracted(0.0f);
		if (f < 1.0f)
		{
			auto refractedDirOpt = RefractDirection(dir, normal, eta);
			if (refractedDirOpt.has_value())
			{
				Ray refractedRay(hit->IntersectionPoint - normal * RAY_ORIGIN_OFFSET_BIAS, refractedDirOpt.value());
				refracted = TraceRay(refractedRay, scene, assets, depth - 1, maxDistance);
				if (entering)
				{
					refracted = refracted * material->glassTint;
				}
			}
		}

		finalColor += (reflected * f + refracted * (1.0f - f)) * material->transmission;

		if (entering)
		{
			Color glassHighlight(0.0f);
			float shininess = material->shininess;
			for (const auto &light : visibleSources)
			{
				Vec3f lightDir = (light.source->Position - hit->IntersectionPoint).Normalize();
				Vec3f halfDir = (view + lightDir).Normalize();

				float nDotL = normal.DotProduct(lightDir);
				float nDotH = normal.DotProduct(halfDir);
				float vDotH = view.DotProduct(halfDir);

				glassHighlight += Color::Highlight(light.source->color, Color(f0g), vDotH, nDotH, nDotL, shininess)
					* light.transmission;
			}
			finalColor += glassHighlight * material->transmission;
		}

	}

	/*if (reflectivity > 0.f)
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
	}*/

	return finalColor;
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

