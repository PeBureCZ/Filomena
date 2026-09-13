#include "ListScreen.h"

#include "MgeButton.h"
#include "GlobalEvents.h"
#include "MgeSizer.h"
#include "MgeImage.h"

#include "Definitions.h"
#include "GlobalFunctions.h"

void ListScreen::initialize() noexcept
{
	constexpr int SECTION_BAR_HEIGHT = 50;

	auto mainScreenSizer = std::make_shared<MgeSizer>(SizerType::VERTICAL);
	addWidget(mainScreenSizer);

	m_sections.addTopBar(mainScreenSizer);

	auto sectionBar = std::make_shared<MgeFrame>(FPoint(0.f, 1), ISize(1, 1));
	mainScreenSizer->addWidget(sectionBar);
	sectionBar->setMaxSize(ISize(MAX_SIZE, SECTION_BUTTON_SIZE.height + 2 * SECTION_BUTTON_MARGIN));
	sectionBar->setMinSize(ISize(MAX_SIZE, SECTION_BUTTON_SIZE.height + 2 * SECTION_BUTTON_MARGIN));
	sectionBar->setColor(WHITE_COLOR);

	auto contentPanelSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
	mainScreenSizer->addWidget(contentPanelSizer);

	m_categories.addLeftCategoryBar(contentPanelSizer);

	std::string exePath = mgeCore::getExecutablePath();

	{ //ITEMS SECTION
		itemsAndSumSizer = std::make_shared<MgeSizer>(SizerType::VERTICAL);
		contentPanelSizer->addWidget(itemsAndSumSizer);

		{ // ITEMS TOP MENU
			auto topItemMenuSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
			topItemMenuSizer->setMaxSize(ISize(MAX_SIZE, 80));
			itemsAndSumSizer->addWidget(topItemMenuSizer);

			auto budgetText = std::make_shared<MgeFrame>(FPoint(0, 0), ISize(1, 1));
			budgetText->setColor(255, 255, 255);
			budgetText->addTextToFrame("   Polozky:", 20, GuiAlign::MiddleLeft, mgeType::Color_RGBA(0, 0, 0));
			budgetText->setBorder(BorderSide::Top, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
			topItemMenuSizer->addWidget(budgetText);

			auto addButtonItemInvisBorder = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
			addButtonItemInvisBorder->setColor(255, 255, 255);
			addButtonItemInvisBorder->setMinSize(ISize(100, 80));
			addButtonItemInvisBorder->setMaxSize(ISize(100, 80));
			addButtonItemInvisBorder->setBorder(BorderSide::Top, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
			topItemMenuSizer->addWidget(addButtonItemInvisBorder);

			MgeImage addItemButImage = MgeImage::loadTexture(exePath + "\\images\\plus_button_s.png", GraphicItemLayer::GUI_LAYER);
			auto budgetAddItemButton = std::make_shared<MgeButton>(FPoint(), std::move(addItemButImage));
			budgetAddItemButton->setAlignment(GuiAlign::MiddleLeft);
			budgetAddItemButton->setDefaultButtonColor(DEF_GRAY_COLOR);
			budgetAddItemButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
			addButtonItemInvisBorder->addWidget(budgetAddItemButton);

			MgeImage refItemButImage = MgeImage::loadTexture(exePath + "\\images\\ref_button_s.png", GraphicItemLayer::GUI_LAYER);
			auto refItemButton = std::make_shared<MgeButton>(FPoint(), std::move(refItemButImage));
			refItemButton->setAlignment(GuiAlign::MiddleRight);
			refItemButton->setDefaultButtonColor(DEF_GRAY_COLOR);
			refItemButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
			addButtonItemInvisBorder->addWidget(refItemButton);

			auto emptyBorder = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
			emptyBorder->setMinSize(ISize(10, 1));
			emptyBorder->setMaxSize(ISize(10, 80));
			emptyBorder->setColor(255,255,255);
			topItemMenuSizer->addWidget(emptyBorder);

			layout();
		}

		auto itemsPanel = std::make_shared<MgeFrame>(FPoint(0, 0), ISize(1, 1));
		itemsPanel->setColor(WHITE_COLOR);
		itemsPanel->setBorder(BorderSide::Bottom | BorderSide::Top, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
		itemsAndSumSizer->addWidget(itemsPanel);

		auto sumText = std::make_shared<MgeFrame>(FPoint(0, 0), ISize(1, 1));
		auto id2 = sumText->getId();
		sumText->setColor(WHITE_COLOR);
		sumText->addTextToFrame("Suma: 9 845,- Kc", 35);
		sumText->setMinSize(ISize(1, 80));
		sumText->setMaxSize(ISize(MAX_SIZE, 80));
		itemsAndSumSizer->addWidget(sumText);
	}

	layout();
}


