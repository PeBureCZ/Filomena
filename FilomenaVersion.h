#pragma once
#include <string>
#include <string_view>

#include "version.h"

namespace filomenaVersion
{
	constexpr std::string_view VERSION = "1.0.1"; //UTF8

	/**MGE snapshot Filomena is built against (MgeDir in Dependencies.props); change both together*/
	constexpr std::string_view MGE_EXPECTED_VERSION = "0.3.0";
	static_assert(mgeVersion::VERSION == MGE_EXPECTED_VERSION, "Filomena expects another MGE version: check MgeDir in Dependencies.props");

	[[nodiscard]] inline std::string getVersion()
	{
		return std::string(VERSION);
	}
}
