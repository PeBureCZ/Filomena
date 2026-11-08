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

/**marks the button of the active element as active and all others as not active;
the gui elements show the elements from firstVisibleIndex, an active element outside them leaves no button active*/
void updateActiveButton(const std::vector<BudgetGuiElement>& guiElements, size_t firstVisibleIndex, std::optional<size_t> activeElementIndex);

/**frame size (one dimension) that centers a button on whole pixels: the engine centers in float, an odd
frame - button difference puts the image on x.5 and SFML then draws one border column twice and drops the other*/
[[nodiscard]] constexpr int toPixelCenteredFrameSize(int frameSize, int buttonSize) noexcept
{
	return (frameSize > buttonSize) ? frameSize - (frameSize - buttonSize) % 2 : frameSize;
}
static_assert(toPixelCenteredFrameSize(159, 150) == 158 && toPixelCenteredFrameSize(158, 150) == 158);
