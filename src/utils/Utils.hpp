#pragma once

#include <libconfig.h++>

namespace Utils
{
	class Util {
	public:
		static double readSettingAsDouble(const libconfig::Setting& setting);
	};
}
