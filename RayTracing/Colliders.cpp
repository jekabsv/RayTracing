#include "Colliders.h"
#include <algorithm>

bool CollisionBox::IsPointInside(const Vec3f &point) const
{
	const Vec3f dif = point - CenterPos;
	return (std::abs(dif.x) < HalfWidth &&
		std::abs(dif.y) < HalfHeight &&
		std::abs(dif.z) < HalfDepth);
}

bool CollisionSphere::DoesRayIntersect(const Ray& ray, const Transform& ParentTransform) const
{
	const Vec3f globalPos = CenterPos.GetTransformed(ParentTransform);
	const float ScaledRadius = Radius * std::max(ParentTransform.Scale.x, std::max(ParentTransform.Scale.y, ParentTransform.Scale.z));

	const Vec3f dif = globalPos - ray.Origin;

	if (dif.MagnitudeSq() < ScaledRadius * ScaledRadius)
		return true;


	const float dot = dif.DotProduct(ray.Direction);
	if (dot < 0)
		return false; // ray is directional so what is behind is not taken into account
	float DistSq = dif.MagnitudeSq() - dot * dot;
	if (DistSq > ScaledRadius * ScaledRadius)
		return false;
	return true;
}
bool CollisionSphere::IsPointInside(const Vec3f& point, const Transform& ParentTransform) const
{
	const Vec3f globalPos = CenterPos.GetTransformed(ParentTransform);
	const float ScaledRadius = Radius * std::max(ParentTransform.Scale.x, std::max(ParentTransform.Scale.y, ParentTransform.Scale.z));

	const Vec3f dif = point - globalPos;
	return dif.MagnitudeSq() < ScaledRadius * ScaledRadius;
}