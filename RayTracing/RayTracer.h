#pragma once
#include <cfloat>
#include <optional>
#include <vector>
#include "Generator.h"

class Ray;
class Scene;

template<typename T>
class Vec3;
using Vec3f = Vec3<float>;

struct IntersectionRecord;
class Color;
class Window;
class Camera;
class LightSource;
class AssetManager;

class RayTracer
{
public:
	//will return CLOSEST intersection
	std::optional<IntersectionRecord> CastRay(const Ray& ray, const Scene& scene, float maxDistance = FLT_MAX) const;
	std::optional<IntersectionRecord> CastRay(const Vec3f& Origin, const Vec3f& Direction, const Scene& scene, float maxDistance = FLT_MAX) const;

	generator<IntersectionRecord> IntersectRay(Ray ray, const Scene& scene, float maxDistance = FLT_MAX) const;
	generator<IntersectionRecord> IntersectRay(Vec3f Origin, Vec3f Direction, const Scene& scene, float maxDistance = FLT_MAX) const;

	std::vector<IntersectionRecord> GetAllRayIntersections(const Ray& ray, const Scene& scene, float maxDistance = FLT_MAX) const;
	std::vector<IntersectionRecord> GetAllRayIntersections(const Vec3f& Origin, const Vec3f& Direction, const Scene& scene, float maxDistance = FLT_MAX) const;

	//returns true if there is an intersection
	bool CastSimpleShadowRay(const Ray& ray, const Scene& scene, float maxDistance = FLT_MAX) const;
	bool CastSimpleShadowRay(const Vec3f& Origin, const Vec3f& Direction, const Scene& scene, float maxDistance = FLT_MAX) const;
	//returns true if light source is visible
	bool IsLightSourceVisible(const Vec3f& Origin, const LightSource& lightSource, const Scene& scene, float maxDistance = FLT_MAX) const;

	Color GetShadowTransmission(Ray ray, const Scene& scene,const AssetManager& assets, float maxDistance = FLT_MAX) const;
	Color GetShadowTransmission(const Vec3f& Origin, const LightSource& lightSource, const Scene& scene, const AssetManager& assets, float maxDistance = FLT_MAX) const;

	Color TraceRay(const Ray& ray, const Scene& scene, const AssetManager& assets, int depth, float maxDistance = FLT_MAX) const;

	Vec3f GetRayDirectionForPixel(int x, int y,const Window& window,const Camera& camera) const;
	Ray GetRayForPixel(int x, int y,const Window& window,const Camera& camera) const;

	Vec3f ReflectDirection(const Vec3f& direction,const Vec3f& normal) const;

	//nullopt if total inner reflection happens
	std::optional<Vec3f> RefractDirection(const Vec3f& direction, const Vec3f& normal, float refractionRatio) const;


};

