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
	for (const auto& x : colliders)
		if (x->IsPointInside(point, transform))
			return true;
	return false;
}
bool Object::DoesRayIntersectCrude(const Ray &ray) const
{
	for (const auto& x : colliders)
		if (x->DoesRayIntersect(ray, transform))
			return true;
	return false;
}

std::optional<IntersectionRecord> Object::GetRayIntersection(const Ray& ray, float maxDistance) const
{
	auto hit = mesh.GetRayIntersection(ray, transform, maxDistance);
	if (hit)
		hit->object = this;
	return hit;
}

bool Object::GetRayIntersection(const Ray& ray, IntersectionRecord& intersection) const
{
	intersection.object = this;
	return mesh.GetRayIntersection(ray, this->transform, intersection);;
}
