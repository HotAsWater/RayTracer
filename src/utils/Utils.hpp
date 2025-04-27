#pragma once

#include <libconfig.h++>

namespace Utils
{
	double readSettingAsDouble(const libconfig::Setting& setting);
}
