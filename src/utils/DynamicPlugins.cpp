#include "DynamicPlugins.hpp"

void *DynamicPlugins::openLibrary(std::string file) {
    void *handle = dlopen(file.c_str(), RTLD_LAZY);
    if (handle == nullptr)
        throw Error("File opening failed.");
    dlerror();
    return handle;
}

void DynamicPlugins::closeLibrary(void *handle) {
    int close = dlclose(handle);
    if (close != 0)
        throw Error("File closing failed.");
}

DynamicPlugins::Error::Error(std::string message) {
    _message = message;
}

DynamicPlugins::Error::~Error() {}

const char *DynamicPlugins::Error::what() const noexcept{
    return _message.c_str();
}