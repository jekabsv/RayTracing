#pragma once
#include <unordered_map>
#include "StringId.h"
#include "Mesh.h"
#include <string>

class Material;

class AssetManager
{
	std::unordered_map<StringId, Mesh> meshes;
	std::unordered_map<StringId, Material> materials;
public:
	const Mesh* GetMesh(StringId name) const;
	const Material* GetMaterial(StringId name) const;

	void AddMesh(const Mesh& mesh, StringId name);
	
	void AddMaterial(const Material& material, StringId name);
	void LoadMaterial(std::string filename);
};