#pragma once
#include "Mesh.h"
#include "Colliders.h"
#include "Color.h"
#include <memory>
#include "Transform.h"

class Object
{
	Mesh mesh;
	std::vector<std::unique_ptr<Collider>> colliders;
public:
	Transform transform = { {0.f, 0.f, 0.f}, {0.f, 0.f, 0.f} };
	Color color; //to be changed to material
	Object(const Mesh &mesh, const Transform &transform, const Color &color) : mesh(mesh), transform(transform), color(color) {};
	Object() = default;

	const Mesh& GetMesh() const;
	void SetMesh(const Mesh &mesh) { this->mesh = mesh; };

	void AddCollider(std::unique_ptr<Collider> collider);

	//Crudely checks if intersects using colliders
	bool DoesPointIntersectCrude(const Vec3f &point) const;
	bool DoesRayIntersectCrude(const Ray &ray) const;

	//Exact Precise intersection with mesh itself
	// Returns CLOSEST intersection in direciton of the ray
	bool GetRayIntersection(const Ray& ray, IntersectionRecord& intersection) const;
	std::optional<IntersectionRecord> GetRayIntersection(const Ray& ray, float maxDistance = FLT_MAX) const;
};