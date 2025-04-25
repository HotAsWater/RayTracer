#include "Scene.hpp"

#define WIDTH 1920.0
#define HEIGHT 1080.0

namespace RayTracer
{
	Scene::Scene()
	{
		// temporary hard coded scene
		_primitives.push_back(std::make_shared<RayTracer::Sphere> (Math::Point3D(40, 40, 60), RayTracer::Material(RayTracer::Color::Red), 25.0));
		_primitives.push_back(std::make_shared<RayTracer::Sphere> (Math::Point3D(-40, 40, 60), RayTracer::Material(RayTracer::Color::Green), 25.0));
		_primitives.push_back(std::make_shared<RayTracer::Plane> (Math::Point3D(0, 0, 0), RayTracer::Material(RayTracer::Color::Blue), Math::Vec3(0, 1, 0)));
		_primitives.push_back(std::make_shared<RayTracer::Plane> (Math::Point3D(100, 0, 0), RayTracer::Material((RayTracer::Color) {1,0,1,1}), Math::Vec3(-1, 0, 0)));
		_primitives.push_back(std::make_shared<RayTracer::Plane> (Math::Point3D(0, 80, 0), RayTracer::Material(RayTracer::Color::Blue), Math::Vec3(0, -1, 0)));
		_primitives.push_back(std::make_shared<RayTracer::Plane> (Math::Point3D(-100, 0, 0), RayTracer::Material((RayTracer::Color) {1,0,1,1}), Math::Vec3(1, 0, 0)));
		_primitives.push_back(std::make_shared<RayTracer::Plane> (Math::Point3D(0, 0, 100), RayTracer::Material((RayTracer::Color) {0,1,1,1}), Math::Vec3(0, 0, -1)));

		_lights.push_back(std::make_shared<RayTracer::Ambiant> (Math::Vec3(1, 0.95, 0.9), 0.4));
		_lights.push_back(std::make_shared<RayTracer::Directional> (Math::Vec3(1, 0.95, 0.9), Math::Vec3(1,1,0)));
		_lights.push_back(std::make_shared<RayTracer::Point> (Math::Vec3(1, 0.95, 0.9), Math::Point3D(0, 40, 60), 1, 0, 0));
		
		Math::Point3D camera_origin(0, 20, -100);
		double aspect_ratio = WIDTH / HEIGHT;
	    double fov = 90.0;

		_camera = RayTracer::Camera (camera_origin, fov, aspect_ratio);

		// end of temp scene
	}

	void createSceneFromFile(const std::string &scene_file)
	{
		printf("%s\n", scene_file.c_str());
	}

	std::vector<std::shared_ptr<RayTracer::IPrimitives>> Scene::getPrimitives(void)
	{
		return _primitives;
	}

	std::vector<std::shared_ptr<RayTracer::ILights>> Scene::getLights(void)
	{
		return _lights;
	}

	RayTracer::Camera Scene::getCamera(void)
	{
		return _camera;
	}
}