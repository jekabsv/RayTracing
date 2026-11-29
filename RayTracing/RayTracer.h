#pragma once

class Ray;
class Scene;
class Vec3f;
struct IntersectionRecord;
class Color;
class Window;
class Camera;

class RayTracer
{
public:
	bool CastRay(Ray ray, const Scene& scene, IntersectionRecord& intersection);
	bool CastRay(Vec3f Origin, Vec3f Direction, const Scene& scene, IntersectionRecord& intersection);

	//std::optional<IntersectionRecord> CastRay(const Ray& ray, const Scene& scene) const;
	//std::optional<IntersectionRecord> CastRay(const Vec3f& Origin, const Vec3f& Direction, const Scene& scene) const;

	Color TraceRay(const Ray& ray, const Scene& scene, const Color& ambientColor, int depth);

	Vec3f GetRayDirectionForPixel(int x, int y, Window& window, Camera& camera);
	Ray GetRayForPixel(int x, int y, Window& window, Camera& camera);

};

