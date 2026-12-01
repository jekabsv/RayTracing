#include "RayTracer.h"
#include "Vectors.h"
#include "Scene.h"
#include "IntersectionRecord.h"
#include "Window.h"
#include "Camera.h"

bool RayTracer::CastRay(const Ray &ray, const Scene& scene, IntersectionRecord& intersection) const
{
	IntersectionRecord A;
	for (const auto& x : scene.GetObjects())
	{
		if (!x.DoesRayIntersectCrude(ray))
			continue;
		IntersectionRecord B;
		x.GetRayIntersection(ray, B);
		if (B.distance < A.distance)
			A = B;
	}
	intersection = A;
	return A.Intersected;
}

bool RayTracer::CastRay(const Vec3f &Origin, const Vec3f &Direction, const Scene& scene, IntersectionRecord& intersection) const
{
	return CastRay(Ray(Origin, Direction), scene, intersection);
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

Color RayTracer::TraceRay(const Ray& ray, const Scene& scene, const Color& ambientColor, int depth) const
{
	if (depth <= 0)
		return ambientColor;

	IntersectionRecord intersection;
	if (!CastRay(ray, scene, intersection))
		return ambientColor;

	return Color();
}


Vec3f RayTracer::GetRayDirectionForPixel(int x, int y, const Window& window, const Camera& camera) const
{
	const float aspect = (float)window.GetDimensions().x / (float)window.GetDimensions().y;
	const float scale = std::tan(camera.GetFOV() * 0.5f);

	const float _x = (2.0f * (y + 0.5f) / window.GetDimensions().x - 1.0f) * aspect * scale;
	const float _y = (1.0f - 2.0f * (x + 0.5f) / window.GetDimensions().y) * scale;

	Vec3f direction(_x, _y, -1.0f);
	direction.Normalise();
	return direction;
}

Ray RayTracer::GetRayForPixel(int x, int y,const Window& window,const Camera& camera) const
{
	return Ray(camera.GetPosition(), GetRayDirectionForPixel(x, y, window, camera));
}

