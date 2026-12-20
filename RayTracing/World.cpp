#include "World.h"
//#include <thread>
#include <algorithm>
#include <omp.h>
#include <chrono>
#include <iostream>

bool World::Render(int depth)
{
	const int w = window.GetDimensions().x;
	const int h = window.GetDimensions().y;
	std::vector<std::vector<Color>> buffer(w, std::vector<Color>(h, Color()));

	//int TargetThreadNum = std::max(std::thread::hardware_concurrency(), 4U);
	//std::vector<std::thread> pool;

	auto before = std::chrono::high_resolution_clock::now();

#pragma omp parallel for schedule(dynamic)
	for (int i = 0; i < window.GetDimensions().x; i++)
	{
		for (int j = 0; j < window.GetDimensions().y; j++)
		{
			Ray ray = rayTracer.GetRayForPixel(i, j, window, camera);

			Color color = rayTracer.TraceRay(ray, scene, assets, depth);
			color.Clamp();
			buffer[i][j] = color;
		}
	}

	auto after = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(after - before);

	std::cout << "Tracing took: " << duration.count() << " ms\n";

	for (const auto& x : buffer)
	{
		for (const auto& y : x)
			window.OutputColor(y);
		window.NewLine();
	}

	after = std::chrono::high_resolution_clock::now();
	duration = std::chrono::duration_cast<std::chrono::milliseconds>(after - before);

	std::cout << "Tracing and Drawing took: " << duration.count() << " ms\n";
	

	return true;
}
