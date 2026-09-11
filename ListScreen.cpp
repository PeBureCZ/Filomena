#include "ListScreen.h"

#include "MgeButton.h"
#include "GlobalEvents.h"
#include "MgeSizer.h"
#include "MgeImage.h"

#include "GlobalFunctions.h"

constexpr int MAX_SIZE = 7680;
constexpr ISize SECTION_BUTTON_SIZE(150, 45);
constexpr int SECTION_BUTTON_MARGIN = 4;
constexpr ISize SECTION_SIZE(SECTION_BUTTON_SIZE.width + 2 * SECTION_BUTTON_MARGIN, SECTION_BUTTON_SIZE.height + 2 * SECTION_BUTTON_MARGIN);
constexpr int TOP_BAR_HEIGHT = 70;

constexpr ISize CATEGORY_BUTTON_SIZE(230, 78);
constexpr int CATEGORY_BUTTON_MARGIN = 10;
constexpr ISize CATEGORY_SIZE(CATEGORY_BUTTON_SIZE.width + 2 * CATEGORY_BUTTON_MARGIN, CATEGORY_BUTTON_SIZE.height + 2 * CATEGORY_BUTTON_MARGIN);

constexpr unsigned int BORDER_WIDTH_PXLS = 2;

constexpr mgeType::Color_RGBA WHITE_COLOR = mgeType::Color_RGBA(255, 255, 255);
constexpr mgeType::Color_RGBA DEF_GRAY_COLOR = mgeType::Color_RGBA(245, 245, 245);
constexpr mgeType::Color_RGBA BORDER_GRAY_COLOR = mgeType::Color_RGBA(220, 220, 220);
constexpr mgeType::Color_RGBA DEF_BLUE_COLOR = mgeType::Color_RGBA(65, 107, 178); //45, 87, 158
constexpr mgeType::Color_RGBA BLACK_COLOR = mgeType::Color_RGBA(0, 0, 0);
constexpr mgeType::Color_RGBA INVISIBLE_COLOR = mgeType::Color_RGBA(0, 0, 0, 0);

void ListScreen::initialize() noexcept
{
	std::string exePath = mgeCore::getExecutablePath();

	constexpr int SECTION_BAR_HEIGHT = 50;

	auto mainScreenSizer = std::make_shared<MgeSizer>(SizerType::VERTICAL);
	addWidget(mainScreenSizer);

	{ //TOP BAR
		auto topListBar = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
		mainScreenSizer->addWidget(topListBar);
		topListBar->setMinSize(ISize(1, TOP_BAR_HEIGHT));
		topListBar->setMaxSize(ISize(MAX_SIZE, TOP_BAR_HEIGHT));
		topListBar->setColor(WHITE_COLOR);

		auto topListSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
		topListBar->addWidget(topListSizer);

		auto listNameLabel = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
		listNameLabel->setColor(WHITE_COLOR);
		listNameLabel->addTextToFrame("2026", 40);
		topListSizer->addWidget(listNameLabel);

		auto sectionButtonInvisBorder = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
		sectionButtonInvisBorder->setColor(0,0,0,0);
		sectionButtonInvisBorder->setMinSize(ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
		sectionButtonInvisBorder->setMaxSize(ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
		MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\plus_button.png", GraphicItemLayer::GUI_LAYER);
		auto addSectionButton = std::make_shared<MgeButton>(FPoint(), std::move(buttonImage));
		addSectionButton->setColor(0,0,255);
		addSectionButton->setDefaultButtonColor(DEF_GRAY_COLOR);
		addSectionButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
		addSectionButton->setAlignment(WidgetAlignment::Center);
		topListSizer->addWidget(sectionButtonInvisBorder);
		sectionButtonInvisBorder->addWidget(addSectionButton);

		auto referenceButtonInvisBorder = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
		referenceButtonInvisBorder->setColor(0, 0, 0, 0);
		referenceButtonInvisBorder->setMinSize(ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
		referenceButtonInvisBorder->setMaxSize(ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
		MgeImage buttonReferenceImage = MgeImage::loadTexture(exePath + "\\images\\ref_button.png", GraphicItemLayer::GUI_LAYER);
		auto addReferenceButton = std::make_shared<MgeButton>(FPoint(), std::move(buttonReferenceImage));
		addReferenceButton->setColor(0, 252, 0);
		addReferenceButton->setDefaultButtonColor(DEF_GRAY_COLOR);
		addReferenceButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
		addReferenceButton->setAlignment(WidgetAlignment::Center);
		topListSizer->addWidget(referenceButtonInvisBorder);
		referenceButtonInvisBorder->addWidget(addReferenceButton);

		auto emptyBorder = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
		emptyBorder->setMinSize(ISize(10, 1));
		emptyBorder->setMaxSize(ISize(10, 80));
		emptyBorder->setColor(255, 255, 255);
		topListSizer->addWidget(emptyBorder);
	}

	auto sectionBar = std::make_shared<MgeFrame>(FPoint(0.f, 1), ISize(1, 1));
	mainScreenSizer->addWidget(sectionBar);
	sectionBar->setMaxSize(ISize(MAX_SIZE, SECTION_BUTTON_SIZE.height + 2 * SECTION_BUTTON_MARGIN));
	sectionBar->setMinSize(ISize(MAX_SIZE, SECTION_BUTTON_SIZE.height + 2 * SECTION_BUTTON_MARGIN));
	sectionBar->setColor(WHITE_COLOR);

	auto contentPanelSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
	mainScreenSizer->addWidget(contentPanelSizer);

	{ //SECTIONS
		constexpr ISize SECTION_BUTTON_SIZE(1, 1);
		int actualXpos = 0;

		sectionSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
		sectionBar->addWidget(sectionSizer);

		addSectionButton("Leden");
		addSectionButton("Unor");
		addSectionButton("Brezen");
		addSectionButton("Duben");
		addSectionButton("Kveten");
		addSectionButton("Cerven");
		addSectionButton("Cervenec");
		addSectionButton("Srpen");
		addSectionButton("Zari");
		addSectionButton("Rijen");
		addSectionButton("Listopad");
		addSectionButton("Prosinec");
	}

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
			addButton->setAlignment(WidgetAlignment::Center);
			addButton->setDefaultButtonColor(DEF_GRAY_COLOR);
			addButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
			invisFrameAroundAddButton->addWidget(addButton);

			auto invisFrameAroundRefButton = std::make_shared<MgeFrame>(FPoint(), borderSize);
			invisFrameAroundRefButton->setMaxSize(borderSize);
			invisFrameAroundRefButton->setColor(0, 0, 0, 0);
			butSizer->addWidget(invisFrameAroundRefButton);
			auto budgetItemButton = std::make_shared<MgeButton>(FPoint(), std::move(buttonRefImage));
			budgetItemButton->setAlignment(WidgetAlignment::Center);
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
			budgetAddItemButton->setAlignment(WidgetAlignment::MiddleLeft);
			budgetAddItemButton->setDefaultButtonColor(DEF_GRAY_COLOR);
			budgetAddItemButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
			addButtonItemInvisBorder->addWidget(budgetAddItemButton);

			MgeImage refItemButImage = MgeImage::loadTexture(exePath + "\\images\\ref_button_s.png", GraphicItemLayer::GUI_LAYER);
			auto refItemButton = std::make_shared<MgeButton>(FPoint(), std::move(refItemButImage));
			refItemButton->setAlignment(WidgetAlignment::RightCenter);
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

void ListScreen::addSectionButton(const std::string& textOnBut)
{
	_ASSERT(sectionSizer);
	if (!sectionSizer)
		return;

	std::string exePath = mgeCore::getExecutablePath();

	auto sectionCount = sectionSizer->getChildren().size();

	MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\section_button.png", GraphicItemLayer::GUI_LAYER);

	auto invisFrameAroundButton = std::make_shared<MgeFrame>(FPoint(), SECTION_SIZE);
	invisFrameAroundButton->setMaxSize(SECTION_SIZE);
	invisFrameAroundButton->setMinSize(SECTION_SIZE);
	invisFrameAroundButton->setColor(INVISIBLE_COLOR);
	sectionSizer->addWidget(invisFrameAroundButton);

	auto buttonPart = std::make_shared<MgeButton>(FPoint(), std::move(buttonImage));
	buttonPart->addTextToFrame(textOnBut, 14);
	buttonPart->setDefaultButtonColor(DEF_GRAY_COLOR);
	buttonPart->setMouseOverButtonColor(DEF_BLUE_COLOR);
	buttonPart->setButtonTextColors(BLACK_COLOR, WHITE_COLOR);


	buttonPart->setAlignment(WidgetAlignment::Center);
	invisFrameAroundButton->addWidget(buttonPart);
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

	buttonPart->setAlignment(WidgetAlignment::Center);
	invisFrameAroundButton->addWidget(buttonPart);
}

