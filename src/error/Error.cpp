#include "Error.hpp"

namespace RayTracer
{
    RayTracerError::RayTracerError(const std::string &message) {
        _message = message;
    }

    RayTracerError::~RayTracerError() {}

    const char *RayTracerError::what() const noexcept{
        return _message.c_str();
    }
}
