#pragma once
#include <vector>
#include <array>
#include <optional>
#include "Vectors.h"
#include "Transform.h"
#include "Ray.h"
#include "StringId.h"

struct IntersectionRecord;

struct Face
{
public:
	Face(std::array<int, 3> VertexIndices,
		std::array<int, 3> UVIndices,
		std::array<int, 3> NormalIndices) :
		VertexIndices(VertexIndices), UVIndices(UVIndices), NormalIndices(NormalIndices) {
	};
	Face() = default;
	std::array<int, 3> VertexIndices;
	std::array<int, 3> UVIndices;
	std::array<int, 3> NormalIndices;
	StringId MaterialName;
};

class Mesh
{
public:
	Mesh() = default;
	std::vector<Vec3f> Vertices;
	std::vector<Vec2f> UVs;
	std::vector<Vec3f> Normals;
	std::vector<Face> faces;

	static Mesh CubeMesh() { return Mesh(); };
	static Mesh SphereMesh(float radius = 1.0f, int latitudeSegments = 16, int longitudeSegments = 32);

	// Returns CLOSEST intersection in direciton of the ray
	bool GetRayIntersection(const Ray &ray, IntersectionRecord& intersection) const; //depricated
	bool GetRayIntersection(const Ray &ray, const Transform& parentTransform, IntersectionRecord& intersection) const; //depricated

	std::optional<IntersectionRecord> GetRayIntersection(const Ray& ray, const Transform& parentTransform, float maxDistance = FLT_MAX) const;
};