#include <iostream>
#include <numbers>
#include "World.h"
#include "Colliders.h"
#include "IntersectionRecord.h"

/*
TODO
1. Recursive TraceRay method
2. switch CastRay to return std::optional instead of passing intersection reference
3. Improve includes, reduce chances for circular dependencies
*/


int main()
{
	World world;
	world.camera.SetPosition({ 0, 0, 0 });
	world.camera.SetDirection({ 0, 0, -1.f });
	if (!world.camera.SetFOV(std::numbers::pi / 2))
		std::cout << "Couldnt set FOV!!!!!\n";
	
	if (!world.window.SetDimensions({ 256 * 2, 256 * 2}))
		std::cout << "Couldnt set dimensions, File already open\n";
	world.window.OpenFile("test.ppm");
	world.window.InitPPM();
	world.scene.AmbientColor = { .1f, .1f, .1f };

	{
		Object object(Mesh::SphereMesh(), Transform({0.f, 0.f, -5.f}), Color{ 1.f, 0.f, 0.f });
		Object object2(Mesh::SphereMesh(2), Transform({ 1.f, -1.f, -6.5f }), Color{ 0.f, 1.f, 0.f });

		object.AddCollider(std::make_unique<CollisionSphere>(CollisionSphere(1.f, Vec3f{ 0.f, 0.f, 0.f })));
		object2.AddCollider(std::make_unique<CollisionSphere>(CollisionSphere(2.f, Vec3f{ 0.f, 0.f, 0.f })));

		world.scene.AddObject(object);
		world.scene.AddObject(object2);
	}

	world.scene.AddLightSource(LightSource{ Vec3f{-2.f, 2.0f, -2.5f}, Color{1.f, 1.f, 1.f} });
	


	for (int i = 0; i < world.window.GetDimensions().y; i++)
	{
		for (int j = 0; j < world.window.GetDimensions().x; j++)
		{
			Ray ray = world.rayTracer.GetRayForPixel(i, j, world.window, world.camera);

			//auto color = world.rayTracer.TraceRay(ray, world.scene, world.window.AmbientColor, 16);
			//world.window.OutputColor(color);
			
						
			IntersectionRecord intersection;
			if (world.rayTracer.CastRay(ray, world.scene, intersection))
			{
				Color FinalColor;
				FinalColor = Color::computeLighting(intersection, world.scene);

				Vec3f lightPos = world.scene.GetLightSources()[0].Position;
				Vec3f directionToLight = lightPos - intersection.IntersectionPoint;

				float bias = 0.005f;
				const float maxDistanceToLight = 10000;

				Vec3f shadowRayOrigin = intersection.IntersectionPoint + intersection.Normal * bias;

				
				Ray shadowRay(shadowRayOrigin, directionToLight);

				IntersectionRecord shadowIntersection;
				if (world.rayTracer.CastRay(shadowRay, world.scene, shadowIntersection))
				{
					if (shadowIntersection.distance > 0.001f && shadowIntersection.distance < maxDistanceToLight)
					{
						FinalColor = world.scene.AmbientColor;
					}
				}

				world.window.OutputColor(FinalColor);
			}
			else
			{
				world.window.OutputColor(world.scene.AmbientColor);
			}
		}
		world.window.NewLine();
	}
}
