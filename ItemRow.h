#pragma once
#include "MgeSizer.h"

#include <vector>
#include <utility>
#include <string>

#include "BudgetElement.h"
#include "SharedForHandlers.h"

constexpr ISize ITEM_BUTTON_SIZE = ISize(250, 45);
constexpr ISize ITEM_MIN_SIZE = ISize(252, 47);

class BudgetElement;

class ItemRow : public MgeSizer
{
public:
	explicit ItemRow()
		: MgeSizer(SizerType::HORIZONTAL)
	{
	}

	void setMaxItemSize(ISize size);
	void createItemButton(const std::string& item);
	void setItemsCountTo(size_t count);
	void setItemName(size_t indexInRow, const std::string& name);

	size_t getItemCount() const noexcept;

private:

	ISize m_maxItemSize = ISize(ITEM_MIN_SIZE);
	std::vector<BudgetGuiElement> m_itemGuiElements;
};

