#include "Color.h"
#include "Vectors.h"
#include "IntersectionRecord.h"
#include "Scene.h"
#include <algorithm>

Color Color::operator*(const Color &other) const
{
	return Color(r * other.r, g * other.g, b * other.b);
}
Color Color::operator+(const Color &other) const
{
	return Color(r + other.r, g + other.g, b + other.b);
}
Color Color::operator+=(const Color& other)
{
	r += other.r;
	g += other.g;
	b += other.b;
	return Color(r, g, b);
}

Color Color::operator*(const float scalar) const
{
	return Color(r * scalar, g * scalar, b * scalar);
}

Color Color::computeLighting(const IntersectionRecord& intersection, const Scene& scene)
{
	Color FinalColor = scene.AmbientColor;

	for (const auto& light : scene.GetLightSources())
	{
		Vec3f LightDir = light.Position - intersection.IntersectionPoint;
		LightDir.Normalise();

		float diffuse = std::max(LightDir.DotProduct(intersection.Normal), 0.f);

		FinalColor = FinalColor + (light.color * intersection.object->color * diffuse);
	}

	return FinalColor;
}
