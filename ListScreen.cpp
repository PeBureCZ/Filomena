#include "ListScreen.h"

#include "MgeButton.h"
#include "GlobalEvents.h"
#include "MgeSizer.h"
#include "MgeImage.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "version.h"

void ListScreen::initialize() noexcept
{
	auto mainScreenSizer = mge::createSizer(SizerType::VERTICAL);
	addWidget(mainScreenSizer);

	m_sections.addTopBar(mainScreenSizer);

	auto contentPanelSizer = mge::createSizer(SizerType::HORIZONTAL);
	mainScreenSizer->addWidget(contentPanelSizer);

	m_categories.addLeftCategoryBar(contentPanelSizer);

	{ //ITEMS SECTION
		itemsAndSumSizer = mge::createSizer(SizerType::VERTICAL);
		contentPanelSizer->addWidget(itemsAndSumSizer);

		{ // ITEMS TOP MENU
			std::string exePath = mgeCore::getExecutablePath();

			auto topItemMenuSizer = mge::createSizer(SizerType::HORIZONTAL);
			topItemMenuSizer->setMaxSize(ISize(MAX_SIZE, 80));
			topItemMenuSizer->setMinSize(ISize(1, 80));
			itemsAndSumSizer->addWidget(topItemMenuSizer);

			auto budgetText = mge::createTextFrame(FPoint(), ISize(1, 1), L"Položky:", 35);
			budgetText->setMinSize(ISize(20,10));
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
			emptyBorder->setColor(255,255,255);
			topItemMenuSizer->addWidget(emptyBorder);
		}

		auto itemsPanel = mge::createFrame(FPoint(0, 0), ISize(1, 1));
		itemsPanel->setColor(WHITE_COLOR);
		itemsPanel->setBorder(BorderSide::Bottom | BorderSide::Top, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
		itemsAndSumSizer->addWidget(itemsPanel);

		auto sumText = mge::createTextFrame(FPoint(0, 0), ISize(1, 1), "");
		auto id2 = sumText->getId();
		sumText->setColor(WHITE_COLOR);
		sumText->addTextLine("Suma: 9 845,- Kc", 35);
		sumText->setPadding(10,10);
		sumText->setMinSize(ISize(1, 80));
		sumText->setMaxSize(ISize(MAX_SIZE, 80));

		std::string version = "Mge v" + mgeVersion::getVersion();
		auto mgeVersionText = mge::createTextFrame(FPoint(-5, -5), ISize(1, 1), version, 12);
		mgeVersionText->setAlignment(GuiAlign::BottomRight);
		mgeVersionText->setTextsAlign(GuiAlign::BottomRight);
		mgeVersionText->setTextColor(MgeColor(120, 120, 120));
		sumText->addWidget(mgeVersionText);

		itemsAndSumSizer->addWidget(sumText);
	}

	layout();
}


