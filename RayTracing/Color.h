#pragma once
#include <vector>

struct IntersectionRecord;
class Scene;
class AssetManager;

template<typename T>
class Vec3;
using Vec3f = Vec3<float>;


class LightSource;
class Material;

class Color
{
public:
	float r = 0.f, g = 0.f, b = 0.f;

	constexpr Color() = default;
	constexpr Color(float r,float g,float b) : r(r), g(g), b(b) {};
	constexpr Color(float rgb) : r(rgb), g(rgb), b(rgb) {};
	constexpr Color operator*(const Color &other) const;
	constexpr Color operator+(const Color &other) const;
	constexpr Color operator-(const Color &other) const;

	constexpr Color operator+=(const Color& other);

	constexpr Color operator*(const float scalar) const;

	
	Color GetClamped();
	Color Clamp();

	//static Color computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene);//depricated
	static Color computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene, const AssetManager& assets, const Vec3f& viewDir);
	static Color computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene, const AssetManager& assets,
		const std::vector<const LightSource*>& visibleSources, const Vec3f& viewDir);
	static Color computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene, const Material* faceMaterial,
		const std::vector<const LightSource*>& visibleSources, const Vec3f& viewDir);


	static float GetSchlik(float f0, float cosAngle);
	static Color GetSchlik(const Color& f0, float cosAngle);
	static Color Highlight(const Color& lightColor, const Color& f0, float vDotH, float nDotH, float nDotL, float shininess);
	static Color Diffuse(const Color& lightColor, const Color& kd, float nDotL);

	float MaxComponent() const;

};

inline constexpr Color Color::operator*(const Color& other) const
{
	return Color(r * other.r, g * other.g, b * other.b);
}
inline constexpr Color Color::operator+(const Color& other) const
{
	return Color(r + other.r, g + other.g, b + other.b);
}
inline constexpr Color Color::operator-(const Color& other) const
{
	return Color(r - other.r, g - other.g, b - other.b);
}
inline constexpr Color Color::operator+=(const Color& other)
{
	*this = *this + other;
	return *this;
}

inline constexpr Color Color::operator*(const float scalar) const
{
	return Color(r * scalar, g * scalar, b * scalar);
}