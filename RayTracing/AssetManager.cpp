#include "AssetManager.h"
#include "Material.h"
#include <fstream>
#include <limits>
#include <charconv>
#include <iostream>
#include <sstream>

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

std::optional<float> ParseString(std::string_view s)
{
    float value;
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (!(ec == std::errc{} && ptr == s.data() + s.size()))
        return std::nullopt;
    return value;
}


void AssetManager::LoadMaterial(std::string filename)
{
    Material material;
    StringId name;

    std::ifstream file(filename);

    std::string line;
    std::string data;
    int lineNum = 0;
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        std::istringstream iss(line);
        lineNum++;

        std::string op;
        iss >> op;
        if (op == "#")
            continue;
        else if (op == "newmtl")
        {
            if (!name.empty())
                materials[name] = material;

            iss >> data;
            name = StringId(data);
            material = Material();
        }
        else if (op == "Ka")
            continue;
        else if (op == "Kd")
        {
            bool failed = false;

            iss >> data;
            if (auto x = ParseString(data))
                material.albedo.r = x.value();
            else
                failed = true;
            iss >> data;
            if (auto x = ParseString(data))
                material.albedo.g = x.value();
            else
                failed = true;
            iss >> data;
            if (auto x = ParseString(data))
                material.albedo.b = x.value();
            else
                failed = true;

            if (failed)
            {
                std::cout << "Failed to parse 'Kd' at .mtl file: " << filename 
                    << " at line: " << lineNum << '\n';
            }
        }
        else if (op == "Ks")
        {
            bool failed = false;
            
            iss >> data;
            if (auto x = ParseString(data))
                material.specular.r = x.value();
            else
                failed = true;
            iss >> data;
            if (auto x = ParseString(data))
                material.specular.g = x.value();
            else
                failed = true;
            iss >> data;
            if (auto x = ParseString(data))
                material.specular.b = x.value();
            else
                failed = true;

            if (failed)
            {
                std::cout << "Failed to parse 'Ks' at .mtl file: " << filename
                    << " at line: " << lineNum << '\n';
            }
        }
        else if (op == "Ns")
        {
            bool failed = false;

            iss >> data;
            if (auto x = ParseString(data))
                material.SetNs(x.value());
            else
                failed = true;

            if (failed)
            {
                std::cout << "Failed to parse 'Ns' at .mtl file: " << filename
                    << " at line: " << lineNum << '\n';
            }
        }
        else if (op == "d")
        {
            bool failed = false;

            iss >> data;
            if (auto x = ParseString(data))
                material.SetTransmission(x.value());
            else
                failed = true;

            if (failed)
            {
                std::cout << "Failed to parse 'd' at .mtl file: " << filename
                    << " at line: " << lineNum << '\n';
            }
        }
        else if (op == "Tr")
        {
            bool failed = false;

            iss >> data;
            if (auto x = ParseString(data))
                material.transmission = x.value();
            else
                failed = true;

            if (failed)
            {
                std::cout << "Failed to parse 'Tr' at .mtl file: " << filename
                    << " at line: " << lineNum << '\n';
            }
        }
        else if (op == "Tf")
        {
            bool failed = false;

            iss >> data;
            if (auto x = ParseString(data))
                material.glassTint.r = x.value();
            else
                failed = true;
            iss >> data;
            if (auto x = ParseString(data))
                material.glassTint.g = x.value();
            else
                failed = true;
            iss >> data;
            if (auto x = ParseString(data))
                material.glassTint.b = x.value();
            else
                failed = true;

            if (failed)
            {
                std::cout << "Failed to parse 'Tf' at .mtl file: " << filename
                    << " at line: " << lineNum << '\n';
            }
        }
        else if (op == "Ni")
        {
            bool failed = false;

            iss >> data;
            if (auto x = ParseString(data))
                material.indexOfRefraction = x.value();
            else
                failed = true;

            if (failed)
            {
                std::cout << "Failed to parse 'Ni' at .mtl file: " << filename
                    << " at line: " << lineNum << '\n';
            }
        }
        else
        {
            std::cout << "Failed to parse: " << filename
                << " uknown keyword: " << op << " at line: " << lineNum << '\n';
        }
    }
    materials[name] = material;
}
