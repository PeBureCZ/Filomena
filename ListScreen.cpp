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

	std::string exePath = mgeCore::getExecutablePath();

	{ //LEFT CONTENT BAR (CATEGORY PANEL)
		constexpr int LEFT_BAR_WIDTH = 250;
		auto leftBar = std::make_shared<MgeFrame>(FPoint(0,0), ISize(1, 1));
		leftBar->setMaxSize(ISize(LEFT_BAR_WIDTH, MAX_SIZE));
		leftBar->setMinSize(ISize(LEFT_BAR_WIDTH, 1));
		leftBar->setColor(WHITE_COLOR);
		leftBar->setBorder(BorderSide::Top | BorderSide::Left | BorderSide::Right, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
		contentPanelSizer->addWidget(leftBar);

		{ //CATEGORY BUTTONS
			categorySizer = std::make_shared<MgeSizer>(SizerType::VERTICAL);
			leftBar->addWidget(categorySizer);

			MgeImage buttonAddImage = MgeImage::loadTexture(exePath + "\\images\\plus_button_s.png", GraphicItemLayer::GUI_LAYER);
			MgeImage buttonRefImage = MgeImage::loadTexture(exePath + "\\images\\ref_button_s.png", GraphicItemLayer::GUI_LAYER);
			_ASSERT(buttonAddImage.getSize() == buttonRefImage.getSize());
			auto butSize = buttonAddImage.getSize();
			auto borderSize = ISize(butSize.width + 10, butSize.height + 10);

			auto invisFrameAroundAddAndRefCategoryButton = std::make_shared<MgeFrame>(FPoint(), CATEGORY_SIZE);
			invisFrameAroundAddAndRefCategoryButton->setMaxSize(ISize(CATEGORY_SIZE.width, borderSize.height));
			invisFrameAroundAddAndRefCategoryButton->setMinSize(ISize(CATEGORY_SIZE.width, borderSize.height));
			invisFrameAroundAddAndRefCategoryButton->setColor(INVISIBLE_COLOR);
			categorySizer->addWidget(invisFrameAroundAddAndRefCategoryButton);

			auto butSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
			invisFrameAroundAddAndRefCategoryButton->addWidget(butSizer);

			auto invisFrameAroundAddButton = std::make_shared<MgeFrame>(FPoint(), borderSize);
			invisFrameAroundAddButton->setMaxSize(borderSize);
			invisFrameAroundAddButton->setColor(0, 0, 0, 0);
			butSizer->addWidget(invisFrameAroundAddButton);
			auto addButton = std::make_shared<MgeButton>(FPoint(), std::move(buttonAddImage));
			addButton->setAlignment(GuiAlign::MiddleCenter);
			addButton->setDefaultButtonColor(DEF_GRAY_COLOR);
			addButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
			invisFrameAroundAddButton->addWidget(addButton);

			auto invisFrameAroundRefButton = std::make_shared<MgeFrame>(FPoint(), borderSize);
			invisFrameAroundRefButton->setMaxSize(borderSize);
			invisFrameAroundRefButton->setColor(0, 0, 0, 0);
			butSizer->addWidget(invisFrameAroundRefButton);
			auto budgetItemButton = std::make_shared<MgeButton>(FPoint(), std::move(buttonRefImage));
			budgetItemButton->setAlignment(GuiAlign::MiddleCenter);
			budgetItemButton->setDefaultButtonColor(DEF_GRAY_COLOR);
			budgetItemButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
			invisFrameAroundRefButton->addWidget(budgetItemButton);

			addCategoryButton("JIDLO");
			addCategoryButton("AUTO");
			addCategoryButton("DROGERIE");
			addCategoryButton("SUMA");
		}
	}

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

void ListScreen::addCategoryButton(const std::string& textOnBut)
{
	_ASSERT(categorySizer);
	if (!categorySizer)
		return;

	std::string exePath = mgeCore::getExecutablePath();

	MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\category_button.png", GraphicItemLayer::GUI_LAYER);

	auto invisFrameAroundButton = std::make_shared<MgeFrame>(FPoint(), CATEGORY_SIZE);
	invisFrameAroundButton->setMaxSize(CATEGORY_SIZE);
	invisFrameAroundButton->setMinSize(CATEGORY_SIZE);
	invisFrameAroundButton->setColor(INVISIBLE_COLOR);
	categorySizer->addWidget(invisFrameAroundButton);

	auto buttonPart = std::make_shared<MgeButton>(FPoint(), std::move(buttonImage));
	buttonPart->addTextToFrame(textOnBut, 17);
	buttonPart->setDefaultButtonColor(DEF_GRAY_COLOR);
	buttonPart->setMouseOverButtonColor(DEF_BLUE_COLOR);
	buttonPart->setButtonTextColors(BLACK_COLOR, WHITE_COLOR);

	buttonPart->setAlignment(GuiAlign::MiddleCenter);
	invisFrameAroundButton->addWidget(buttonPart);
}

