#include "ListScreen.h"

#include "MgeButton.h"
#include "GlobalEvents.h"
#include "MgeSizer.h"
#include "MgeImage.h"

#include "Definitions.h"
#include "GlobalFunctions.h"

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

			auto budgetText = mge::createFrame(FPoint(0, 0), ISize(1, 1));
			budgetText->setColor(WHITE_COLOR);
			budgetText->addTextToFrame("   Polozky:", 20, GuiAlign::MiddleLeft, mgeType::Color_RGBA(0, 0, 0));
			budgetText->setBorder(BorderSide::Top, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
			topItemMenuSizer->addWidget(budgetText);

			auto addButtonItemInvisBorder = mge::createFrame(FPoint(), ISize(1, 1));
			addButtonItemInvisBorder->setColor(255, 255, 255);
			addButtonItemInvisBorder->setMinSize(ISize(100, 80));
			addButtonItemInvisBorder->setMaxSize(ISize(100, 80));
			addButtonItemInvisBorder->setBorder(BorderSide::Top, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
			topItemMenuSizer->addWidget(addButtonItemInvisBorder);

			MgeImage addItemButImage = MgeImage::loadTexture(exePath + "\\images\\plus_button_s.png", GraphicItemLayer::GUI_LAYER);
			auto budgetAddItemButton = mge::createButton(FPoint(), std::move(addItemButImage));
			budgetAddItemButton->setAlignment(GuiAlign::MiddleLeft);
			budgetAddItemButton->setDefaultButtonColor(DEF_GRAY_COLOR);
			budgetAddItemButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
			addButtonItemInvisBorder->addWidget(budgetAddItemButton);

			MgeImage refItemButImage = MgeImage::loadTexture(exePath + "\\images\\ref_button_s.png", GraphicItemLayer::GUI_LAYER);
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

		auto sumText = mge::createFrame(FPoint(0, 0), ISize(1, 1));
		auto id2 = sumText->getId();
		sumText->setColor(WHITE_COLOR);
		sumText->addTextToFrame("Suma: 9 845,- Kc", 35);
		sumText->setMinSize(ISize(1, 80));
		sumText->setMaxSize(ISize(MAX_SIZE, 80));
		itemsAndSumSizer->addWidget(sumText);
	}

	layout();
}


