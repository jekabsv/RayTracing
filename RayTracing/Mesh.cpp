#include "Mesh.h"
#include "Constants.h"
#include "IntersectionRecord.h"
#include "Object.h"
#include <cmath>
#include <numbers>
#include "StringId.h"

bool Mesh::GetRayIntersection(const Ray& ray, IntersectionRecord& intersection) const
{
	return GetRayIntersection(ray, Transform::UnitTransform(), intersection);
}

bool Mesh::GetRayIntersection(const Ray& ray, const Transform& parentTransform, IntersectionRecord& intersection) const
{
	const Vec3f position = parentTransform.Position;
	const Vec3f scale = parentTransform.Scale;
	for (int i = 0; i < faces.size(); i++)
	{

		Vec3f V0 = Vertices[faces[i].VertexIndices[0]].GetTransformed(parentTransform);
		Vec3f V1 = Vertices[faces[i].VertexIndices[1]].GetTransformed(parentTransform);
		Vec3f V2 = Vertices[faces[i].VertexIndices[2]].GetTransformed(parentTransform);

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

		if (dist < TOLERANCE || dist >= intersection.distance) // Behind
			continue;

		if (dist < intersection.distance)
		{
			intersection.distance = dist;
			intersection.faceIndex = i;
			intersection.Intersected = true;
			intersection.IntersectionPoint = ray.Origin + ray.Direction * dist;


			Vec3f N0 = Normals[faces[i].NormalIndices[0]];
			Vec3f N1 = Normals[faces[i].NormalIndices[1]];
			Vec3f N2 = Normals[faces[i].NormalIndices[2]];

			float w = 1.f - u - v;

			intersection.Normal = (N0 * w + N1 * u + N2 * v).Normalize();
		}
	}

	return intersection.Intersected;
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
				std::array<int, 3>{idx1, idx2, idx4},
				std::array<int, 3>{0, 0, 0},
				std::array<int, 3>{idx1, idx2, idx4},
				MaterialName
			);

			mesh.faces.emplace_back(
				std::array<int, 3>{idx1, idx4, idx3},
				std::array<int, 3>{0, 0, 0},
				std::array<int, 3>{idx1, idx4, idx3},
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

		Vec3f V0 = Vertices[faces[i].VertexIndices[0]].GetTransformed(parentTransform);
		Vec3f V1 = Vertices[faces[i].VertexIndices[1]].GetTransformed(parentTransform);
		Vec3f V2 = Vertices[faces[i].VertexIndices[2]].GetTransformed(parentTransform);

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

			Vec3f N0 = Normals[faces[i].NormalIndices[0]];
			Vec3f N1 = Normals[faces[i].NormalIndices[1]];
			Vec3f N2 = Normals[faces[i].NormalIndices[2]];

			float w = 1.f - u - v;

			record.Normal = (N0 * w + N1 * u + N2 * v).Normalize();

			maxDistance = dist;
			closest = record;
		}
	}

	return closest;
}
