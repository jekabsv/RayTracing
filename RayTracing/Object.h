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
	Object(Mesh mesh, Vec3f position, Color color) : mesh(mesh), position(position), color(color) {};
	Object() = default;

	const Mesh& GetMesh() const;
	void SetMesh(Mesh mesh) { this->mesh = mesh; };

	void AddCollider(std::unique_ptr<Collider> collider);

	//Crudely checks if intersects using colliders
	bool DoesPointIntersectCrude(Vec3f point);
	bool DoesRayIntersectCrude(Ray ray);

	//Exact Precise intersection with mesh itself
	// Returns CLOSEST intersection in direciton of the ray
	bool GetRayIntersection(Ray ray, IntersectionRecord& intersection) const;
};