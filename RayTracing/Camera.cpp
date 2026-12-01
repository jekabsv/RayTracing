#include "Camera.h"
#include <numbers>

Vec3f Camera::GetPosition() const
{
    return Position;
}
Vec3f Camera::GetDirection() const
{
    return Direction;
}
float Camera::GetFOV() const
{
    return FOV;
}

bool Camera::SetPosition(const Vec3f& Position)
{
    this->Position = Position;
    return true;
}
bool Camera::SetDirection(const Vec3f& Direction)
{
    this->Direction = Direction;
    if (this->Direction.IsNormalised())
        this->Direction.Normalise();
    return true;
}
bool Camera::SetFOV(float FOV)
{
    if (FOV <= 0)
        return false;
    if (FOV >= std::numbers::pi)
        return false;
    this->FOV = FOV;
    return true;
}
