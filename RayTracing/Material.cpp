#include "Material.h"
#include "AssetManager.h"
#include <cmath>
#include <algorithm>

float Material::SetRoughness(float Ns)
{
    Ns = std::max(0.f, Ns);
    roughness = std::clamp(std::sqrt(2.f / (Ns + 2.f)), 0.f, 1.f);
    return roughness;
}

float Material::SetTransmission(float d)
{
    transmission = std::clamp(1.f - d, 0.f, 1.f);
    return transmission;
}
