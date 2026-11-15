#include "SelectIconWindow.h"

#include <algorithm>

#include "GlobalEvents.h"
#include "GlobalFunctions.h"
#include "MgeButton.h"
#include "MgeTextFrame.h"
#include "StyledButton.h"
#include "IconFiles.h"

namespace
{
	constexpr int ARROW_WIDTH_PXLS = 46; //== arrow_u.png / arrow_d.png
	constexpr int ARROW_HEIGHT_PXLS = 36;
	constexpr int CELL_STEP_PXLS = SelectIconWindowConstants::ICON_SIZE_PXLS + SelectIconWindowConstants::MARGIN_PXLS;
	constexpr int GRID_Y_PXLS = SelectIconWindowConstants::HEADER_HEIGHT_PXLS + SelectIconWindowConstants::MARGIN_PXLS;
	constexpr int SIDE_COLUMN_X_PXLS = SelectIconWindowConstants::MARGIN_PXLS + SelectIconWindowConstants::GRID_WIDTH_PXLS
		+ 2 * SelectIconWindowConstants::MARGIN_PXLS;
}

SelectIconWindow::SelectIconWindow(uintptr_t ownerWindowId, IconSelectedCallback onIconSelected)
	: MgeWindow(FPoint(200, 200), ISize(SelectIconWindowConstants::WIN_WIDTH_PXLS, SelectIconWindowConstants::WIN_HEIGHT_PXLS))
	, m_ownerWindowId(ownerWindowId)
	, m_onIconSelected(std::move(onIconSelected))
{
	bindEvent<CloseMgeWindowEvent>([this](const CloseMgeWindowEvent& event)
		{
			if (event.m_widgetId == m_ownerWindowId)
				closeWindow();
		});
}

void SelectIconWindow::initialize() noexcept
{
	using namespace SelectIconWindowConstants;

	const ISize size = getSize();
	auto renderWinSize = ML_wrapper::getGlobalMlWrapper()->getRenderWindowSize();
	setAbsolutePosition(IPoint(renderWinSize.width / 2 - size.width / 2, renderWinSize.height / 2 - size.height / 2).asFloat());

	m_windowBackground = mge::createFrame(FPoint(), size, GraphicItemLayer::WINDOW_LAYER);
	m_windowBackground->setColor(255, 255, 255);
	m_windowBackground->setBorder(BorderSide::All, 2, MgeColor(200, 200, 200));
	addWidget(m_windowBackground);

	auto headerFrame = mge::createFrame(FPoint(), ISize(size.width, HEADER_HEIGHT_PXLS), GraphicItemLayer::WINDOW_LAYER);
	m_windowBackground->addWidget(headerFrame);
	auto headerText = mge::createTextFrame(FPoint(5, 5), ISize(1, 1), L"Vybrat ikonu", 20, GraphicItemLayer::WINDOW_LAYER, MgeColor(240, 240, 240));
	m_windowBackground->addWidget(headerText);

	setCloseButton(createImageButton("close", FPoint(-5.f, 5.f), GuiAlign::TopRight));

	//side column: the default icon level with the first row, the arrows by the last two rows
	auto defaultIconButton = filomena::createIconButton(std::string(), GraphicItemLayer::WINDOW_LAYER,
		FPoint(static_cast<float>(SIDE_COLUMN_X_PXLS), static_cast<float>(GRID_Y_PXLS)));
	defaultIconButton->setOnLMBClick([this]() { onIconClick(std::string()); });
	m_windowBackground->addWidget(defaultIconButton);

	const float arrowX = static_cast<float>(SIDE_COLUMN_X_PXLS + (SIDE_COLUMN_WIDTH_PXLS - ARROW_WIDTH_PXLS) / 2);
	const int arrowInCellY = (ICON_SIZE_PXLS - ARROW_HEIGHT_PXLS) / 2;
	m_arrowUpButton = createImageButton("arrow_u",
		FPoint(arrowX, static_cast<float>(GRID_Y_PXLS + (VISIBLE_ROWS - 2) * CELL_STEP_PXLS + arrowInCellY)));
	m_arrowUpButton->setOnLMBClick([this]() { scrollRows(-1); });
	m_arrowDownButton = createImageButton("arrow_d",
		FPoint(arrowX, static_cast<float>(GRID_Y_PXLS + (VISIBLE_ROWS - 1) * CELL_STEP_PXLS + arrowInCellY)));
	m_arrowDownButton->setOnLMBClick([this]() { scrollRows(1); });

	m_iconNames = filomena::findIconNames(mgeCore::getExecutableLocation() / ICON_IMAGE_FOLDER, ICON_IMAGE_SIZE);
	std::erase(m_iconNames, std::string(DEFAULT_ICON_NAME)); //offered by the default icon button

	showRows(); //also lays the window out
}

void SelectIconWindow::showRows()
{
	using namespace SelectIconWindowConstants;

	for (auto& button : m_gridButtons)
		m_windowBackground->removeChildFromWidget(std::move(button));
	m_gridButtons.clear();

	const size_t firstIndex = m_firstShownRow * COLUMNS;
	const size_t endIndex = (std::min)(m_iconNames.size(), firstIndex + static_cast<size_t>(VISIBLE_ROWS * COLUMNS));
	for (size_t index = firstIndex; index < endIndex; ++index)
	{
		const int cell = static_cast<int>(index - firstIndex);
		const FPoint position(static_cast<float>(MARGIN_PXLS + (cell % COLUMNS) * CELL_STEP_PXLS),
			static_cast<float>(GRID_Y_PXLS + (cell / COLUMNS) * CELL_STEP_PXLS));
		auto button = filomena::createIconButton(m_iconNames[index], GraphicItemLayer::WINDOW_LAYER, position);
		button->setOnLMBClick([this, iconName = m_iconNames[index]]() { onIconClick(iconName); });
		m_windowBackground->addWidget(button);
		m_gridButtons.push_back(std::move(button));
	}

	m_arrowUpButton->setIsDisabled(m_firstShownRow == 0);
	m_arrowDownButton->setIsDisabled(m_firstShownRow + VISIBLE_ROWS >= getRowCount());
	layout();
}

void SelectIconWindow::scrollRows(int rowDelta)
{
	const size_t maxFirstRow = getRowCount() > static_cast<size_t>(SelectIconWindowConstants::VISIBLE_ROWS)
		? getRowCount() - SelectIconWindowConstants::VISIBLE_ROWS
		: 0;
	const size_t newFirstRow = (rowDelta < 0)
		? m_firstShownRow - (std::min)(m_firstShownRow, static_cast<size_t>(-rowDelta))
		: (std::min)(maxFirstRow, m_firstShownRow + static_cast<size_t>(rowDelta));
	if (newFirstRow == m_firstShownRow)
		return;

	m_firstShownRow = newFirstRow;
	showRows();
}

size_t SelectIconWindow::getRowCount() const noexcept
{
	return (m_iconNames.size() + SelectIconWindowConstants::COLUMNS - 1) / SelectIconWindowConstants::COLUMNS;
}

std::shared_ptr<MgeButton> SelectIconWindow::createImageButton(const std::string& imageName, const FPoint& position, GuiAlign alignment)
{
	auto button = filomena::createStyledButton(imageName, GraphicItemLayer::WINDOW_LAYER, position);
	button->setAlignment(alignment);
	m_windowBackground->addWidget(button);
	return button;
}

void SelectIconWindow::onIconClick(const std::string& iconName)
{
	if (m_onIconSelected)
		m_onIconSelected(iconName);
	closeWindow();
}
