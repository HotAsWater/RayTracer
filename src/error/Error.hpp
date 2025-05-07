#pragma once

#include <exception>
#include <string>

namespace RayTracer
{
	class RayTracerError : public std::exception {
        private:
            std::string _message;
        public:
            explicit RayTracerError(const std::string &message);
            ~RayTracerError();
            const char *what() const noexcept override;
    };
}