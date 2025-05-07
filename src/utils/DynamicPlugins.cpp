#include "DynamicPlugins.hpp"

namespace Utils
{
    void *DynamicPlugins::openLibrary(std::string file) {
        void *handle = dlopen(file.c_str(), RTLD_LAZY);
        if (handle == nullptr)
            throw DynamicPluginsError("File opening failed.");
        dlerror();
        return handle;
    }

    void DynamicPlugins::closeLibrary(void *handle) {
        int close = dlclose(handle);
        if (close != 0)
            throw DynamicPluginsError("File closing failed.");
    }

    DynamicPlugins::DynamicPluginsError::DynamicPluginsError(const std::string &message): RayTracer::RayTracerError("DynamicPluginsError: " + message) {}
}