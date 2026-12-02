#pragma once

struct IntersectionRecord;
class Scene;
class AssetManager;

class Color
{
public:
	float r = 0.f, g = 0.f, b = 0.f;

	constexpr Color() = default;
	constexpr Color(float r,float g,float b) : r(r), g(g), b(b) {};
	constexpr Color operator*(const Color &other) const;
	constexpr Color operator+(const Color &other) const;
	constexpr Color operator+=(const Color& other);

	constexpr Color operator*(const float scalar) const;


	//static Color computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene);//depricated
	static Color computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene, const AssetManager& assets);
};

inline constexpr Color Color::operator*(const Color& other) const
{
	return Color(r * other.r, g * other.g, b * other.b);
}
inline constexpr Color Color::operator+(const Color& other) const
{
	return Color(r + other.r, g + other.g, b + other.b);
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

