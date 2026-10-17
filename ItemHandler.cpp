#include "ItemHandler.h"

#include "MgeButton.h"
#include "BasicShapes.h"
#include "MgeSizer.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "AddWindow.h"
#include "BudgetElement.h"
#include "Events.h"
#include "version.h"

ItemHandler::ItemHandler()
	: MgeActor(FPoint())
{
	bindEvent<ResizeWindowEvent>([this](const ResizeWindowEvent&) { onResize(); });
	bindEvent<AcceptItemNameEvent>([this](const AcceptItemNameEvent& event) { onAcceptCreateItemEvent(event.m_itemName); });
}

void ItemHandler::onResize()
{
}

void ItemHandler::updateAllRows()
{
	for (auto& row : m_itemRows)
	{
		_ASSERT(row);
		if (!row)
			continue;
	}
}

void ItemHandler::createNewItem(const std::string& name)
{
	if (m_itemRows.size() > 0)
	{
		_ASSERT(false);
	}
	else
	{
		m_itemRows.push_back(std::make_shared<ItemRow>( //add row
			name)); //add first item in row
	}
	updateAllRows();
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
	m_itemsAndSumSizer->addWidget(itemsPanel);

	auto sumText = mge::createTextFrame(FPoint(0, 0), ISize(1, 1), "");
	auto id2 = sumText->getId();
	sumText->setColor(WHITE_COLOR);
	sumText->addTextLine("Suma: 9 845,- Kc", 35);
	sumText->setPadding(10, 10);
	sumText->setMinSize(ISize(1, 80));
	sumText->setMaxSize(ISize(MAX_SIZE, 80));

	std::string version = "Mge v" + mgeVersion::getVersion();
	auto mgeVersionText = mge::createTextFrame(FPoint(-5, -5), ISize(1, 1), version, 12);
	mgeVersionText->setAlignment(GuiAlign::BottomRight);
	mgeVersionText->setTextsAlign(GuiAlign::BottomRight);
	mgeVersionText->setTextColor(MgeColor(120, 120, 120));
	sumText->addWidget(mgeVersionText);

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

void ItemHandler::onAcceptCreateItemEvent(const std::string& newItemName)
{
	_ASSERT(newItemName.size() > 0);
	if (!m_itemAddWindow.expired())
	{
		m_itemAddWindow.lock()->closeWindow();
		m_itemAddWindow.reset(); //close window
	}
	createNewItem(newItemName);
}

//due to use unique_ptr on Section, we need to define destructor in cpp file to avoid incomplete type error
ItemHandler::~ItemHandler() = default;
