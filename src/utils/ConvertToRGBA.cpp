#include "../material/Color.hpp"

#include <cstdint>
#include <algorithm>

namespace Utils
{
	// static uint32_t ConvertColorToRGBA(const RayTracer::Color &color)
	// {
	// 	uint8_t r = static_cast<uint8_t> (color.getR() * 255.0f);
	// 	uint8_t g = static_cast<uint8_t> (color.getG() * 255.0f);
	// 	uint8_t b = static_cast<uint8_t> (color.getB() * 255.0f);
	// 	uint8_t a = static_cast<uint8_t> (color.getA() * 255.0f);

	// 	uint32_t rgba = (a << 24) | (b << 16) | (g << 8) | r;
	// 	return rgba;
	// }

	// static std::string ConvertColorToString(const RayTracer::Color &color)
	// {
	// 	std::string result = "";

	// 	result += std::to_string(std::clamp(color.getR() * 255.0), 0.0, 255.0) + " ";
	// 	result += std::to_string(std::clamp(color.getG() * 255.0), 0.0, 255.0) + " ";
	// 	result += std::to_string(std::clamp(color.getB() * 255.0), 0.0, 255.0) + " ";
	// 	result += std::to_string(std::clamp(color.getA() * 255.0), 0.0, 255.0) + "\n";

	// 	return result;
	// }
}