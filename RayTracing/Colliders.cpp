#include "Colliders.h"
#include "math.h"
#include <algorithm>

bool CollisionSphere::DoesRayIntersect(const Ray& ray, const Transform& ParentTransform) const
{
	
	const Vec3f globalPos = math::TransformPoint(CenterPos, ParentTransform);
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
	const Vec3f globalPos = math::TransformPoint(CenterPos, ParentTransform);
	const float ScaledRadius = Radius * std::max(ParentTransform.Scale.x, std::max(ParentTransform.Scale.y, ParentTransform.Scale.z));

	const Vec3f dif = point - globalPos;
	return dif.MagnitudeSq() < ScaledRadius * ScaledRadius;
}

bool CollisionBox::IsPointInside(const Vec3f& point, const Transform& ParentTransform) const
{
	Vec3f worldCenter = math::TransformPoint(CenterPos, ParentTransform);
	Vec3f diff = point - worldCenter;

	Vec3f uX = math::TransformPoint(Vec3f(1.f, 0.f, 0.f), ParentTransform);
	Vec3f uY = math::TransformPoint(Vec3f(0.f, 1.f, 0.f), ParentTransform);
	Vec3f uZ = math::TransformPoint(Vec3f(0.f, 0.f, 1.f), ParentTransform);

	float scaleX = uX.Magnitude();
	float scaleY = uY.Magnitude();
	float scaleZ = uZ.Magnitude();

	Vec3f dirX = (scaleX > 1e-6f) ? (uX / scaleX) : Vec3f(1.f, 0.f, 0.f);
	Vec3f dirY = (scaleY > 1e-6f) ? (uY / scaleY) : Vec3f(0.f, 1.f, 0.f);
	Vec3f dirZ = (scaleZ > 1e-6f) ? (uZ / scaleZ) : Vec3f(0.f, 0.f, 1.f);

	float localX = diff.DotProduct(dirX);
	float localY = diff.DotProduct(dirY);
	float localZ = diff.DotProduct(dirZ);

	float worldHalfWidth = HalfWidth * scaleX;
	float worldHalfHeight = HalfHeight * scaleY;
	float worldHalfDepth = HalfDepth * scaleZ;

	return std::abs(localX) <= worldHalfWidth &&
		std::abs(localY) <= worldHalfHeight &&
		std::abs(localZ) <= worldHalfDepth;
}

bool CollisionBox::DoesRayIntersect(const Ray& ray, const Transform& ParentTransform) const
{
	Vec3f worldCenter = math::TransformPoint(CenterPos, ParentTransform);
	Vec3f diff = worldCenter - ray.Origin;

	Vec3f uX = math::TransformPoint(Vec3f(1.f, 0.f, 0.f), ParentTransform);
	Vec3f uY = math::TransformPoint(Vec3f(0.f, 1.f, 0.f), ParentTransform);
	Vec3f uZ = math::TransformPoint(Vec3f(0.f, 0.f, 1.f), ParentTransform);

	float scaleX = uX.Magnitude();
	float scaleY = uY.Magnitude();
	float scaleZ = uZ.Magnitude();

	Vec3f dirX = (scaleX > 1e-6f) ? (uX / scaleX) : Vec3f(1.f, 0.f, 0.f);
	Vec3f dirY = (scaleY > 1e-6f) ? (uY / scaleY) : Vec3f(0.f, 1.f, 0.f);
	Vec3f dirZ = (scaleZ > 1e-6f) ? (uZ / scaleZ) : Vec3f(0.f, 0.f, 1.f);

	float worldHalfWidth = HalfWidth * scaleX;
	float worldHalfHeight = HalfHeight * scaleY;
	float worldHalfDepth = HalfDepth * scaleZ;

	float halfExtents[3] = { worldHalfWidth, worldHalfHeight, worldHalfDepth };
	Vec3f axes[3] = { dirX, dirY, dirZ };

	float tMin = 0.0f;
	float tMax = std::numeric_limits<float>::max();

	for (int i = 0; i < 3; ++i)
	{
		float e = diff.DotProduct(axes[i]);
		float f = ray.Direction.DotProduct(axes[i]);

		if (std::abs(f) > 1e-6f)
		{
			float t1 = (e - halfExtents[i]) / f;
			float t2 = (e + halfExtents[i]) / f;

			if (t1 > t2) std::swap(t1, t2);

			tMin = std::max(tMin, t1);
			tMax = std::min(tMax, t2);

			if (tMin > tMax)
				return false;
		}
		else
		{
			if (-halfExtents[i] > e || halfExtents[i] < e)
				return false;
		}
	}

	return true;
}