#include <algorithm>
#include "Color.h"
#include "Vectors.h"
#include "IntersectionRecord.h"
#include "Scene.h"
#include "Material.h"
#include "AssetManager.h"
#include "Vectors.h"
#include "LightSource.h"

/*Color Color::computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene)
{
	Color FinalColor = scene.AmbientColor;

	for (const auto& light : scene.GetLightSources())
	{
		Vec3f LightDir = light.Position - intersection.IntersectionPoint;
		LightDir.Normalize();

		float diffuse = std::max(LightDir.DotProduct(intersection.Normal), 0.f);

		FinalColor += (light.color * intersection.object->color * diffuse);
	}

	return FinalColor;
}*/


Color Color::computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene, const AssetManager& assets, const Vec3f& viewDir)
{
	const Material* material = assets.GetMaterial(intersection.material);
	if (!material)
		return scene.AmbientColor;

	const float opaque = 1.0f - material->transmission;

	Color FinalColor = scene.AmbientColor * material->albedo * opaque;

	 FinalColor += material->emission;

	const float roughness = std::max(material->roughness, 0.001f);
	const float shininess = 2.0f / (roughness * roughness) - 2.0f;

	for (const auto& light : scene.GetLightSources())
	{
		Vec3f lightDir = light.Position - intersection.IntersectionPoint;
		lightDir.Normalize();

		const float NdotL = intersection.smoothNormal.DotProduct(lightDir);
		if (NdotL <= 0.f)
			continue;

		Color diffuse = light.color * material->albedo * (NdotL * opaque);

		Vec3f halfDir = lightDir + viewDir;
		halfDir.Normalize();

		const float NdotH = std::max(intersection.smoothNormal.DotProduct(halfDir), 0.f);
		const float VdotH = std::max(viewDir.DotProduct(halfDir), 0.f);

		Color fresnel = material->specular +
			(Color({ 1.f, 1.f, 1.f }) - material->specular) * std::pow(1.0f - VdotH, 5.0f);

		Color specular = light.color * fresnel * (std::pow(NdotH, shininess) * NdotL * opaque);

		FinalColor += diffuse + specular;
	}

	return FinalColor;
}
Color Color::computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene, const AssetManager& assets,
	const std::vector<const LightSource*>& visibleSources, const Vec3f& viewDir)
{
	const Material* material = assets.GetMaterial(intersection.material);
	if (!material)
		return scene.AmbientColor;

	const float opaque = 1.0f - material->transmission;

	Color FinalColor = scene.AmbientColor * material->albedo * opaque;

	FinalColor += material->emission;

	const float roughness = std::max(material->roughness, 0.001f);
	const float shininess = 2.0f / (roughness * roughness) - 2.0f;

	for (const auto* light : visibleSources)
	{
		Vec3f lightDir = light->Position - intersection.IntersectionPoint;
		lightDir.Normalize();

		const float NdotL = intersection.smoothNormal.DotProduct(lightDir);
		if (NdotL <= 0.f)
			continue;

		Color diffuse = light->color * material->albedo * (NdotL * opaque);

		Vec3f halfDir = lightDir + viewDir;
		halfDir.Normalize();

		const float NdotH = std::max(intersection.smoothNormal.DotProduct(halfDir), 0.f);
		const float VdotH = std::max(viewDir.DotProduct(halfDir), 0.f);

		Color fresnel = material->specular +
			(Color({ 1.f, 1.f, 1.f }) - material->specular) * std::pow(1.0f - VdotH, 5.0f);

		Color specular = light->color * fresnel * (std::pow(NdotH, shininess) * NdotL * opaque);

		FinalColor += diffuse + specular;
	}

	return FinalColor;
}
Color Color::computeLocalLighting(const IntersectionRecord& intersection, const Scene& scene, const Material* faceMaterial,
	const std::vector<const LightSource*>& visibleSources, const Vec3f& viewDir)
{
	const Material* material = faceMaterial;
	if (!material)
		return scene.AmbientColor;

	const float opaque = 1.0f - material->transmission;

	Color FinalColor = scene.AmbientColor * material->albedo * opaque;

	FinalColor += material->emission;

	const float roughness = std::max(material->roughness, 0.001f);
	const float shininess = 2.0f / (roughness * roughness) - 2.0f;

	for (const auto* light : visibleSources)
	{
		Vec3f lightDir = light->Position - intersection.IntersectionPoint;
		lightDir.Normalize();

		const float NdotL = intersection.smoothNormal.DotProduct(lightDir);
		if (NdotL <= 0.f)
			continue;

		Color diffuse = light->color * material->albedo * (NdotL * opaque);

		Vec3f halfDir = lightDir + viewDir;
		halfDir.Normalize();

		const float NdotH = std::max(intersection.smoothNormal.DotProduct(halfDir), 0.f);
		const float VdotH = std::max(viewDir.DotProduct(halfDir), 0.f);

		Color fresnel = material->specular +
			(Color({ 1.f, 1.f, 1.f }) - material->specular) * std::pow(1.0f - VdotH, 5.0f);

		Color specular = light->color * fresnel * (std::pow(NdotH, shininess) * NdotL * opaque);

		FinalColor += diffuse + specular;
	}

	return FinalColor;
}

float Color::GetSchlik(float f0, float cosAngle)
{
	return f0 + (1.0f - f0) * std::pow(1.0f - cosAngle, 5.0f);
}
Color Color::GetSchlik(const Color& f0, float cosAngle)
{
	return f0 + (Color(1.0f) - f0) * std::pow(1.0f - cosAngle, 5.0f);
}

Color Color::Highlight(const Color& lightColor, const Color& f0, float vDotH, float nDotH, float nDotL, float shininess)
{
	Color f = GetSchlik(f0, vDotH);
	return lightColor * f * std::pow(std::max(0.0f, nDotH), shininess) * std::max(0.0f, nDotL);
}
Color Color::Diffuse(const Color& lightColor, const Color& kd, float nDotL)
{
	return lightColor * kd * std::max(0.0f, nDotL);
}

float Color::MaxComponent() const
{
	return std::max(r, std::max(g, b));
}

Color Color::GetClamped()
{
	return Color(std::clamp(r, 0.f, 1.f), std::clamp(g, 0.f, 1.f), std::clamp(b, 0.f, 1.f));
}

Color Color::Clamp()
{
	r = std::clamp(r, 0.f, 1.f);
	g = std::clamp(g, 0.f, 1.f);
	b = std::clamp(b, 0.f, 1.f);
	return *this;
}
