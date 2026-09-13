#pragma once

#include "BasicTypes.h"

constexpr inline int MAX_SIZE = 7680;
constexpr inline int TOP_BAR_HEIGHT = 70;

constexpr inline ISize CATEGORY_BUTTON_SIZE(230, 78);
constexpr inline int CATEGORY_BUTTON_MARGIN = 10;
constexpr inline ISize CATEGORY_SIZE(CATEGORY_BUTTON_SIZE.width + 2 * CATEGORY_BUTTON_MARGIN, CATEGORY_BUTTON_SIZE.height + 2 * CATEGORY_BUTTON_MARGIN);

constexpr inline unsigned int BORDER_WIDTH_PXLS = 2;

constexpr inline ISize SECTION_BUTTON_SIZE(150, 45);
constexpr inline int SECTION_BUTTON_MARGIN = 4;
constexpr inline ISize SECTION_SIZE(SECTION_BUTTON_SIZE.width + 2 * SECTION_BUTTON_MARGIN, SECTION_BUTTON_SIZE.height + 2 * SECTION_BUTTON_MARGIN);

constexpr inline mgeType::Color_RGBA WHITE_COLOR = mgeType::Color_RGBA(255, 255, 255);
constexpr inline mgeType::Color_RGBA DEF_GRAY_COLOR = mgeType::Color_RGBA(245, 245, 245);
constexpr inline mgeType::Color_RGBA BORDER_GRAY_COLOR = mgeType::Color_RGBA(220, 220, 220);
constexpr inline mgeType::Color_RGBA DEF_BLUE_COLOR = mgeType::Color_RGBA(65, 107, 178); //45, 87, 158
constexpr inline mgeType::Color_RGBA BLACK_COLOR = mgeType::Color_RGBA(0, 0, 0);
constexpr inline mgeType::Color_RGBA INVISIBLE_COLOR = mgeType::Color_RGBA(0, 0, 0, 0);