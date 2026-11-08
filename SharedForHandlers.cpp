#include "SharedForHandlers.h"

#include "MgeButton.h"

std::optional<size_t> findButtonIndex(const std::vector<BudgetGuiElement>& guiElements, uintptr_t buttonId)
{
	for (size_t index = 0; index < guiElements.size(); ++index)
	{
		if (auto button = guiElements[index].button.lock(); button && button->getId() == buttonId)
			return index;
	}
	return std::nullopt;
}

void updateActiveButton(const std::vector<BudgetGuiElement>& guiElements, size_t firstVisibleIndex, std::optional<size_t> activeElementIndex)
{
	for (size_t index = 0; index < guiElements.size(); ++index)
	{
		if (auto button = guiElements[index].button.lock())
			button->setIsActive(activeElementIndex && activeElementIndex.value() == firstVisibleIndex + index);
	}
}
