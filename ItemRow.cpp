#include "ItemRow.h"
#include "ListData.h"

#include "MgeImage.h"
#include "MgeFrame.h"
#include "Definitions.h"
#include "StyledButton.h"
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
	auto buttonPart = filomena::createStyledButton("item_button");
	_ASSERT(buttonPart->getSize() == ITEM_BUTTON_SIZE);
	buttonPart->setButtonText(item, 17, GuiAlign::MiddleCenter);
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
