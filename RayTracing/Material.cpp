#include "Material.h"
#include "AssetManager.h"
#include <cmath>
#include <algorithm>

float Material::SetRoughness(float Roughness)
{
    roughness = std::clamp(Roughness, 0.f, 1.f);
    shininess = (roughness > 0.001f) ? (2.0f / (roughness * roughness)) - 2.0f : 1e6f;
    return roughness;
}

float Material::SetNs(float Ns)
{
    Ns = std::max(0.f, Ns);
    roughness = std::clamp(std::sqrt(2.f / (Ns + 2.f)), 0.f, 1.f);
    shininess = Ns;
    return shininess;
}

float Material::SetTransmission(float d)
{
    transmission = std::clamp(1.f - d, 0.f, 1.f);
    return transmission;
}
