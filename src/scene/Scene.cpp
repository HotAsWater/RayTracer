#include "Scene.hpp"

namespace RayTracer
{
	void Scene::createSceneFromFile(const std::string &scene_file)
	{
		loadPrimitivesPlugins();
		loadLightsPlugins();

		libconfig::Config cfg;

		try {
			printf("Opening scene file: %s\n", scene_file.c_str());
	        cfg.readFile(scene_file.c_str());
	    } catch(const libconfig::FileIOException &fioex) {
	        throw SceneError("I/O error while reading file.\n");
	    } catch(const libconfig::ParseException &pex) {
	        throw SceneError("Parse error at " + std::string(pex.getFile()) + ":" +
	        	std::to_string(pex.getLine()) + " - " + std::string(pex.getError()));
	    }

	    try {
	    	const libconfig::Setting& root = cfg.getRoot()["scene"];
	    	if (root.exists("camera")) {
		    	_camera = (RayTracer::Camera) {(root["camera"])};
			} else {
				throw SceneError("Missing camera");
			}
	    	
	    	if (root.exists("primitives")) {
		    	parsePrimitivesFromCfg(root["primitives"]);
			}

			if (root.exists("lights")) {
		    	parseLightsFromCfg(root["lights"]);
			}
	    } catch (const std::exception& e) {
	    	throw SceneError(e.what());
	    }

	}

	void Scene::loadPrimitivesPlugins(void)
	{
		void *handle = Utils::DynamicPlugins::openLibrary("./plugins/sphere_lib.so");
		FactoryPrim::registerPrimitive("sphere", Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)>("make_sphere_prim", handle));
		
		handle = Utils::DynamicPlugins::openLibrary("./plugins/plane_lib.so");
		FactoryPrim::registerPrimitive("plane", Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)>("make_plane_prim", handle));
		
		handle = Utils::DynamicPlugins::openLibrary("./plugins/cylinder_lib.so");
		FactoryPrim::registerPrimitive("cylinder", Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)>("make_cylinder_prim", handle));
		
		handle = Utils::DynamicPlugins::openLibrary("./plugins/disk_lib.so");
		FactoryPrim::registerPrimitive("disk", Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)>("make_disk_prim", handle));

		handle = Utils::DynamicPlugins::openLibrary("./plugins/cone_lib.so");
		FactoryPrim::registerPrimitive("cone", Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)>("make_cone_prim", handle));
	}
	
	void Scene::loadLightsPlugins(void)
	{
		void *handle = Utils::DynamicPlugins::openLibrary("./plugins/point_lib.so");
		FactoryLight::registerLight("point", Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::ILights>(*)(const libconfig::Setting &)>("make_point_light", handle));
		
		handle = Utils::DynamicPlugins::openLibrary("./plugins/ambiant_lib.so");
		FactoryLight::registerLight("ambiant", Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::ILights>(*)(const libconfig::Setting &)>("make_ambiant_light", handle));
		
		handle = Utils::DynamicPlugins::openLibrary("./plugins/directional_lib.so");
		FactoryLight::registerLight("directional", Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::ILights>(*)(const libconfig::Setting &)>("make_directional_light", handle));
	}

	void Scene::parsePrimitivesFromCfg(const libconfig::Setting& primitives)
	{
		if (primitives.exists("spheres")) {
			const libconfig::Setting& spheres = primitives["spheres"];

			int spheresCount = spheres.getLength();

			for (int i = 0; i < spheresCount; ++i) {
		    	_primitives.push_back(FactoryPrim::createPrimitive("sphere", spheres[i]));
			}
		}

		if (primitives.exists("planes")) {
			const libconfig::Setting& planes = primitives["planes"];

			int planesCount = planes.getLength();

			for (int i = 0; i < planesCount; ++i) {
		    	_primitives.push_back(FactoryPrim::createPrimitive("plane", planes[i]));
			}
		}

		if (primitives.exists("cylinders")) {
			const libconfig::Setting& cylinders = primitives["cylinders"];

			int cylindersCount = cylinders.getLength();

			for (int i = 0; i < cylindersCount; ++i) {
		    	_primitives.push_back(FactoryPrim::createPrimitive("cylinder", cylinders[i]));
			}
		}

		if (primitives.exists("cones")) {
			const libconfig::Setting& cones = primitives["cones"];

			int conesCount = cones.getLength();

			for (int i = 0; i < conesCount; ++i) {
		    	_primitives.push_back(FactoryPrim::createPrimitive("cone", cones[i]));
			}
		}

		if (primitives.exists("disks")) {
			const libconfig::Setting& disks = primitives["disks"];

			int disksCount = disks.getLength();

			for (int i = 0; i < disksCount; ++i) {
		    	_primitives.push_back(FactoryPrim::createPrimitive("disk", disks[i]));
			}
		}
	}

	void Scene::parseLightsFromCfg(const libconfig::Setting& lights)
	{
		if (lights.exists("point")) {
			const libconfig::Setting& point = lights["point"];

			int pointCount = point.getLength();

			for (int i = 0; i < pointCount; ++i) {
		    	_lights.push_back(FactoryLight::createLights("point", point[i]));
			}
		}

		if (lights.exists("directional")) {
			const libconfig::Setting& directional = lights["directional"];

			int directionalCount = directional.getLength();

			for (int i = 0; i < directionalCount; ++i) {
		    	_lights.push_back(FactoryLight::createLights("directional", directional[i]));
			}
		}
		if (lights.exists("ambiant")) {
			const libconfig::Setting& ambiant = lights["ambiant"];

		    _lights.push_back(FactoryLight::createLights("ambiant", ambiant));
		}
	}

	std::vector<std::shared_ptr<RayTracer::IPrimitives>> Scene::getPrimitives(void) { return _primitives; }

	std::vector<std::shared_ptr<RayTracer::ILights>> Scene::getLights(void) { return _lights; }

	RayTracer::Camera Scene::getCamera(void) { return _camera; }

	Scene::SceneError::SceneError(const std::string &message): RayTracer::RayTracerError("SceneError: " + message) {}
}
