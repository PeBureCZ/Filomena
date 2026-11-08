#pragma once
#include <string>
#include <string_view>

namespace filomenaVersion
{
	/**UTF-8, shown next to the MGE / MJS versions; "1.0.0" after the full release*/
	constexpr std::string_view VERSION = "0.9.0";

	[[nodiscard]] inline std::string getVersion()
	{
		return std::string(VERSION);
	}
}
