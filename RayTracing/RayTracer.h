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
	bool CastRay(const Ray &ray, const Scene& scene, IntersectionRecord& intersection) const;
	bool CastRay(const Vec3f &Origin, const Vec3f &Direction, const Scene& scene, IntersectionRecord& intersection) const;

	//std::optional<IntersectionRecord> CastRay(const Ray& ray, const Scene& scene) const;
	//std::optional<IntersectionRecord> CastRay(const Vec3f& Origin, const Vec3f& Direction, const Scene& scene) const;

	Color TraceRay(const Ray& ray, const Scene& scene, const Color& ambientColor, int depth) const;

	Vec3f GetRayDirectionForPixel(int x, int y,const Window& window,const Camera& camera) const;
	Ray GetRayForPixel(int x, int y,const Window& window,const Camera& camera) const;

};

