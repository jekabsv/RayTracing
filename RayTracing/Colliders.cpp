#include "Colliders.h"
#include <algorithm>

bool CollisionBox::IsPointInside(Vec3f point)
{
	Vec3f dif = point - CenterPos;
	return (std::abs(dif.x) < HalfWidth &&
		std::abs(dif.y) < HalfHeight &&
		std::abs(dif.z) < HalfDepth);
}

bool CollisionSphere::IsPointInside(Vec3f point)
{
	Vec3f dif = point - CenterPos;
	return dif.MagnitudeSquare() < Radius * Radius;
}
bool CollisionSphere::DoesRayIntersect(Ray ray)
{
	Vec3f dif = CenterPos - ray.Origin;
	float dot = dif.DotProduct(ray.Direction);
	if (dot < 0)
		return false; // ray is directional so what is behind is not taken into account
	float DistSq = dif.MagnitudeSquare() - dot * dot;
	if (DistSq > Radius * Radius)
		return false;
	return true;
}

