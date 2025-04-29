#include "Scene.hpp"

namespace RayTracer
{
	void Scene::createSceneFromFile(const std::string &scene_file)
	{
		libconfig::Config cfg;

		try {
			printf("Opening scene file: %s\n", scene_file.c_str());
	        cfg.readFile(scene_file);
	    } catch(const libconfig::FileIOException &fioex) {
	        std::cerr << "I/O error while reading file." << std::endl;
	        throw(84);
	    } catch(const libconfig::ParseException &pex) {
	        std::cerr << "Parse error at " << pex.getFile() 
	                  << ":" << pex.getLine() << " - " << pex.getError() 
	                  << std::endl;
	        throw(84);
	    }

	    try {
	    	const libconfig::Setting& root = cfg.getRoot()["scene"];
	    	if (root.exists("camera")) {
		    	_camera = (RayTracer::Camera) {(root["camera"])};
			} else {
				// need to specify no camera in scene
				throw(84);
			}
	    	if (root.exists("primitives")) {
		    	parsePrimitivesFromCfg(root["primitives"]);
			}
			if (root.exists("lights")) {
		    	parseLightsFromCfg(root["lights"]);
			}
	    } catch(const libconfig::SettingNotFoundException &nfex) {
	        std::cerr << "No 'window.width' setting in config file." << std::endl;
	    }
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
