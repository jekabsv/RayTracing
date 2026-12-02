#include "AssetManager.h"
#include "Material.h"

const Mesh* AssetManager::GetMesh(StringId name) const
{
    auto it = meshes.find(name);
    if (it == meshes.end())
        return nullptr;
    return &it->second;
}

const Material* AssetManager::GetMaterial(StringId name) const
{
    auto it = materials.find(name);
    if (it == materials.end())
        return nullptr;
    return &it->second;
}

void AssetManager::AddMesh(const Mesh& mesh, StringId name)
{
    meshes[name] = mesh;
}

void AssetManager::AddMaterial(const Material& material, StringId name)
{
    materials[name] = material;
}
