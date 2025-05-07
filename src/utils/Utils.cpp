#include "Utils.hpp"

namespace Utils
{
	double Util::readSettingAsDouble(const libconfig::Setting& setting) {
	    if (setting.getType() == libconfig::Setting::TypeInt)
	        return static_cast<double>(static_cast<int>(setting));
	    else if (setting.getType() == libconfig::Setting::TypeFloat)
	        return static_cast<double>(static_cast<float>(setting));
	    else
	        throw libconfig::SettingTypeException(setting, "Expected int or float value");
	}
}