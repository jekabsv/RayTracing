#pragma once
#include "Scene.h"
#include "Camera.h"
#include "Window.h"
#include "RayTracer.h"

class World
{
public:
	Scene scene;
	Camera camera;
	Window window;
	RayTracer rayTracer;
};