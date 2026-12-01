#pragma once
#include "Vectors.h"

class Camera
{
	Vec3f Position;
	Vec3f Direction;
	float FOV; //radians
public:
	Vec3f GetPosition() const;
	Vec3f GetDirection() const;
	float GetFOV() const;
	
	bool SetPosition(const Vec3f& Position);
	bool SetDirection(const Vec3f& Direction);
	bool SetFOV(float FOV);
};