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
		std::array<int, 3> NormalIndices,
		StringId materialName = "default") :
		VertexIndices(VertexIndices), UVIndices(UVIndices), NormalIndices(NormalIndices), materialName(materialName) {
	};
	Face() = default;
	std::array<int, 3> VertexIndices;
	std::array<int, 3> UVIndices;
	std::array<int, 3> NormalIndices;
	StringId materialName;
};

class Mesh
{
public:
	Mesh() = default;
	std::vector<Vec3f> Vertices;
	std::vector<Vec2f> UVs;
	std::vector<Vec3f> Normals;
	std::vector<Face> faces;

	static Mesh CubeMesh(float size, StringId MaterialName = "default");
	static Mesh RectangleMesh(float halfWidth, float halfHeight, float halfDepth, StringId MaterialName = "default");
	static Mesh SphereMesh(float radius = 1.0f, StringId MaterialName = "default", int latitudeSegments = 16, int longitudeSegments = 32);

	// Returns CLOSEST intersection in direciton of the ray
	std::optional<IntersectionRecord> GetRayIntersection(const Ray& ray, const Transform& parentTransform, float maxDistance = FLT_MAX) const;

	bool DoesRayIntersect(const Ray& ray, const Transform& parentTransform, float maxDistance = FLT_MAX) const;
};