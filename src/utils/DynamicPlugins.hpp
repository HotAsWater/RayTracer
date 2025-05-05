#pragma once

#include <iostream>
#include "dlfcn.h"

class DynamicPlugins {
    public:
        class Error : public std::exception {
            private:
                std::string _message;
            public:
                Error(std::string message);
                ~Error();
                const char *what() const noexcept override;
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
