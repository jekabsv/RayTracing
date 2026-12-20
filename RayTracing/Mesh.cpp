#include "Mesh.h"
#include "Constants.h"
#include "IntersectionRecord.h"
#include "Object.h"
#include "math.h"
#include <cmath>
#include <numbers>
#include "StringId.h"

void AddFace(Mesh& mesh, int v0, int v1, int v2, int v3, int normalIdx, StringId MaterialName)
{
	mesh.faces.emplace_back(
		std::array<int, 3>{v0, v1, v2},
		std::array<int, 3>{0, 0, 0},
		std::array<int, 3>{normalIdx, normalIdx, normalIdx},
		MaterialName
	);
	mesh.faces.emplace_back(
		std::array<int, 3>{v0, v2, v3},
		std::array<int, 3>{0, 0, 0},
		std::array<int, 3>{normalIdx, normalIdx, normalIdx},
		MaterialName
	);
}

Mesh Mesh::RectangleMesh(float halfWidth, float halfHeight, float halfDepth, StringId MaterialName)
{
	Mesh mesh;

	mesh.Vertices = {
		Vec3f(-halfWidth, -halfHeight, -halfDepth),
		Vec3f(halfWidth, -halfHeight, -halfDepth),
		Vec3f(halfWidth, -halfHeight,  halfDepth),
		Vec3f(-halfWidth, -halfHeight,  halfDepth),
		Vec3f(-halfWidth,  halfHeight, -halfDepth),
		Vec3f(halfWidth,  halfHeight, -halfDepth),
		Vec3f(halfWidth,  halfHeight,  halfDepth),
		Vec3f(-halfWidth,  halfHeight,  halfDepth)
	};

	mesh.UVs.push_back(Vec2f(0.0f, 0.0f));

	mesh.Normals = {
		Vec3f(0.0f,  0.0f,  1.0f),
		Vec3f(0.0f,  0.0f, -1.0f),
		Vec3f(-1.0f,  0.0f,  0.0f),
		Vec3f(1.0f,  0.0f,  0.0f),
		Vec3f(0.0f,  1.0f,  0.0f),
		Vec3f(0.0f, -1.0f,  0.0f)
	};

	AddFace(mesh, 3, 2, 6, 7, 0, MaterialName);
	AddFace(mesh, 1, 0, 4, 5, 1, MaterialName);
	AddFace(mesh, 0, 3, 7, 4, 2, MaterialName);
	AddFace(mesh, 2, 1, 5, 6, 3, MaterialName);
	AddFace(mesh, 7, 6, 5, 4, 4, MaterialName);
	AddFace(mesh, 0, 1, 2, 3, 5, MaterialName);

	return mesh;
}
Mesh Mesh::CubeMesh(float size, StringId MaterialName)
{
	float h = size * 0.5f;
	return RectangleMesh(h, h, h, MaterialName);
}
Mesh Mesh::SphereMesh(float radius, StringId MaterialName, int latitudeSegments, int longitudeSegments)
{
	Mesh mesh;

	for (int i = 0; i <= latitudeSegments; i++)
	{
		float theta = i * static_cast<float>(std::numbers::pi) / latitudeSegments;
		float sinTheta = std::sin(theta);
		float cosTheta = std::cos(theta);

		for (int j = 0; j <= longitudeSegments; ++j)
		{
			float phi = j * 2.0f * static_cast<float>(std::numbers::pi) / longitudeSegments;
			float x = std::cos(phi) * sinTheta;
			float y = cosTheta;
			float z = std::sin(phi) * sinTheta;

			Vec3f pos(x * radius, y * radius, z * radius);
			mesh.Vertices.push_back(pos);
			mesh.Normals.push_back(Vec3f(x, y, z));
		}
	}

	for (int i = 0; i < latitudeSegments; ++i)
	{
		for (int j = 0; j < longitudeSegments; ++j)
		{
			int current = i * (longitudeSegments + 1) + j;
			int next = current + longitudeSegments + 1;

			int idx1 = current;
			int idx2 = next;
			int idx3 = current + 1;
			int idx4 = next + 1;

			mesh.faces.emplace_back(
				std::array<int, 3>{idx1, idx4, idx2},
				std::array<int, 3>{0, 0, 0},
				std::array<int, 3>{idx1, idx4, idx2},
				MaterialName
			);

			mesh.faces.emplace_back(
				std::array<int, 3>{idx1, idx3, idx4},
				std::array<int, 3>{0, 0, 0},
				std::array<int, 3>{idx1, idx3, idx4},
				MaterialName
			);
		}
	}
	return mesh;
}

std::optional<IntersectionRecord> Mesh::GetRayIntersection(const Ray& ray, const Transform& parentTransform, float maxDistance) const
{
	const Vec3f position = parentTransform.Position;
	const Vec3f scale = parentTransform.Scale;

	Vec3f localOrigin = ray.Origin;
	localOrigin -= position;
	localOrigin /= scale;
	Vec3f localDir = ray.Direction;
	localDir /= scale;

	int   bestFace = -1;
	float bestU = 0.f, bestV = 0.f;
	float bestT = maxDistance;

	for (int i = 0; i < (int)faces.size(); i++)
	{
		const Vec3f& V0 = Vertices[faces[i].VertexIndices[0]];
		const Vec3f& V1 = Vertices[faces[i].VertexIndices[1]];
		const Vec3f& V2 = Vertices[faces[i].VertexIndices[2]];

		const Vec3f E1 = V1 - V0;
		const Vec3f E2 = V2 - V0;

		const Vec3f P = localDir.CrossProduct(E2);
		const float det = E1.DotProduct(P);
		if (std::abs(det) < TOLERANCE)
			continue;
		const float invDet = 1.f / det;

		const Vec3f T = localOrigin - V0;
		const float u = T.DotProduct(P) * invDet;
		if (u < 0.f || u > 1.f)
			continue;

		const Vec3f Q = T.CrossProduct(E1);
		const float v = localDir.DotProduct(Q) * invDet;
		if (v < 0.f || u + v > 1.f)
			continue;

		const float t = E2.DotProduct(Q) * invDet;
		if (t < TOLERANCE || t >= bestT)
			continue;

		bestT = t; bestU = u; bestV = v; bestFace = i;
	}

	if (bestFace < 0)
		return std::nullopt;

	const Face& f = faces[bestFace];
	const Vec3f& V0 = Vertices[f.VertexIndices[0]];
	const Vec3f E1 = Vertices[f.VertexIndices[1]] - V0;
	const Vec3f E2 = Vertices[f.VertexIndices[2]] - V0;

	IntersectionRecord record;
	record.distance = bestT;
	record.faceIndex = bestFace;
	record.Intersected = true;
	record.material = f.materialName;
	record.IntersectionPoint = ray.Origin + ray.Direction * bestT;

	Vec3f faceN = E1.CrossProduct(E2);
	faceN /= scale;
	record.faceNormal = faceN.Normalize();
	record.entering = ray.Direction.DotProduct(record.faceNormal) < 0.f;

	const float w = 1.f - bestU - bestV;
	Vec3f smoothN = Normals[f.NormalIndices[0]] * w + Normals[f.NormalIndices[1]] * bestU + Normals[f.NormalIndices[2]] * bestV;
	smoothN /= scale;
	record.smoothNormal = smoothN.Normalize();

	return record;
}

bool Mesh::DoesRayIntersect(const Ray& ray, const Transform& parentTransform, float maxDistance) const
{
	const Vec3f position = parentTransform.Position;
	const Vec3f scale = parentTransform.Scale;
	for (int i = 0; i < faces.size(); i++)
	{

		Vec3f V0 = math::TransformPoint(Vertices[faces[i].VertexIndices[0]], (parentTransform));
		Vec3f V1 = math::TransformPoint(Vertices[faces[i].VertexIndices[1]], (parentTransform));
		Vec3f V2 = math::TransformPoint(Vertices[faces[i].VertexIndices[2]], (parentTransform));

		//Moller–Trumbore or smth

		Vec3f E1 = V1 - V0;
		Vec3f E2 = V2 - V0;

		Vec3f P = ray.Direction.CrossProduct(E2);
		float dot = E1.DotProduct(P);

		if (std::abs(dot) < TOLERANCE) // Parallel
			continue;

		Vec3f T = ray.Origin - V0;
		float u = (T.DotProduct(P)) / dot;
		if (u < 0.f || u > 1.f) // Miss
			continue;

		Vec3f Q = T.CrossProduct(E1);
		float v = ray.Direction.DotProduct(Q) / dot;
		if (v < 0.f || u + v > 1.f) // Miss
			continue;

		float dist = E2.DotProduct(Q) / dot;

		if (dist < TOLERANCE || dist >= maxDistance) // Behind
			continue;

		if (dist < maxDistance)
			return true;
	}
	return false;
}
