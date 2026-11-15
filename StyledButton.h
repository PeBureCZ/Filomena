#pragma once
#include <string>

#include "MgeButton.h"

namespace filomena
{
	/**image button in the shared Filomena style: <exe>\Gui\<imageName>.png + <imageName>_hover.png;
	the active state (selected section / category) keeps the hover look, the disabled state the normal image (engine: semi-transparent)*/
	[[nodiscard]] mge::Button createStyledButton(const std::string& imageName,
		GraphicItemLayer layer = GraphicItemLayer::GUI_LAYER, const FPoint& position = FPoint());

	/**element icon <exe>\Icons\<iconName>.png; empty name == the default icon (DEFAULT_ICON_NAME)*/
	[[nodiscard]] MgeImage loadIconImage(const std::string& iconName, GraphicItemLayer layer);

	/**button showing an icon (loadIconImage()) tinted DEF_GRAY_COLOR, DEF_BLUE_COLOR when hovered;
	the default icon (empty name) is semi-transparent (DEFAULT_ICON_BUTTON_ALPHA)*/
	[[nodiscard]] mge::Button createIconButton(const std::string& iconName, GraphicItemLayer layer, const FPoint& position = FPoint());

	/**invisible frame with the button centered in it; the caller adds the frame to its parent and sets min / max size or alignment*/
	[[nodiscard]] mge::Frame createButtonFrame(const mge::Button& button, const ISize& frameSize, const FPoint& position = FPoint());
}
