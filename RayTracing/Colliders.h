#pragma once
#include "Vectors.h"

class Collider
{
public:
	Vec3f CenterPos;

	Collider(Vec3f CenterPos) : CenterPos(CenterPos) {};
	Collider() = default;

	virtual bool IsPointInside(Vec3f point) { return false; };
	virtual bool DoesRayIntersect(Ray ray) { return false; };
};
class CollisionBox : public Collider
{
public:
	float HalfWidth, HalfHeight, HalfDepth;

	CollisionBox(float HalfWidth, float HalfHeight, float HalfDepth, Vec3f CenterPos) :
		HalfWidth(HalfWidth), HalfHeight(HalfHeight), HalfDepth(HalfDepth), Collider(CenterPos) {
	};
	CollisionBox() = default;

	bool IsPointInside(Vec3f point) override;
};
class CollisionSphere : public Collider
{
public:
	float Radius;

	CollisionSphere(float Radius, Vec3f CenterPos) : Radius(Radius), Collider(CenterPos) {};
	CollisionSphere() = default;

	bool IsPointInside(Vec3f point) override;
	bool DoesRayIntersect(Ray ray) override;
};