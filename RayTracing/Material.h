#pragma once
#include "Color.h"
#include "StringId.h"

class AssetManager;

class Material
{
public:
	// Color ambient; //Ka ignored
	Color albedo = { 0.8f, 0.8f, 0.8f }; //Kd Albedo, standart base color
	Color specular = { 0.f, 0.f, 0.f }; //Ks 0,0,0 - matte 1,1,1 - mirror

	float roughness = 0.f; // sqrt(2 / (Ns + 2))
	float shininess = 1.f; //Ns
	float transmission = 0.f; //Tr = (1 - d) 0.0 - opaque, 1.f - fully transmissive
	float indexOfRefraction = 1.5f; //Ni 
	Color glassTint = { 1.f, 1.f, 1.f }; //Tf
	
	Color emission = { 0.f, 0.f, 0.f }; //Ke

	constexpr Material(Color albedo, Color specular, float roughness, float transmission, float indexOfRefraction, Color glassTint, Color emission = { 0.f, 0.f, 0.f }) :
		albedo(albedo), specular(specular), roughness(roughness), transmission(transmission), indexOfRefraction(indexOfRefraction), glassTint(glassTint), emission(emission) {};
	constexpr Material(Color albedo) : albedo(albedo) {};
	
	constexpr Material() = default;

	float SetRoughness(float Roughness);
	float SetNs(float Ns);
	float SetTransmission(float d);


	//All this is ignored and not used when parsing .mtl
	/*
	int illum; //0-10
	// 0 - Constant color (Kd only) lighting ignored
	// 1 - Diffuse (Kd) and ambient (Ka) shading no specular highlights
	// 2 - Diffuse + ambient + specular highlights (Ks and Ns).
	// 3 - Model 2 + ray-traced reflection
	// 4 - Transparency (d or Tr) + glass-like ray-traced reflection
	// 5 - Model 3 + Fresnel reflection (reflectivity increases at grazing angles)
	// 6 - Transparency + refraction (Ni), without Fresnel reflection
	// 7 - Transparency + refraction (Ni) + Fresnel reflection
	// 8 - Reflection on, ray trace off (uses environment/reflection maps)
	// 9 - Transparency + glass on, ray trace off
	//10 - Casts shadows onto invisible surfaces.*/
};
