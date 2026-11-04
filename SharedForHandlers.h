#pragma once

#include <memory>
#include <optional>
#include <vector>
#include <cstdint>

class MgeButton;
class MgeFrame;

struct BudgetGuiElement
{
	std::weak_ptr<MgeButton> button;
	std::weak_ptr<MgeFrame> buttonParentBorder;
};

/**index of the gui element whose button has the id, nullopt when not found*/
[[nodiscard]] std::optional<size_t> findButtonIndex(const std::vector<BudgetGuiElement>& guiElements, uintptr_t buttonId);
