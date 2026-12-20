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
	std::optional<IntersectionRecord> closest;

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
		{
			IntersectionRecord record;
			record.distance = dist;
			record.faceIndex = i;
			record.Intersected = true;
			record.IntersectionPoint = ray.Origin + ray.Direction * dist;
			record.material = faces[i].materialName;

			Vec3f faceNormal = E1.CrossProduct(E2).Normalize();
			record.faceNormal = faceNormal;
			record.entering = (ray.Direction.DotProduct(faceNormal) < 0.f);
			/*if (!record.entering)
				std::cout << "exiting!!\n";*/


			Vec3f N0 = Normals[faces[i].NormalIndices[0]];
			Vec3f N1 = Normals[faces[i].NormalIndices[1]];
			Vec3f N2 = Normals[faces[i].NormalIndices[2]];

			float w = 1.f - u - v;

			record.smoothNormal = (N0 * w + N1 * u + N2 * v).Normalize();
			//record.entering = ray.Direction.DotProduct(record.Normal) < 0.f;

			maxDistance = dist;
			closest = record;
		}
	}

	return closest;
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
