#include "ItemRow.h"

#include <string>
#include <vector>

#include "ListData.h"
#include "BudgetElement.h"
#include "MgeButton.h"
#include "MgeImage.h"
#include "MgeFrame.h"
#include "MgeTextFrame.h"
#include "GlobalFunctions.h"
#include "Definitions.h"
#include "StyledButton.h"
#include "Events.h"

namespace
{
	//item button layout (ITEM_BUTTON_SIZE): [icon slot][description][value][unit] in one row
	constexpr int ICON_SLOT_WIDTH_PXLS = ITEM_BUTTON_SIZE.height;
	constexpr int ICON_SIZE_PXLS = 33;
	static_assert((ICON_SLOT_WIDTH_PXLS - ICON_SIZE_PXLS) % 2 == 0); //icon centered on whole pixels
	constexpr int ICON_IMAGE_SIZE_PXLS = 60; //size of the icon images
	constexpr unsigned char ICON_ALPHA = 255; //an own (picked) icon is fully opaque
	constexpr unsigned char DEFAULT_ICON_ALPHA = 80; //item without an own icon: semi-transparent default icon
	constexpr int64_t ICON_Z_OFFSET = 50; //above the button image, below the texts (mgeCore::ZPositionAdditionMode::Text = +100)

	constexpr unsigned int VALUE_TEXT_SIZE_PXLS = 17; //main information of the item
	constexpr unsigned int UNIT_TEXT_SIZE_PXLS = 12;
	constexpr unsigned int DESCRIPTION_TEXT_SIZE_PXLS = 12;

	constexpr int VALUE_UNIT_GAP_PXLS = 4;
	constexpr int DESCRIPTION_VALUE_GAP_PXLS = 8;
	constexpr int RIGHT_MARGIN_PXLS = 8;
	constexpr int TEXT_WIDTH_RESERVE_PXLS = 2; //measured text width can be a pixel short of the drawn glyphs

	constexpr std::wstring_view ELLIPSIS = L"…";

	/**the parts never take hover / clicks from the item button (the engine hit-tests the topmost frame with a collision)*/
	void makePassive(MgeWidget& widget)
	{
		widget.editCollisions().clear();
	}

	/**the sizer keeps the widget exactly this wide, it never grows*/
	void setFixedWidth(MgeWidget& widget, int width_pxls)
	{
		widget.setMinSize(width_pxls, 1);
		widget.setMaxSize(width_pxls, MAX_SIZE);
		widget.setAutoSizeFactor(0.f);
	}

	/**invisible frame of a fixed width, or filling the free space (nullopt)*/
	[[nodiscard]] mge::Frame createSpacer(std::optional<int> width_opt)
	{
		auto spacer = mge::createFrame(FPoint(), ISize(1, 1), GraphicItemLayer::GUI_LAYER, INVISIBLE_COLOR);
		if (width_opt)
			setFixedWidth(*spacer, width_opt.value());
		makePassive(*spacer);
		return spacer;
	}

	[[nodiscard]] mge::TextFrame createText(const std::string& text_utf8, unsigned int textSize_pxls, GuiAlign align)
	{
		auto textFrame = mge::createTextFrame(FPoint(), ISize(1, 1), text_utf8, textSize_pxls, GraphicItemLayer::GUI_LAYER, BUTTON_TEXT_COLOR);
		textFrame->setTextsAlign(align);
		//the frame counts the line gap also after the last line -> a single line would be centered ~2 px too high
		textFrame->setPadding(0, 0, 0, 0, 0);
		for (auto& textLine : textFrame->editTextLines())
			textLine.setZPosition(mgeCore::getDefaultZPosition(mgeCore::ZPositionAdditionMode::Text)); //above the button image and the icon
		makePassive(*textFrame);
		return textFrame;
	}

	[[nodiscard]] int getTextWidth(MgeTextFrame& textFrame)
	{
		auto& textLines = textFrame.editTextLines();
		return textLines.empty() ? 0 : textLines.front().getTextSize().width + TEXT_WIDTH_RESERVE_PXLS;
	}

	/**text frame exactly as wide as its text (value, unit), the width is its min size*/
	[[nodiscard]] mge::TextFrame createFixedWidthText(const std::string& text_utf8, unsigned int textSize_pxls, GuiAlign align)
	{
		auto textFrame = createText(text_utf8, textSize_pxls, align);
		setFixedWidth(*textFrame, getTextWidth(*textFrame));
		return textFrame;
	}

	/**shortens the text with "…" until it fits into maxWidth_pxls (whole characters, UTF-8 safe)*/
	void fitTextWidth(MgeTextFrame& textFrame, int maxWidth_pxls)
	{
		auto& textLines = textFrame.editTextLines();
		if (textLines.empty() || getTextWidth(textFrame) <= maxWidth_pxls)
			return;

		auto& textLine = textLines.front();
		std::wstring text = mgeCore::fromUTF8(textLine.getText());
		while (!text.empty())
		{
			text.pop_back();
			while (!text.empty() && text.back() == L' ')
				text.pop_back(); //no "Nájem …"
			textLine.setText(text + std::wstring(ELLIPSIS));
			if (getTextWidth(textFrame) <= maxWidth_pxls)
				return;
		}
		textLine.setText(std::wstring()); //not even "…" fits
	}

	/**icon centered in a fixed slot as high as the button*/
	[[nodiscard]] mge::Frame createIconSlot(const std::string& iconName)
	{
		auto slot = createSpacer(ICON_SLOT_WIDTH_PXLS);

		MgeImage iconImage = filomena::loadIconImage(iconName, GraphicItemLayer::GUI_LAYER);
		_ASSERT(iconImage.getSize() == ISize(ICON_IMAGE_SIZE_PXLS, ICON_IMAGE_SIZE_PXLS));
		//frame of the image size first (its layout scales from that size), then the image
		auto icon = mge::createFrame(FPoint(), iconImage.getSize(), GraphicItemLayer::GUI_LAYER, INVISIBLE_COLOR);
		icon->setImage(std::move(iconImage));
		icon->setColor(MgeColor(255, 255, 255, iconName.empty() ? DEFAULT_ICON_ALPHA : ICON_ALPHA));
		//hover / leave swaps the button texture: the engine re-creates its sprite at the end of the layer, so with the same z
		// it would then be drawn over the icon
		if (auto graphic = icon->getGraphicComponent())
			graphic->setZPosition(mgeCore::getDefaultZPosition() + ICON_Z_OFFSET, GraphicType::BASIC_GRAPHIC_INDEX);
		icon->setSize(ISize(ICON_SIZE_PXLS, ICON_SIZE_PXLS)); //scaled down by the next layout
		icon->setAlignment(GuiAlign::MiddleCenter);
		slot->addWidget(icon);
		makePassive(*icon);
		return slot;
	}

	/**removes the old content: the content sizer is the only child of an item button (its text is not a child)*/
	void clearItemContent(MgeButton& button)
	{
		std::vector<mge::Widget> oldContent;
		const auto& children = button.getChildren();
		oldContent.reserve(children.size());
		for (const auto& child : children)
		{
			if (auto widget = std::dynamic_pointer_cast<MgeWidget>(child))
				oldContent.push_back(std::move(widget));
		}
		for (auto& widget : oldContent) //not while iterating the children: destroying removes them
			mge::destroyWidget(std::move(widget));
	}

	void buildItemContent(MgeButton& button, const BudgetElement& item)
	{
		auto sizer = mge::createSizer(SizerType::HORIZONTAL); //takes the button size in layout()
		button.addWidget(sizer);

		const bool hasUnit = !item.getUnit().empty();
		const bool hasDescription = !item.getDescription().empty();

		auto valueText = createFixedWidthText(item.getValue(), VALUE_TEXT_SIZE_PXLS, GuiAlign::MiddleCenter);
		auto unitText = hasUnit ? createFixedWidthText(item.getUnit(), UNIT_TEXT_SIZE_PXLS, GuiAlign::MiddleLeft) : nullptr;

		sizer->addWidget(createIconSlot(item.getIconName()));
		if (hasDescription)
		{
			//shortened with "..." when it does not fit
			const int valueAndUnitWidth = valueText->getMinSize().width + (hasUnit ? VALUE_UNIT_GAP_PXLS + unitText->getMinSize().width : 0);
			const int freeWidth = ITEM_BUTTON_SIZE.width - ICON_SLOT_WIDTH_PXLS - DESCRIPTION_VALUE_GAP_PXLS - valueAndUnitWidth - RIGHT_MARGIN_PXLS;
			auto descriptionText = createText(item.getDescription(), DESCRIPTION_TEXT_SIZE_PXLS, GuiAlign::MiddleLeft);
			fitTextWidth(*descriptionText, freeWidth);
			sizer->addWidget(descriptionText);
		}
		else
		{
			sizer->addWidget(createSpacer(std::nullopt));
		}
		sizer->addWidget(createSpacer(DESCRIPTION_VALUE_GAP_PXLS));

		sizer->addWidget(valueText);
		if (hasUnit)
		{
			sizer->addWidget(createSpacer(VALUE_UNIT_GAP_PXLS));
			sizer->addWidget(unitText);
		}
		sizer->addWidget(createSpacer(RIGHT_MARGIN_PXLS));
	}
}

void ItemRow::setMaxItemSize(ISize size)
{
	m_maxItemSize = size;
	//a taller row would leave its item frames (max = slot) at the top of the row
	setMinSize(1, m_maxItemSize.height);
	setMaxSize(MAX_SIZE, m_maxItemSize.height);
	for (auto& guiElement : m_itemGuiElements)
	{
		if (auto element = guiElement.buttonParentBorder.lock())
			element->setMaxSize(m_maxItemSize);
	}
}

void ItemRow::createItemButton()
{
	auto buttonPart = filomena::createStyledButton("item_button");
	_ASSERT(buttonPart->getSize() == ITEM_BUTTON_SIZE);
	//todo: LMB on an item (no action yet)
	buttonPart->setOnRMBClick([this, buttonId = buttonPart->getId()]() { sendEvent(ItemButtonRmbClickEvent(buttonId)); });

	auto invisFrameAroundButton = filomena::createButtonFrame(buttonPart, ITEM_MIN_SIZE);
	invisFrameAroundButton->setMinSize(ITEM_MIN_SIZE);
	invisFrameAroundButton->setMaxSize(m_maxItemSize);
	addWidget(invisFrameAroundButton);
	m_itemGuiElements.emplace_back(buttonPart, invisFrameAroundButton);
}

void ItemRow::setItemsCountTo(size_t count)
{
	if (m_itemGuiElements.size() > count)
	{
		size_t difference = m_itemGuiElements.size() - count;
		while (difference-- != 0 && difference < 200)
		{
			_ASSERT(!m_itemGuiElements.back().buttonParentBorder.expired());
			mge::destroyWidget(std::move(m_itemGuiElements.back().buttonParentBorder.lock()));
			m_itemGuiElements.pop_back();
		}
	}
	else if (m_itemGuiElements.size() < count)
	{
		size_t difference = count - m_itemGuiElements.size();
		while (difference-- != 0 && difference < 200)
			createItemButton();
	}
}

void ItemRow::setItem(size_t indexInRow, const BudgetElement& item)
{
	_ASSERT(indexInRow < m_itemGuiElements.size());
	if (indexInRow >= m_itemGuiElements.size())
		return;

	if (auto button = m_itemGuiElements[indexInRow].button.lock())
	{
		clearItemContent(*button);
		buildItemContent(*button, item);
		//buttons are reused for other items: always set the tint (white == the image as it is)
		const MgeColor tint = item.hasReference() ? REFERENCED_ITEM_COLOR : WHITE_COLOR;
		button->setColor(tint);
		button->setHoveredColor(tint);
	}
}

size_t ItemRow::getItemCount() const noexcept
{
	return m_itemGuiElements.size();
}

std::optional<size_t> ItemRow::getItemIndex(uintptr_t buttonId) const
{
	return findButtonIndex(m_itemGuiElements, buttonId);
}
