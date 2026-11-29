#include <iostream>
#include <numbers>
#include "Classes.h"


/*
TODO
Recursive TraceRay method
switch CastRay to return std::optional instead of passing intersection reference
*/


int main()
{
	World world;
	world.camera.Position = { 0, 0, 0 };
	world.camera.Direction = { 0, 0, -1.f };
	world.camera.FOV = std::numbers::pi / 2;
	
	world.window.OpenFile("test.ppm");
	world.window.Height = 256;
	world.window.Width = 256;
	world.window.InitPPM();
	world.window.AmbientColor = { .1f, .1f, .1f };

	{
		Object object(Mesh::SphereMesh(), Vec3f{ 0.f, 0.f, -5.f });
		Object object2(Mesh::SphereMesh(), Vec3f{ 2.f, -2.f, -7.5f });

		object.AddCollider(std::make_unique<CollisionSphere>(CollisionSphere(1.f, Vec3f{ 0.f, 0.f, 0.f })));
		object2.AddCollider(std::make_unique<CollisionSphere>(CollisionSphere(1.f, Vec3f{ 0.f, 0.f, 0.f })));

		world.scene.Objects.push_back(std::move(object));
		world.scene.Objects.push_back(std::move(object2));
	}

	world.scene.LightSources.push_back(LightSource{ Vec3f{-2.f, 2.0f, -2.5f}, Color{1.f, 1.f, 1.f} });
	


	for (int i = 0; i < world.window.Height; i++)
	{
		for (int j = 0; j < world.window.Width; j++)
		{
			Ray ray = world.rayTracer.GetRayForPixel(i, j, world.window, world.camera);

			//auto color = world.rayTracer.TraceRay(ray, world.scene, world.window.AmbientColor, 16);
			//world.window.OutputColor(color);
			
						
			IntersectionRecord intersection;
			if (world.rayTracer.CastRay(ray, world.scene, intersection))
			{
				

				Color ObjectColor{ 1.f, 0, 0 }; // To be changed to material

				Vec3f LightDir = world.scene.LightSources[0].Position - intersection.IntersectionPoint;
				LightDir.Normalise();

				float diffuse = std::max(LightDir.DotProduct(intersection.Normal), 0.f);
								
				Color FinalColor = world.window.AmbientColor + world.scene.LightSources[0].color * ObjectColor * diffuse;

				world.window.OutputColor(FinalColor);
			}
			else
			{
				world.window.OutputColor(Color{ 0.1f, 0.1f, 0.1f });
			}
		}
		world.window.NewLine();
	}
}
