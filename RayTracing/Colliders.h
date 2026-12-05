#pragma once
#include "Vectors.h"
#include "Transform.h"
#include "Ray.h"

class Collider
{
public:
	Vec3f CenterPos = { 0.f, 0.f, 0.f };

	Collider(Vec3f CenterPos) : CenterPos(CenterPos) {};
	Collider() = default;
	virtual ~Collider() = default;

	virtual bool IsPointInside(const Vec3f &point) const { return IsPointInside(point, Transform::UnitTransform()); };
	virtual bool DoesRayIntersect(const Ray &ray) const { return DoesRayIntersect(ray, Transform::UnitTransform()); };

	virtual bool IsPointInside(const Vec3f& point, const Transform& ParentTransform) const { return false; };
	virtual bool DoesRayIntersect(const Ray& ray, const Transform& ParentTransform) const { return false; };

};
class CollisionBox : public Collider
{
public:
	float HalfWidth = 0.f, HalfHeight = 0.f, HalfDepth = 0.f;

	CollisionBox(float HalfWidth, float HalfHeight, float HalfDepth, Vec3f CenterPos) :
		HalfWidth(HalfWidth), HalfHeight(HalfHeight), HalfDepth(HalfDepth), Collider(CenterPos) {
	};
	CollisionBox() = default;

	bool IsPointInside(const Vec3f& point, const Transform& ParentTransform) const override;
	bool DoesRayIntersect(const Ray& ray, const Transform& ParentTransform) const override;
};
class CollisionSphere : public Collider
{
public:
	float Radius = 0.f;

	CollisionSphere(float Radius, Vec3f CenterPos) : Radius(Radius), Collider(CenterPos) {};
	CollisionSphere() = default;

	bool IsPointInside(const Vec3f& point, const Transform& ParentTransform) const override;
	bool DoesRayIntersect(const Ray& ray, const Transform& ParentTransform) const override;
};