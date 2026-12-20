#pragma once
#include "Scene.h"
#include "Camera.h"
#include "Window.h"
#include "RayTracer.h"
#include "AssetManager.h"

class World
{
public:
	Scene scene;
	Camera camera;
	Window window;
	RayTracer rayTracer;
	AssetManager assets;

	bool Render(int depth = 1);
};