#include "ItemHandler.h"

#include <algorithm>
#include <string_view>

#include "MgeButton.h"
#include "BasicShapes.h"
#include "MgeSizer.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "AddWindow.h"
#include "BudgetElement.h"
#include "Events.h"
#include "Settings.h"
#include "version.h"

#include "microJson.h"

constexpr std::string_view SUMA_TEXT = "Suma: ";
constexpr unsigned int SUMA_TEXT_FONT_SIZE = 35;

ItemHandler::ItemHandler()
	: MgeActor(FPoint())
{
	bindEvent<ResizeWindowEvent>([this](const ResizeWindowEvent&) { onResize(); });
	bindEvent<AcceptItemNameEvent>([this](const AcceptItemNameEvent& event) { onAcceptCreateItemEvent(event); });
	bindEvent<UpdateItemsEvent>([this](const UpdateItemsEvent&) { updateAllRows(); });
	bindEvent<ItemButtonRmbClickEvent>([this](const ItemButtonRmbClickEvent& event) { onItemButtonRmbClick(event.buttonId); });
}

void ItemHandler::onResize()
{
	updateAllRows();
}

void ItemHandler::updateAllRows()
{
	auto list = Filomena::getSafeListData();
	size_t maxItemsInRow = getMaxItemsInRow();
	auto category = list->getActiveCategory();
	if (!category || maxItemsInRow == 0)
	{
		if (m_itemRows.size() != 0)
		{
			clearAllItems();
			makeLayout();
		}
		return;
	}

	size_t itemsRequired = category->size();

	auto createRowWithRequiredItems = [&](std::shared_ptr<ItemRow>& row)
		{
			_ASSERT(row);
			if (!row)
				return;

			size_t added = (itemsRequired >= maxItemsInRow)
				? maxItemsInRow
				: itemsRequired;

			row->setItemsCountTo(added);
			itemsRequired -= added;
			row->setMaxItemSize(getMaxItemSize());
		};

	if (itemsRequired == 0)
		clearAllItems();
	else
	{
		for (auto& row : m_itemRows)
		{
			_ASSERT(row);
			if (!row)
				continue;
			createRowWithRequiredItems(row);
		}
	}

	size_t maxRowCount = getMaxRow();
	if (itemsRequired > 0 && m_itemRows.size() < maxRowCount)
	{
		_ASSERT(itemsRequired < 1000);
		while (itemsRequired > 0 && itemsRequired < 1000)
		{
			auto newRow = createNewRow("");
			_ASSERT(newRow);
			createRowWithRequiredItems(newRow);
		}
	}

	setItemValues(category);
	recalculateItemsValue();

	makeLayout();
}

void ItemHandler::createNewItem(const std::string& value, const std::string& iconName, const std::string& description)
{
	auto category = Filomena::getSafeListData()->getActiveCategory();
	_ASSERT(m_itemSizer && !m_parentSizer.expired() && category);
	if (!m_itemSizer || m_parentSizer.expired() || !category)
		return;

	auto item = std::make_shared<BudgetElement>(value, BudgetElement::ElementType::Item, iconName);
	item->setDescription(description);
	category->editElements().push_back(std::move(item));

	size_t maxRowCount = getMaxItemsInRow();
	if (m_itemRows.size() > 0)
	{
		bool created = false;
		for (auto& row : m_itemRows)
		{
			_ASSERT(row);
			if (!row)
				continue;
			if (row->getItemCount() < maxRowCount)
			{
				row->createItemButton(value);
				created = true;
				break;
			}
		}

		if (!created)
			createNewRow(value);
	}
	else
		createNewRow(value);

	updateAllRows();
}

void ItemHandler::clearAllItems()
{
	for (auto& row : m_itemRows)
	{
		_ASSERT(row);
		if (!row)
			continue;
		mge::destroyWidget(std::move(row));
	}
	m_itemRows.clear();
}

void ItemHandler::addItemBar(std::shared_ptr<MgeSizer> contentPanelSizer)
{
	m_parentSizer = contentPanelSizer;
	m_itemsAndSumSizer = mge::createSizer(SizerType::VERTICAL);
	contentPanelSizer->addWidget(m_itemsAndSumSizer);

	{ // ITEMS TOP MENU
		std::string exePath = mgeCore::getExecutablePath();

		auto topItemMenuSizer = mge::createSizer(SizerType::HORIZONTAL);
		topItemMenuSizer->setMaxSize(ISize(MAX_SIZE, 80));
		topItemMenuSizer->setMinSize(ISize(1, 80));
		m_itemsAndSumSizer->addWidget(topItemMenuSizer);

		auto budgetText = mge::createTextFrame(FPoint(), ISize(1, 1), L"Položky:", 35);
		budgetText->setMinSize(ISize(20, 10));
		budgetText->setPadding(10, 10);
		budgetText->setColor(WHITE_COLOR);
		budgetText->setBorder(BorderSide::Top, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
		topItemMenuSizer->addWidget(budgetText);

		auto addButtonItemInvisBorder = mge::createFrame(FPoint(), ISize(1, 1));
		addButtonItemInvisBorder->setColor(255, 255, 255);
		addButtonItemInvisBorder->setMinSize(ISize(100, 80));
		addButtonItemInvisBorder->setMaxSize(ISize(100, 80));
		addButtonItemInvisBorder->setBorder(BorderSide::Top, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
		topItemMenuSizer->addWidget(addButtonItemInvisBorder);

		MgeImage addItemButImage = MgeImage::loadImageFromDefaultFolder("plus_button_s", GraphicItemLayer::GUI_LAYER);
		auto budgetAddItemButton = mge::createButton(FPoint(), std::move(addItemButImage));
		budgetAddItemButton->setAlignment(GuiAlign::MiddleLeft);
		budgetAddItemButton->setDefaultButtonColor(DEF_GRAY_COLOR);
		budgetAddItemButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
		budgetAddItemButton->setOnLMBClick([this]() { createAddItemWindow(); });
		addButtonItemInvisBorder->addWidget(budgetAddItemButton);

		MgeImage refItemButImage = MgeImage::loadImageFromDefaultFolder("ref_button_s", GraphicItemLayer::GUI_LAYER);
		auto refItemButton = mge::createButton(FPoint(), std::move(refItemButImage));
		refItemButton->setAlignment(GuiAlign::MiddleRight);
		refItemButton->setDefaultButtonColor(DEF_GRAY_COLOR);
		refItemButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
		addButtonItemInvisBorder->addWidget(refItemButton);

		auto emptyBorder = mge::createFrame(FPoint(), ISize(1, 1));
		emptyBorder->setMinSize(ISize(10, 1));
		emptyBorder->setMaxSize(ISize(10, 80));
		emptyBorder->setColor(255, 255, 255);
		topItemMenuSizer->addWidget(emptyBorder);
	}

	auto itemsPanel = mge::createFrame(FPoint(0, 0), ISize(1, 1));
	itemsPanel->setColor(WHITE_COLOR);
	itemsPanel->setBorder(BorderSide::Bottom | BorderSide::Top, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
	m_itemSizer = mge::createSizer(SizerType::VERTICAL);
	itemsPanel->addWidget(m_itemSizer);
	m_itemsAndSumSizer->addWidget(itemsPanel);

	auto sumText = mge::createTextFrame(FPoint(0, 0), ISize(1, 1), "");
	auto id2 = sumText->getId();
	sumText->setColor(WHITE_COLOR);
	sumText->addTextLine(SUMA_TEXT.data() + std::string("0,-"), SUMA_TEXT_FONT_SIZE);
	sumText->setPadding(10, 10);
	sumText->setMinSize(ISize(1, 80));
	sumText->setMaxSize(ISize(MAX_SIZE, 80));

	std::string versionText = "Mge v" + mgeVersion::getVersion() + " | " + "Mjs v" + mjs::getVersion();
	auto mgeVersionText = mge::createTextFrame(FPoint(-5, -5), ISize(1, 1), versionText, 12);
	mgeVersionText->setAlignment(GuiAlign::BottomRight);
	mgeVersionText->setTextsAlign(GuiAlign::BottomRight);
	mgeVersionText->setTextLineColor(MgeColor(120, 120, 120));
	sumText->addWidget(mgeVersionText);

	m_sumText = sumText;
	m_itemsAndSumSizer->addWidget(sumText);
}

void ItemHandler::createAddItemWindow()
{
	auto newAddWindow = std::make_shared<AddItemWindow>();
	m_itemAddWindow = newAddWindow;
	auto winParent = std::dynamic_pointer_cast<MgeWidget>(m_parentSizer.lock()->getMasterParent());
	_ASSERT(winParent);
	if (winParent)
		winParent->addWidget(std::move(newAddWindow));
}

void ItemHandler::onAcceptCreateItemEvent(const AcceptItemNameEvent& event)
{
	_ASSERT(!event.m_itemName.empty());
	createNewItem(event.m_itemName, event.m_iconName, event.m_description);
}

void ItemHandler::onItemButtonRmbClick(uintptr_t buttonId)
{
	auto category = Filomena::getSafeListData()->getActiveCategory();
	_ASSERT(category);
	if (!category)
		return;

	const size_t itemsInRow = getMaxItemsInRow();
	for (size_t rowIndex = 0; rowIndex < m_itemRows.size(); ++rowIndex)
	{
		const auto& row = m_itemRows[rowIndex];
		_ASSERT(row);
		if (!row)
			continue;

		if (auto indexInRow_opt = row->getItemIndex(buttonId))
		{
			const size_t itemIndex = rowIndex * itemsInRow + indexInRow_opt.value(); //same order as setItemValues()
			const auto& items = category->getElements();
			_ASSERT(itemIndex < items.size());
			if (itemIndex < items.size())
				sendEvent(OpenEditWindowEvent(items[itemIndex]));
			return;
		}
	}
	_ASSERT(false); //clicked button is not in any row
}

void ItemHandler::setItemValues(const std::shared_ptr<BudgetElement>& category)
{
	_ASSERT(category);
	if (!category)
		return;	

	size_t actualItemIndex = 0;
	size_t actualRowIndex = 0;
	size_t itemsInRow = getMaxItemsInRow();

	auto getActualRow = [&]() -> std::shared_ptr<ItemRow>
		{
			if (actualRowIndex < m_itemRows.size())
				return m_itemRows[actualRowIndex];
			return nullptr;
		};

	auto actualRow = getActualRow();
	if (!actualRow)
		return;

	const auto& allItems = category->getElements();
	for (const auto& item : allItems)
	{
		_ASSERT(item);
		if (!item)
			continue;

		if (actualItemIndex % itemsInRow == 0 && actualItemIndex != 0)
		{ //next row
			++actualRowIndex;
			actualRow = getActualRow();
			if (!actualRow)
				break;

		}
		actualRow->setItemName(actualItemIndex % itemsInRow, item->getValue());
		_ASSERT(actualItemIndex < allItems.size());
		++actualItemIndex;
	}
}

std::shared_ptr<ItemRow> ItemHandler::createNewRow(const std::string& newItemName)
{
	auto newRow = std::make_shared<ItemRow>();
	newRow->setMaxItemSize(getMaxItemSize());
	newRow->setMaxSize(ISize(MAX_SIZE, static_cast<int>((double)ITEM_MIN_SIZE.height * 1.4)));
	m_itemSizer->addWidget(newRow);
	if (!newItemName.empty())
		newRow->createItemButton(newItemName);
	m_itemRows.push_back(newRow); //add first item in row
	return newRow;
}

void ItemHandler::recalculateItemsValue()
{
	auto list = Filomena::getSafeListData();
	auto category = list->getActiveCategory();
	auto sumText = m_sumText.lock();
	if (!category || !sumText)
		return;

	double totalValue = 0;
	for (const auto& item : category->getElements())
	{
		_ASSERT(item);
		if (!item)
			continue;
		double value = mgeCore::fromStringToDouble(item->getValue(), settings::ITEM_VALUE_SEPARATOR);
		totalValue += value;
	}
	sumText->clear();
	sumText->addTextLine(SUMA_TEXT.data() + mgeCore::formatNumber(totalValue, mgeCore::DecimalSeparator::Comma, 2), SUMA_TEXT_FONT_SIZE);
}

void ItemHandler::makeLayout()
{
	_ASSERT(!m_parentSizer.expired());
	if (auto parent = std::dynamic_pointer_cast<MgeWidget>(m_parentSizer.lock()->getMasterParent()))
		parent->layout();
}

size_t ItemHandler::getMaxItemsInRow() const
{
	_ASSERT(m_itemSizer);
	if (!m_itemSizer)
		return 0;

	const auto size = m_itemSizer->getSize();
	return size.width / ITEM_MIN_SIZE.width;
}

size_t ItemHandler::getMaxRow() const
{
	_ASSERT(m_itemSizer);
	if (!m_itemSizer)
		return 0;

	const auto size = m_itemSizer->getSize();
	return size.height / ITEM_MIN_SIZE.height;
}

ISize ItemHandler::getMaxItemSize() const
{
	_ASSERT(m_itemSizer);
	if (!m_itemSizer)
		return ITEM_MIN_SIZE;

	const auto size = m_itemSizer->getSize();
	int maxItemsInRow = (std::max)(1, (int)getMaxItemsInRow());
	int maxRowCount = (std::max)(1, (int)getMaxRow());
	int freeWidth = (std::max)(0, size.width - (ITEM_MIN_SIZE.width * maxItemsInRow));
	int freeHeight = (std::max)(0, size.height - (ITEM_MIN_SIZE.height * maxRowCount));

	return ISize(ITEM_MIN_SIZE.width + freeWidth / maxItemsInRow, ITEM_MIN_SIZE.height + freeHeight / maxRowCount);
}

//due to use unique_ptr on Section, we need to define destructor in cpp file to avoid incomplete type error
ItemHandler::~ItemHandler() = default;
