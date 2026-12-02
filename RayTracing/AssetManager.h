#pragma once
#include <unordered_map>
#include "StringId.h"
#include "Mesh.h"

class AssetManager
{
	std::unordered_map<StringId, Mesh> meshes;
	//std::unordered_map<StringId, 
};