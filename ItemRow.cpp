#include "ItemRow.h"
#include "ListData.h"

#include "MgeImage.h"
#include "MgeFrame.h"
#include "Definitions.h"
#include "MgeButton.h"
#include "Events.h"

void ItemRow::setMaxItemSize(ISize size)
{
	m_maxItemSize = size;
	for (auto& guiElement : m_itemGuiElements)
	{
		if (auto element = guiElement.buttonParentBorder.lock())
			element->setMaxSize(m_maxItemSize);
	}
}

void ItemRow::createItemButton(const std::string& item)
{
	MgeImage buttonImage = MgeImage::loadImageFromDefaultFolder("item_button", GraphicItemLayer::GUI_LAYER);
	_ASSERT(ITEM_BUTTON_SIZE.width == buttonImage.getSize().width && ITEM_BUTTON_SIZE.height == buttonImage.getSize().height);

	auto invisFrameAroundButton = mge::createFrame(FPoint(), ISize(1, 1));
	invisFrameAroundButton->setMinSize(ITEM_MIN_SIZE);
	invisFrameAroundButton->setMaxSize(m_maxItemSize);
	invisFrameAroundButton->setColor(INVIS_COLOR);
	addWidget(invisFrameAroundButton);

	auto buttonPart = mge::createButton(FPoint(), std::move(buttonImage));

	buttonPart->setButtonText(item, 17, GuiAlign::MiddleCenter);
	buttonPart->setDefaultButtonColor(DEF_GRAY_COLOR);
	buttonPart->setMouseOverButtonColor(DEF_BLUE_COLOR);
	buttonPart->setButtonTextColors(BLACK_COLOR, WHITE_COLOR);

	auto buttonClickLambda = [this, item, buttonId = buttonPart->getId()]()
		{ sendEvent(ItemButtonClickEvent(buttonId)); };
	buttonPart->setOnLMBClick(std::move(buttonClickLambda));
	buttonPart->setOnRMBClick([this, buttonId = buttonPart->getId()]() { sendEvent(ItemButtonRmbClickEvent(buttonId)); });

	buttonPart->setAlignment(GuiAlign::MiddleCenter);
	m_itemGuiElements.emplace_back(buttonPart, invisFrameAroundButton);
	invisFrameAroundButton->addWidget(buttonPart);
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
			createItemButton("");
	}
}

void ItemRow::setItemName(size_t indexInRow, const std::string& name)
{
	_ASSERT(indexInRow < m_itemGuiElements.size());
	if (indexInRow < m_itemGuiElements.size())
	{
		if (auto button = m_itemGuiElements[indexInRow].button.lock())
			button->setButtonText(name);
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
