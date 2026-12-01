#pragma once

struct IntersectionRecord;
class Scene;


class Color
{
public:
	float r = 0.f, g = 0.f, b = 0.f;

	Color() = default;
	Color(float r,float g,float b) : r(r), g(g), b(b) {};
	Color operator*(const Color &other) const;
	Color operator+(const Color &other) const;
	Color operator+=(const Color& other);

	Color operator*(const float scalar) const;


	static Color computeLighting(const IntersectionRecord& intersection, const Scene& scene);
};
