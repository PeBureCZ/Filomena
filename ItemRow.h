#pragma once
#include "MgeSizer.h"

#include <vector>
#include <optional>
#include <cstdint>

#include "SharedForHandlers.h"
#include "Definitions.h"

constexpr ISize ITEM_BUTTON_SIZE = ISize(250, 45); //== item_button.png
constexpr ISize ITEM_MIN_SIZE = ISize(ITEM_BUTTON_SIZE.width + 2 * ITEM_BUTTON_MARGIN, ITEM_BUTTON_SIZE.height + 2 * ITEM_BUTTON_MARGIN);

class BudgetElement;

class ItemRow : public MgeSizer
{
public:
	explicit ItemRow()
		: MgeSizer(SizerType::HORIZONTAL)
	{
	}

	/**size of one item slot (button centered in it); the row is exactly one slot high*/
	void setMaxItemSize(ISize size);
	/**empty item button, its content is set by setItem()*/
	void createItemButton();
	void setItemsCountTo(size_t count);
	/**(re)builds the content (icon, description, value, unit) of the button at the index from the item*/
	void setItem(size_t indexInRow, const BudgetElement& item);

	size_t getItemCount() const noexcept;
	/**index of the item button in this row, nullopt when the button is not here*/
	[[nodiscard]] std::optional<size_t> getItemIndex(uintptr_t buttonId) const;

private:

	ISize m_maxItemSize = ISize(ITEM_MIN_SIZE);
	std::vector<BudgetGuiElement> m_itemGuiElements;
};
