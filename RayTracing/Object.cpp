#include "Object.h"
#include "IntersectionRecord.h"

const Mesh& Object::GetMesh() const
{
	return mesh;
}

void Object::AddCollider(std::unique_ptr<Collider> collider)
{
	colliders.push_back(std::move(collider));
}

bool Object::DoesPointIntersectCrude(const Vec3f &point) const
{
	Vec3f localPoint = point - position;
	for (const auto& x : colliders)
		if (x->IsPointInside(localPoint))
			return true;
	return false;
}
bool Object::DoesRayIntersectCrude(const Ray &ray) const
{
	Ray localRay;
	localRay.Origin = ray.Origin - position;
	localRay.Direction = ray.Direction;

	for (const auto& x : colliders)
		if (x->DoesRayIntersect(localRay))
			return true;
	return false;
}

bool Object::GetRayIntersection(Ray ray, IntersectionRecord& intersection) const
{
	intersection.object = this;
	return mesh.GetRayIntersection(ray, intersection);;
}
