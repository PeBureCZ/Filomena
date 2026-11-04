#pragma once
#include "MgeSizer.h"

#include <vector>
#include <utility>
#include <string>
#include <optional>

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
	/**index of the item button in this row, nullopt when the button is not here*/
	[[nodiscard]] std::optional<size_t> getItemIndex(uintptr_t buttonId) const;

private:

	ISize m_maxItemSize = ISize(ITEM_MIN_SIZE);
	std::vector<BudgetGuiElement> m_itemGuiElements;
};

