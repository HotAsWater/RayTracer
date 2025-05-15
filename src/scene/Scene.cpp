#include "Scene.hpp"

namespace RayTracer
{
	void Scene::createSceneFromFile(const std::string &scene_file)
	{
		loadPrimitivesPlugins();
		loadLightsPlugins();

		libconfig::Config cfg;

		try {
			printf("\nOpening scene file: %s\n", scene_file.c_str());
	        cfg.readFile(scene_file.c_str());
	    } catch(const libconfig::FileIOException &fioex) {
	        throw SceneError("I/O error while reading file.\n");
	    } catch(const libconfig::ParseException &pex) {
	        throw SceneError("Parse error at " + std::string(pex.getFile()) + ":" +
	        	std::to_string(pex.getLine()) + " - " + std::string(pex.getError()));
	    }

	    _loadedScenes.emplace(scene_file);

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

			if (root.exists("imports")) {
		    	parseImportsFromCfg(root["imports"]);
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
		for (const auto& pair : FactoryPrim::primitivesMap) {
			if (primitives.exists(pair.first.c_str())) {
				const libconfig::Setting& prims = primitives[pair.first.c_str()];

				int primsCount = prims.getLength();

				for (int i = 0; i < primsCount; ++i) {
			    	_primitives.push_back(FactoryPrim::createPrimitive(pair.first.c_str(), prims[i]));
				}
			}
		}
	}

	void Scene::parseLightsFromCfg(const libconfig::Setting& lights)
	{
		for (const auto& pair : FactoryLight::lightsMap) {
			if (lights.exists(pair.first.c_str())) {
				const libconfig::Setting& ligh = lights[pair.first.c_str()];

				int lightsCount = ligh.getLength();

				for (int i = 0; i < lightsCount; ++i) {
			    	_lights.push_back(FactoryLight::createLights(pair.first.c_str(), ligh[i]));
				}
			}
		}
	}

	void Scene::parsePrimitivesFromCfg(const libconfig::Setting& primitives, const Math::Point3D &origin, const  Math::Vec3 &rotation)
	{
		for (const auto& pair : FactoryPrim::primitivesMap) {
			if (primitives.exists(pair.first.c_str())) {
				const libconfig::Setting& prims = primitives[pair.first.c_str()];

				int primsCount = prims.getLength();

				for (int i = 0; i < primsCount; ++i) {
			    	// _primitives.push_back(FactoryPrim::createPrimitive(pair.first.c_str(), prims[i]));
			    	std::shared_ptr<RayTracer::IPrimitives> prim = FactoryPrim::createPrimitive(pair.first.c_str(), prims[i]);

			    	Math::Vec3 dirToPrim(prim->getOrigin());
			    	dirToPrim = Math::MatrciesMethods::rotateVector(dirToPrim, rotation);
			    	prim->setOrigin(origin + dirToPrim);
			    	prim->setDirection(Math::MatrciesMethods::rotateVector(prim->getDirection(), rotation));
			    	// printf("%.2f %.2f %.2f\n", prim->getDirection().getX(), prim->getDirection().getY(), prim->getDirection().getZ());
			    	_primitives.push_back(prim);
				}
			}
		}
	}

	// void Scene::parseLightsFromCfg(const libconfig::Setting& lights, const Math::Point3D &origin, const  Math::Vec3 &rotation)
	// {
	// 	for (const auto& pair : FactoryLight::lightsMap) {
	// 		if (lights.exists(pair.first.c_str())) {
	// 			const libconfig::Setting& ligh = lights[pair.first.c_str()];

	// 			int lightsCount = ligh.getLength();

	// 			for (int i = 0; i < lightsCount; ++i) {
	// 		    	_lights.push_back(FactoryLight::createLights(pair.first.c_str(), ligh[i]));
	// 			}
	// 		}
	// 	}
	// }

	void Scene::parseImportsFromCfg(const libconfig::Setting& imports)
	{
		std::string path;
		Math::Point3D origin {};
		Math::Vec3 rotation {};
		libconfig::Config import;
		
		int importsCount = imports.getLength();

		for (int i = 0; i < importsCount; ++i) {
			
			path = std::string(imports[i]["path"]);
			
			const auto &o = imports[i]["origin"];
			const auto &r = imports[i]["rotation"];
			origin = (Math::Point3D) {Utils::Util::readSettingAsDouble(o["x"]),
					Utils::Util::readSettingAsDouble(o["y"]),
					Utils::Util::readSettingAsDouble(o["z"])};

			rotation = (Math::Vec3) {Utils::Util::readSettingAsDouble(r["x"]),
					Utils::Util::readSettingAsDouble(r["y"]),
					Utils::Util::readSettingAsDouble(r["z"])};
			if (!_loadedScenes.emplace(path).second) {
				printf("%s As already been loaded, skipping scene\n", path.c_str());
				continue;
			}

			try {
				printf("Opening scene file: %s\n", path.c_str());
		        import.readFile(path.c_str());
		    } catch(const libconfig::FileIOException &fioex) {
		        printf("I/O error while reading file.\n");
		    } catch(const libconfig::ParseException &pex) {
		        printf("%s\n", ("Parse error at " + std::string(pex.getFile()) + ":" +
		        	std::to_string(pex.getLine()) + " - " + std::string(pex.getError())).c_str());
		    }

		    try {
		    	const libconfig::Setting& root = import.getRoot()["scene"];
		    	if (root.exists("primitives")) {
			    	parsePrimitivesFromCfg(root["primitives"], origin, rotation);
				}

				if (root.exists("lights")) {
			    	parseLightsFromCfg(root["lights"]);
				}

				if (root.exists("imports")) {
			    	parseImportsFromCfg(root["imports"]);
				}
			} catch (const std::exception& e) {
	    		printf("SceneError: %s, in %s, skipping scene\n", e.what(), path.c_str());
	    	}
		}
	}

	std::vector<std::shared_ptr<RayTracer::IPrimitives>> Scene::getPrimitives(void) { return _primitives; }

	std::vector<std::shared_ptr<RayTracer::ILights>> Scene::getLights(void) { return _lights; }

	RayTracer::Camera Scene::getCamera(void) { return _camera; }

	Scene::SceneError::SceneError(const std::string &message): RayTracer::RayTracerError("SceneError: " + message) {}
}
