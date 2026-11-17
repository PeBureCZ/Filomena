#pragma once

#include "BasicTypes.h"

constexpr inline int MAX_SIZE = 7680;
constexpr inline int TOP_BAR_HEIGHT = 70;

constexpr inline int CATEGORY_BUTTON_MARGIN = 4;
constexpr inline int SECTION_BUTTON_MARGIN = CATEGORY_BUTTON_MARGIN;
constexpr inline int ITEM_BUTTON_MARGIN = SECTION_BUTTON_MARGIN;

constexpr inline unsigned int CATEGORY_TEXT_SIZE_PXLS = 17;
constexpr inline int CATEGORY_TEXT_PADDING_PXLS = 14; //above and below the text
constexpr inline ISize CATEGORY_BUTTON_SIZE(230, static_cast<int>(CATEGORY_TEXT_SIZE_PXLS) + 2 * CATEGORY_TEXT_PADDING_PXLS); //== category_button.png
constexpr inline ISize CATEGORY_SIZE(CATEGORY_BUTTON_SIZE.width + 2 * CATEGORY_BUTTON_MARGIN, CATEGORY_BUTTON_SIZE.height + 2 * CATEGORY_BUTTON_MARGIN);

constexpr inline unsigned int BORDER_WIDTH_PXLS = 2;

//image folders next to the exe (= assets/Gui, assets/Icons): Gui is the engine's default image folder, icons go through filomena::loadIconImage()
constexpr inline const wchar_t* GUI_IMAGE_FOLDER = L"Gui";
constexpr inline const wchar_t* ICON_IMAGE_FOLDER = L"Icons";
constexpr inline const char* DEFAULT_ICON_NAME = "icon_cart";
constexpr inline ISize ICON_IMAGE_SIZE(60, 60); //every icon in <exe>\Icons (other sizes are not offered in SelectIconWindow)
constexpr inline unsigned char DEFAULT_ICON_BUTTON_ALPHA = 100; //default icon on an icon button (filomena::createIconButton)
//shown for "no unit" in the unit menus (the item stores an empty unit); reserved, never a unit in Settings
constexpr inline const char* NO_UNIT_TEXT = "-";
//every styled button image <name>.png has a <name><HOVER_IMAGE_SUFFIX>.png pair (StyledButton)
constexpr inline const char* HOVER_IMAGE_SUFFIX = "_hover";

constexpr inline ISize SECTION_BUTTON_SIZE(150, 45);
constexpr inline ISize SECTION_SIZE(SECTION_BUTTON_SIZE.width + 2 * SECTION_BUTTON_MARGIN, SECTION_BUTTON_SIZE.height + 2 * SECTION_BUTTON_MARGIN);

constexpr inline MgeColor WHITE_COLOR = MgeColor(255, 255, 255);
constexpr inline MgeColor DEF_GRAY_COLOR = MgeColor(245, 245, 245);
constexpr inline MgeColor BORDER_GRAY_COLOR = MgeColor(220, 220, 220);
constexpr inline MgeColor DEF_BLUE_COLOR = MgeColor(65, 107, 178);
constexpr inline MgeColor BLACK_COLOR = MgeColor(0, 0, 0);
constexpr inline MgeColor BUTTON_TEXT_COLOR = MgeColor(31, 42, 68);

//editable texts (AddWindow fields, list name in the top bar): gray, blue while edited / hovered
constexpr inline MgeColor INPUT_COLOR = MgeColor(248, 248, 248);
constexpr inline MgeColor INPUT_UNDER_EDIT_COLOR = MgeColor(225, 232, 245);
constexpr inline MgeColor REFERENCED_ITEM_COLOR = MgeColor(215, 245, 215); //tint of an item button whose value comes from a reference (light green)
