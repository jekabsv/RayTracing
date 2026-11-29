#include "RayTracer.h"
#include "Vectors.h"
#include "Scene.h"
#include "IntersectionRecord.h"
#include "Window.h"
#include "Camera.h"

bool RayTracer::CastRay(Ray ray, const Scene& scene, IntersectionRecord& intersection)
{
	IntersectionRecord A;
	for (const auto& x : scene.Objects)
	{
		IntersectionRecord B;
		x.GetRayIntersection(ray, B);
		if (B.distance < A.distance)
			A = B;
	}
	intersection = A;
	return A.Intersected;
}

bool RayTracer::CastRay(Vec3f Origin, Vec3f Direction, const Scene& scene, IntersectionRecord& intersection)
{
	return CastRay(Ray(Direction, Origin), scene, intersection);
}

Color RayTracer::TraceRay(const Ray& ray, const Scene& scene, const Color& ambientColor, int depth)
{
	if (depth <= 0)
		return ambientColor;

	IntersectionRecord intersection;
	if (!CastRay(ray, scene, intersection))
		return ambientColor;



	return Color();
}


Vec3f RayTracer::GetRayDirectionForPixel(int x, int y, Window& window, Camera& camera)
{
	float aspect = (float)window.Width / (float)window.Height;
	float scale = std::tan(camera.FOV * 0.5f);

	float _x = (2.0f * (y + 0.5f) / window.Width - 1.0f) * aspect * scale;
	float _y = (1.0f - 2.0f * (x + 0.5f) / window.Height) * scale;

	Vec3f direction(_x, _y, -1.0f);
	direction.Normalise();
	return direction;
}

Ray RayTracer::GetRayForPixel(int x, int y, Window& window, Camera& camera)
{
	return Ray(GetRayDirectionForPixel(x, y, window, camera), camera.Position);
}

