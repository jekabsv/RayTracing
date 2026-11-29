#include "Classes.h"
#include <cmath>
#include <numbers>
#include <climits>
#include <algorithm>

Vec3f Vec3f::operator+(const Vec3f other) const
{
	return Vec3f(x + other.x, y + other.y, z + other.z);
}
Vec3f Vec3f::operator-(const Vec3f other) const
{
	return Vec3f(x - other.x, y - other.y, z - other.z);
}

Vec3f Vec3f::operator+(const float scalar) const
{
	return Vec3f(x + scalar, y + scalar, z + scalar);
}
Vec3f Vec3f::operator-(const float scalar) const
{
	return Vec3f(x - scalar, y - scalar, z - scalar);
}
Vec3f Vec3f::operator*(const float scalar) const
{
	return Vec3f(scalar * x, scalar * y, scalar * z);
}
Vec3f Vec3f::operator/(const float scalar) const
{
	return Vec3f(x / scalar, y / scalar, z / scalar);
}

float Vec3f::GetMagnitudeSquare()
{
	return (x * x + y * y + z * z);
}
float Vec3f::GetMagnitude()
{
	return std::sqrt(GetMagnitudeSquare());
}

Vec3f Vec3f::GetNormalised()
{
	float len = GetMagnitude();
	if (len == 0)
		return Vec3f(0, 0, 0);
	return Vec3f(x / len, y / len, z / len);
}
Vec3f Vec3f::Normalise()
{
	float len = GetMagnitude();
	if (len == 0)
		return Vec3f(0, 0, 0);
	x = x / len;
	y = y / len;
	z = z / len;
	return Vec3f(x, y, z);
}

float Vec3f::DotProduct(Vec3f other)
{
	return x * other.x + y * other.y + z * other.z;
}
Vec3f Vec3f::CrossProduct(Vec3f other)
{
	return Vec3f(y * other.z - z * other.y,
		z * other.x - x * other.z,
		x * other.y - y * other.x);
}


bool CollisionBox::IsPointInside(Vec3f point)
{
	Vec3f dif = point - CenterPos;
	return (std::abs(dif.x) < HalfWidth && 
		std::abs(dif.y) < HalfHeight && 
		std::abs(dif.z) < HalfDepth);
}

bool CollisionSphere::IsPointInside(Vec3f point)
{
	Vec3f dif = point - CenterPos;
	return dif.GetMagnitudeSquare() < Radius * Radius;
}
bool CollisionSphere::DoesRayIntersect(Ray ray)
{
	Vec3f dif = CenterPos - ray.Origin;
	float dot = dif.DotProduct(ray.Direction);
	if (dot < 0)
		return false; // ray is directional so what is behind is not taken into account
	float DistSq = dif.GetMagnitudeSquare() - dot * dot;
	if (DistSq > Radius * Radius)
		return false;
	return true;
}


const Mesh& Object::GetMesh() const
{
	return mesh;
}


Mesh Mesh::SphereMesh(float radius, int latitudeSegments, int longitudeSegments)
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
				std::array<int, 3>{idx1, idx2, idx4}
			);

			mesh.faces.emplace_back(
				std::array<int, 3>{idx1, idx4, idx3},
				std::array<int, 3>{0, 0, 0},
				std::array<int, 3>{idx1, idx4, idx3}
			);
		}
	}

	return mesh;
}

bool Mesh::GetRayIntersection(Ray ray, IntersectionRecord& intersection) const
{
	const Vec3f position = intersection.object->position;
	for(int i = 0;i < faces.size();i++)
	{
		Vec3f V0 = Vertices[faces[i].VertexIndices[0]] + position;
		Vec3f V1 = Vertices[faces[i].VertexIndices[1]] + position;
		Vec3f V2 = Vertices[faces[i].VertexIndices[2]] + position;

		//Moller–Trumbore or smth

		Vec3f E1 = V1 - V0;
		Vec3f E2 = V2 - V0;

		Vec3f P = ray.Direction.CrossProduct(E2);
		float dot = E1.DotProduct(P);

		if (std::abs(dot) < Tolerance) // Parallel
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

		if (dist < Tolerance || dist >= intersection.distance) // Behind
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

			intersection.Normal = (N0 * w + N1 * u + N2 * v).Normalise();
		}
	}

	return intersection.Intersected;
}


void Object::AddCollider(std::unique_ptr<Collider> collider)
{
	colliders.push_back(std::move(collider));
}

bool Object::DoesPointIntersectCrude(Vec3f point)
{
	Vec3f localPoint = point - position;
	for (const auto& x : colliders)
		if (x->IsPointInside(localPoint))
			return true;
	return false;
}
bool Object::DoesRayIntersectCrude(Ray ray)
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


bool RayTracer::CastRay(Ray ray, const Scene& scene, IntersectionRecord& intersection)
{
	IntersectionRecord A;
	for (const auto& x : scene.Objects)
	{
		IntersectionRecord B;
		x.GetRayIntersection(ray, B);
		if (B.distance < A.distance)
			A = B;
	}
	intersection = A;
	return A.Intersected;
}

bool RayTracer::CastRay(Vec3f Origin, Vec3f Direction, const Scene& scene, IntersectionRecord& intersection)
{
	return CastRay(Ray(Direction, Origin), scene, intersection);
}

Color RayTracer::TraceRay(const Ray& ray, const Scene& scene, const Color& ambientColor, int depth)
{
	return Color();
}


Vec3f RayTracer::GetRayDirectionForPixel(int x, int y, Window& window, Camera &camera)
{
	float aspect = (float)window.Width / (float)window.Height;
	float scale = std::tan(camera.FOV * 0.5f);

	float _x = (2.0f * (y + 0.5f) / window.Width - 1.0f) * aspect * scale;
	float _y = (1.0f - 2.0f * (x + 0.5f) / window.Height) * scale;

	Vec3f direction(_x, _y, -1.0f);
	direction.Normalise();
	return direction;
}

Ray RayTracer::GetRayForPixel(int x, int y, Window& window, Camera& camera)
{
	return Ray(GetRayDirectionForPixel(x,y,window,camera), camera.Position);
}

void Window::OpenFile(std::string FileName)
{
	if (out.is_open()) {
		out.close();
	}
	out.open(FileName);
}
void Window::SetFormat(std::string Format)
{
	this->Format = Format;
}
void Window::SetMaxRGB(int MaxRGB)
{
	this->MaxRGB = MaxRGB;
}
void Window::InitPPM()
{
	out << Format << '\n';
	out << Width << ' ' << Height << '\n';
	out << MaxRGB << '\n';
}
void Window::OutputColor(Color color)
{
	out << (int)(std::clamp(color.x, 0.f, 1.f) * 255) << ' '
		<< (int)(std::clamp(color.y, 0.f, 1.f) * 255) << ' '
		<< (int)(std::clamp(color.z, 0.f, 1.f) * 255) << "    ";
}

void Window::NewLine()
{
	out << '\n';
}
