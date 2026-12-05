#include <iostream>
#include <numbers>
#include "World.h"
#include "Colliders.h"
#include "IntersectionRecord.h"
#include "Material.h"


/*
TODO
1. Recursive TraceRay method
*/

int main()
{
	World world;
	world.assets.AddMaterial(Material(), "default");

	Material red;
	red.albedo = Color(1.f, 0.f, 0.f);
	red.specular = Color(0.0f);
	red.SetRoughness(0.1f);
	red.transmission = 0.99f;
	red.indexOfRefraction = 1.5f;
	red.glassTint = Color(0.75f, 0.55f, 0.2f);
	world.assets.AddMaterial(red, "RED");

	Material green;
	green.albedo = Color(0.f, 1.f, 0.f);
	green.specular = Color(0.04f);
	green.SetRoughness(0.9f);
	green.transmission = 0.0f;
	green.indexOfRefraction = 1.5f;
	world.assets.AddMaterial(green, "GREEN");


	world.camera.SetPosition({ 0, 0, 0 });
	world.camera.SetDirection({ 0, 0, -1.f });
	if (!world.camera.SetFOV(std::numbers::pi_v<float> / 2))
		std::cout << "Couldnt set FOV!!!!!\n";
	
	if (!world.window.SetDimensions({ 256 * 2, 256 * 2}))
		std::cout << "Couldnt set dimensions, File already open\n";
	world.window.OpenFile("test.ppm");
	world.window.InitPPM();
	world.scene.AmbientColor = { .1f, .1f, .1f };

	{
		Object object(Mesh::SphereMesh(1, "RED"), Transform({0.f, 0.f, -5.f}));
		Object object2(Mesh::SphereMesh(2, "GREEN"), Transform({ 1.5f, -1.f, -7.5f }));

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

			auto color = world.rayTracer.TraceRay(ray, world.scene, world.assets, 4);
			color.Clamp();
			world.window.OutputColor(color);


			//if (auto hit = world.rayTracer.CastRay(ray, world.scene))
			//{
			//	const Material* material = world.assets.GetMaterial(hit->material);
			//	Vec3f n = hit->Normal;
			//	/*const bool entering = hit->entering;
			//	if (!entering)
			//		n = -n;
			//	hit->Normal = n;*/


			//	std::vector<const LightSource*> visibleSources;
			//	for (const auto& x : world.scene.GetLightSources())
			//	{
			//		Vec3f directionToLight = x.Position - hit->IntersectionPoint;
			//		float distToLight = directionToLight.Magnitude();

			//		Vec3f shadowOrigin = hit->IntersectionPoint + n * RAY_ORIGIN_OFFSET_BIAS;
			//		if (world.rayTracer.IsLightSourceVisible(shadowOrigin, x, world.scene, distToLight))
			//			visibleSources.push_back(&x);
			//	}
			//	Color FinalColor = Color::computeLocalLighting(hit.value(), world.scene, material, visibleSources, -ray.Direction);
			//	world.window.OutputColor(FinalColor);
			//}
			//else
			//{
			//	world.window.OutputColor(world.scene.AmbientColor);
			//}
						
			/*if (auto hit = world.rayTracer.CastRay(ray, world.scene))
			{
				Color FinalColor;
				FinalColor = Color::computeLocalLighting(hit.value(), world.scene, world.assets, -ray.Direction);

				Vec3f lightPos = world.scene.GetLightSources()[0].Position;
				Vec3f directionToLight = lightPos - hit->IntersectionPoint;
				const float distToLight = directionToLight.Magnitude();

				Vec3f shadowRayOrigin = hit->IntersectionPoint + hit->Normal * RAY_ORIGIN_OFFSET_BIAS;
				
				Ray shadowRay(shadowRayOrigin, directionToLight);

				if(auto shadowHit = world.rayTracer.CastRay(shadowRay, world.scene, FLT_MAX))
					if (shadowHit->distance > 0.001f)
						FinalColor = world.scene.AmbientColor;

				world.window.OutputColor(FinalColor);
			}
			else
			{
				world.window.OutputColor(world.scene.AmbientColor);
			}*/


		}
		world.window.NewLine();
	}
}
