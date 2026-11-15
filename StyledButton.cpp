#include "StyledButton.h"

#include <filesystem>

#include "GlobalFunctions.h"
#include "MgeTextFrame.h"
#include "Definitions.h"

namespace filomena
{
	mge::Button createStyledButton(const std::string& imageName, GraphicItemLayer layer, const FPoint& position)
	{
		MgeImage image = MgeImage::loadImageFromDefaultFolder(imageName, layer);
		const TextureId normalTexture = image.getTextureID();
		const TextureId hoverTexture = MgeImage::loadImageFromDefaultFolder(imageName + HOVER_IMAGE_SUFFIX, layer).getTextureID();

		//active (+ hovered active) = hover look, disabled = normal image with the engine's disabled color
		auto newButton = mge::createButton(position, std::move(image), hoverTexture, hoverTexture, normalTexture, hoverTexture, layer);
		newButton->setButtonTextColors(BUTTON_TEXT_COLOR, BUTTON_TEXT_COLOR, DISABLED_TEXT_COLOR, BUTTON_TEXT_COLOR, BUTTON_TEXT_COLOR);
		return newButton;
	}

	MgeImage loadIconImage(const std::string& iconName, GraphicItemLayer layer)
	{
		std::filesystem::path path = mgeCore::getExecutableLocation() / ICON_IMAGE_FOLDER;
		path /= mgeCore::fromUTF8(iconName.empty() ? DEFAULT_ICON_NAME : iconName) + L".png";
		return MgeImage::loadTexture(path.wstring(), layer);
	}

	mge::Button createIconButton(const std::string& iconName, GraphicItemLayer layer, const FPoint& position)
	{
		MgeImage iconImage = loadIconImage(iconName, layer);
		_ASSERT(iconImage.getSize() == ICON_IMAGE_SIZE);
		const TextureId iconTexture = iconImage.getTextureID();
		auto button = mge::createButton(position, std::move(iconImage), iconTexture, iconTexture, iconTexture, iconTexture, layer);

		MgeColor color = DEF_GRAY_COLOR;
		MgeColor hoveredColor = DEF_BLUE_COLOR;
		if (iconName.empty())
			color.a = hoveredColor.a = DEFAULT_ICON_BUTTON_ALPHA;
		button->setColor(color);
		button->setHoveredColor(hoveredColor);
		return button;
	}

	mge::Frame createButtonFrame(const mge::Button& button, const ISize& frameSize, const FPoint& position)
	{
		_ASSERT(button);
		auto frame = mge::createFrame(position, frameSize, GraphicItemLayer::GUI_LAYER, INVISIBLE_COLOR);
		if (button)
		{
			button->setAlignment(GuiAlign::MiddleCenter);
			frame->addWidget(button);
		}
		return frame;
	}
}
