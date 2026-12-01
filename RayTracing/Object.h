#pragma once
#include "Mesh.h"
#include "Colliders.h"
#include "Color.h"
#include <memory>


class Object
{
	Mesh mesh;
	std::vector<std::unique_ptr<Collider>> colliders;
public:
	Vec3f position = { 0, 0, 0 };
	Color color; //to be changed to material
	Object(const Mesh &mesh, const Vec3f &position, const Color &color) : mesh(mesh), position(position), color(color) {};
	Object() = default;

	const Mesh& GetMesh() const;
	void SetMesh(const Mesh &mesh) { this->mesh = mesh; };

	void AddCollider(std::unique_ptr<Collider> collider);

	//Crudely checks if intersects using colliders
	bool DoesPointIntersectCrude(const Vec3f &point) const;
	bool DoesRayIntersectCrude(const Ray &ray) const;

	//Exact Precise intersection with mesh itself
	// Returns CLOSEST intersection in direciton of the ray
	bool GetRayIntersection(Ray ray, IntersectionRecord& intersection) const;
};