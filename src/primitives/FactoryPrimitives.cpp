#include "FactoryPrimitives.hpp"

namespace RayTracer
{
	std::shared_ptr<RayTracer::IPrimitives> FactoryPrim::createPrimitive(const std::string &primType, const libconfig::Setting &setting)
	{
		if (primType == "sphere") {
			void *handle = Utils::DynamicPlugins::openLibrary("./plugins/sphere_lib.so");
			std::shared_ptr<RayTracer::IPrimitives>(*function)(const libconfig::Setting &)= Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)>("make_sphere_prim", handle);
			return function(setting);
		} else if (primType == "plane") {
			void *handle = Utils::DynamicPlugins::openLibrary("./plugins/plane_lib.so");
			std::shared_ptr<RayTracer::IPrimitives>(*function)(const libconfig::Setting &)= Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)>("make_plane_prim", handle);
			return function(setting);
		} else if (primType == "cylinder") {
			void *handle = Utils::DynamicPlugins::openLibrary("./plugins/cylinder_lib.so");
			std::shared_ptr<RayTracer::IPrimitives>(*function)(const libconfig::Setting &)= Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)>("make_cylinder_prim", handle);
			return function(setting);
		} else if (primType == "disk") {
			void *handle = Utils::DynamicPlugins::openLibrary("./plugins/disk_lib.so");
			std::shared_ptr<RayTracer::IPrimitives>(*function)(const libconfig::Setting &)= Utils::DynamicPlugins::libraryFunctionLoad<std::shared_ptr<RayTracer::IPrimitives>(*)(const libconfig::Setting &)>("make_disk_prim", handle);
			return function(setting);
		}
		return nullptr;
	}
}
