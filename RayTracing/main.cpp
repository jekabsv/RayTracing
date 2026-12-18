#include <iostream>
#include <numbers>
#include "World.h"
#include "Colliders.h"
#include "IntersectionRecord.h"
#include "Material.h"

int main()
{
	World world;

	world.assets.AddMaterial(Material(), "default");
	world.assets.LoadMaterial("materials.mtl");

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
		}
		world.window.NewLine();
	}
}
