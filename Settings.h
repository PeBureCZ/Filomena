#pragma once

#include "GlobalFunctions.h"

//application settings - fixed values for now, later loaded / saved as app settings
namespace settings
{
	constexpr mgeCore::DecimalSeparator ITEM_VALUE_SEPARATOR = mgeCore::DecimalSeparator::DotAndComma;
	constexpr size_t VALUE_MAX_INTEGER_DIGITS = 7;
	constexpr size_t VALUE_MAX_DECIMALS = 2;
}
