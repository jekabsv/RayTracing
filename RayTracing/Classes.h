#pragma once
#include <array>
#include <vector>
#include <memory>
#include <cfloat>
#include <string>
#include <fstream>

const float Tolerance = 0.00001f;


class Vec3f
{
public:
	float x, y, z;
	Vec3f(float x, float y, float z) : x(x), y(y), z(z) {};
	Vec3f() = default;
	Vec3f operator+(const Vec3f other) const;
	Vec3f operator-(const Vec3f other) const;

	Vec3f operator+(const float scalar) const;
	Vec3f operator-(const float scalar) const;
	Vec3f operator*(const float scalar) const;
	Vec3f operator/(const float scalar) const;

	float GetMagnitudeSquare();
	float GetMagnitude();

	Vec3f GetNormalised();
	Vec3f Normalise();

	float DotProduct(Vec3f other);
	Vec3f CrossProduct(Vec3f other);
};

struct Color
{
	float x, y, z;

	Color operator*(const Color other) const
	{
		return Color(x * other.x, y * other.y, z * other.z);
	}
	Color operator+(const Color other) const
	{
		return Color(x + other.x, y + other.y, z * other.z);
	}
	Color operator*(const float scalar) const
	{
		return Color(x * scalar, y * scalar, z * scalar);
	}
	
};
class Ray
{
public:
	Vec3f Origin;
	Vec3f Direction;
	
	Ray(Vec3f Direction, Vec3f Origin) : Direction(Direction), Origin(Origin) {
		if (std::abs(this->Direction.GetMagnitudeSquare() - 1) >= Tolerance)
			this->Direction.Normalise();
	}
	Ray() = default; // probably not safe as i can do not normalised, but oh well


};

struct Face
{
public:
	Face(std::array<int, 3> VertexIndices,
		std::array<int, 3> UVIndices,
		std::array<int, 3> NormalIndices) :
		VertexIndices(VertexIndices), UVIndices(UVIndices), NormalIndices(NormalIndices) {};
	Face() = default;
	std::array<int, 3> VertexIndices;
	std::array<int, 3> UVIndices;
	std::array<int, 3> NormalIndices;
	// Material
};

struct IntersectionRecord;

class Mesh
{
public:
	Mesh() = default;
	std::vector<Vec3f> Vertices;
	std::vector<Vec3f> UVs;
	std::vector<Vec3f> Normals;
	std::vector<Face> faces;

	static Mesh CubeMesh() {};
	static Mesh SphereMesh(float radius = 1.0f, int latitudeSegments = 16, int longitudeSegments = 32);

	// Returns CLOSEST intersection in direciton of the ray
	bool GetRayIntersection(Ray ray, IntersectionRecord& intersection) const;
};

class Collider
{
public:
	Vec3f CenterPos;
	
	Collider(Vec3f CenterPos) : CenterPos(CenterPos) {};
	Collider() = default;
	
	virtual bool IsPointInside(Vec3f point) { return false; };
	virtual bool DoesRayIntersect(Ray ray) { return false; };
};
class CollisionBox : public Collider
{
public:
	float HalfWidth, HalfHeight, HalfDepth;

	CollisionBox(float HalfWidth, float HalfHeight, float HalfDepth, Vec3f CenterPos) : 
		HalfWidth(HalfWidth), HalfHeight(HalfHeight), HalfDepth(HalfDepth), Collider(CenterPos) {};
	CollisionBox() = default;

	bool IsPointInside(Vec3f point) override;
};
class CollisionSphere : public Collider
{
public:
	float Radius;

	CollisionSphere(float Radius, Vec3f CenterPos) : Radius(Radius), Collider(CenterPos) {};
	CollisionSphere() = default;

	bool IsPointInside(Vec3f point) override;
	bool DoesRayIntersect(Ray ray) override;
};

class Object;

struct IntersectionRecord
{
	bool Intersected = false;
	float distance = FLT_MAX;
	Vec3f Normal;
	Vec3f IntersectionPoint = { 0, 0, 0 };
	const Object* object = nullptr;
	int faceIndex = 0;
};

class Object
{
	Mesh mesh;
	std::vector<std::unique_ptr<Collider>> colliders;
public:
	Vec3f position = { 0, 0, 0 };
	Object(Mesh mesh, Vec3f position) : mesh(mesh), position(position) {};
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

class LightSource
{
public:
	Vec3f Position;
	Color color;
};

class Scene
{
public:
	std::vector<Object> Objects;
	std::vector<LightSource> LightSources;
};

class Camera
{
public:
	Vec3f Position;
	Vec3f Direction;
	int FOV;
};

class Window
{
	std::ofstream out;
	std::string Format = "P3";
	int MaxRGB = 255;
public:
	Color AmbientColor = { 0, 0, 0 };
	int Width = 0, Height = 0;
	Window(std::string FileName) : out(FileName), Width(0), Height(0), AmbientColor({ 0,0,0 }), Format("P3"), MaxRGB(255) {};
	Window() = default;
	void OpenFile(std::string FileName);
	void SetFormat(std::string Format);
	void SetMaxRGB(int MaxRGB);
	void InitPPM();
	void OutputColor(Color color);
	void NewLine();
};

class RayTracer
{
public:
	bool CastRay(Ray ray, const Scene &scene, IntersectionRecord& intersection);
	bool CastRay(Vec3f Origin, Vec3f Direction, const Scene& scene, IntersectionRecord& intersection);

	Color TraceRay(const Ray& ray, const Scene& scene, const Color& ambientColor, int depth);

	Vec3f GetRayDirectionForPixel(int x, int y, Window& window, Camera &camera);
	Ray GetRayForPixel(int x, int y, Window& window, Camera& camera);

};

class World
{
public:
	Scene scene;
	Camera camera;
	Window window;
	RayTracer rayTracer;
};