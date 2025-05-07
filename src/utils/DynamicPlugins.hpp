#pragma once

#include "../primitives/IPrimitives.hpp"
#include "../error/Error.hpp"
#include <iostream>
#include "dlfcn.h"

namespace Utils
{
    class DynamicPlugins {
        public:
            class DynamicPluginsError : public RayTracer::RayTracerError {
            public:
                explicit DynamicPluginsError(const std::string& message);
            };

            ~DynamicPlugins() = default;

            static void *openLibrary(std::string file);
            static void closeLibrary(void *handle);

            template <typename Type>
            static Type libraryFunctionLoad(std::string name, void *handle) {
                Type function = (Type) dlsym(handle, name.c_str());
                char *error = dlerror();

                if (error != nullptr) {
                    std::cout << "Failed to load :" << name << std::endl;
                    return nullptr;
                }
                std::cout << "Perfectly loaded :" << name << std::endl;
                return function;
            }

        protected:
        private:
    };
}