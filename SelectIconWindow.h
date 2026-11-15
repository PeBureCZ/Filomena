#pragma once
#include "MgeWindow.h"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "Definitions.h"

namespace SelectIconWindowConstants
{
	constexpr int COLUMNS = 14;
	constexpr int VISIBLE_ROWS = 8; //more rows are reached by the arrow buttons
	constexpr int ICON_SIZE_PXLS = ICON_IMAGE_SIZE.width;
	constexpr int MARGIN_PXLS = 10; //window edge and space between icons
	constexpr int HEADER_HEIGHT_PXLS = 30;
	constexpr int SIDE_COLUMN_WIDTH_PXLS = ICON_SIZE_PXLS; //default icon + arrows, right of the icon grid
	constexpr int GRID_WIDTH_PXLS = COLUMNS * ICON_SIZE_PXLS + (COLUMNS - 1) * MARGIN_PXLS;
	constexpr int GRID_HEIGHT_PXLS = VISIBLE_ROWS * ICON_SIZE_PXLS + (VISIBLE_ROWS - 1) * MARGIN_PXLS;
	constexpr int WIN_WIDTH_PXLS = MARGIN_PXLS + GRID_WIDTH_PXLS + 2 * MARGIN_PXLS + SIDE_COLUMN_WIDTH_PXLS + MARGIN_PXLS;
	constexpr int WIN_HEIGHT_PXLS = HEADER_HEIGHT_PXLS + MARGIN_PXLS + GRID_HEIGHT_PXLS + MARGIN_PXLS;
}

class MgeButton;

/**grid of the icons in <exe>\Icons (ICON_IMAGE_SIZE PNGs only) + the default icon button;
a click on an icon calls the callback and closes the window*/
class SelectIconWindow : public MgeWindow
{
public:
	/**iconName: empty == default icon*/
	using IconSelectedCallback = std::function<void(const std::string& iconName)>;

	/**ownerWindowId: the window closes together with that window (CloseMgeWindowEvent);
	onIconSelected: nullptr == a click on an icon only closes the window*/
	SelectIconWindow(uintptr_t ownerWindowId, IconSelectedCallback onIconSelected);

	void initialize() noexcept override;

private:
	uintptr_t m_ownerWindowId = 0;
	IconSelectedCallback m_onIconSelected;
	std::vector<std::string> m_iconNames; //without the default icon
	std::vector<std::shared_ptr<MgeButton>> m_gridButtons; //buttons of the shown rows
	std::shared_ptr<MgeButton> m_arrowUpButton;
	std::shared_ptr<MgeButton> m_arrowDownButton;
	mge::Frame m_windowBackground;
	size_t m_firstShownRow = 0;

	/**re-creates the grid buttons for the rows from m_firstShownRow and updates the arrows*/
	void showRows();
	void scrollRows(int rowDelta);
	[[nodiscard]] size_t getRowCount() const noexcept;
	/**styled button added to the window background*/
	[[nodiscard]] std::shared_ptr<MgeButton> createImageButton(const std::string& imageName, const FPoint& position,
		GuiAlign alignment = GuiAlign::TopLeft);
	void onIconClick(const std::string& iconName);
};
