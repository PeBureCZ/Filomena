#include "ListScreen.h"

#include "MgeButton.h"
#include "GlobalEvents.h"
#include "MgeSizer.h"
#include "MgeImage.h"

constexpr int MAX_SIZE = 7680;

void ListScreen::initialize() noexcept
{
	constexpr int SECTION_BAR_HEIGHT = 50;

	auto mainScreenSizer = std::make_shared<MgeSizer>(SizerType::VERTICAL);
	addWidget(mainScreenSizer);

	auto topListBar = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
	constexpr int TOP_BAR_HEIGHT = 140;
	topListBar->setMinSize(ISize(1, TOP_BAR_HEIGHT));
	topListBar->setMaxSize(ISize(MAX_SIZE, TOP_BAR_HEIGHT));
	topListBar->setColor(180,180,180);
	topListBar->addTextToFrame("2026");
	mainScreenSizer->addWidget(topListBar);

	auto sectionBar = std::make_shared<MgeFrame>(FPoint(0.f, 1), ISize(1, 1));
	mainScreenSizer->addWidget(sectionBar);
	sectionBar->setMaxSize(ISize(MAX_SIZE, TOP_BAR_HEIGHT));
	sectionBar->setMinSize(ISize(MAX_SIZE, TOP_BAR_HEIGHT));
	sectionBar->setColor(140, 255, 140);

	auto screenPanel = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
	screenPanel->setColor(240, 240, 240);
	mainScreenSizer->addWidget(screenPanel);

	auto contentPanelSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
	screenPanel->addWidget(contentPanelSizer);

	{ //SECTIONS
		constexpr ISize SECTION_BUTTON_SIZE(1, 1);
		int actualXpos = 0;

		sectionSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
		sectionBar->addWidget(sectionSizer);

		addSectionButton("LedenX");
		addSectionButton("Unor");

		/*auto section1 = std::make_shared<MgeButton>(FPoint(0.f, 4.f), SECTION_BUTTON_SIZE);
		section1->addTextToFrame("Leden", 10);
		section1->setMaxSize(ISize(100, MAX_SIZE));
		sectionSizer->addWidget(section1);
		actualXpos += SECTION_BUTTON_SPACING;

		auto section2 = std::make_shared<MgeButton>(FPoint(), SECTION_BUTTON_SIZE);
		section2->addTextToFrame("Unor", 10);
		section2->setMaxSize(ISize(100, MAX_SIZE));
		sectionSizer->addWidget(section2);
		actualXpos += SECTION_BUTTON_SPACING;

		auto section3 = std::make_shared<MgeButton>(FPoint((float)actualXpos, 4.f), SECTION_BUTTON_SIZE);
		section3->addTextToFrame("Brezen", 10);
		section3->setMaxSize(ISize(100, MAX_SIZE));
		sectionSizer->addWidget(section3);*/
	}


	{ //LEFT CONTENT BAR
		constexpr int LEFT_BAR_WIDTH = 250;
		auto leftBar = std::make_shared<MgeFrame>(FPoint(0,0), ISize(1, 1));
		leftBar->setMaxSize(ISize(LEFT_BAR_WIDTH, MAX_SIZE));
		leftBar->setMinSize(ISize(LEFT_BAR_WIDTH, 1));
		leftBar->setColor(120, 120, 120);
		contentPanelSizer->addWidget(leftBar);
	}

	{ //ITEMS SECTION
		auto itemsAndSumPanel = std::make_shared<MgeFrame>(FPoint(0, 0), ISize(1, 1));
		itemsAndSumPanel->setColor(0,0,255);
		contentPanelSizer->addWidget(itemsAndSumPanel);

		itemsAndSumSizer = std::make_shared<MgeSizer>(SizerType::VERTICAL);
		itemsAndSumPanel->addWidget(itemsAndSumSizer);
		auto id1 = itemsAndSumSizer->getId();

		auto budgetText = std::make_shared<MgeFrame>(FPoint(0, 0), ISize(1, 1));
		budgetText->setColor(0, 50, 0);
		budgetText->addTextToFrame("Polozky", 20, GuiAlign::MiddleCenter, mgeType::Color_RGBA(0,0,0));
		budgetText->setMaxSize(ISize(MAX_SIZE, 80));
		budgetText->setMinSize(ISize(1, 80));
		itemsAndSumSizer->addWidget(budgetText);

		auto itemsPanel = std::make_shared<MgeFrame>(FPoint(0, 0), ISize(1, 1));
		itemsPanel->setColor(135,0,0);
		itemsAndSumSizer->addWidget(itemsPanel);

		auto budgetItemButton = std::make_shared<MgeButton>(FPoint(0, 0), ISize(200, 40));
		budgetItemButton->setAlignment(WidgetAlignment::UpRight);
		budgetItemButton->addTextToFrame("+");
		budgetText->addWidget(budgetItemButton);

		auto sumText = std::make_shared<MgeFrame>(FPoint(0, 0), ISize(1, 1));
		auto id2 = sumText->getId();
		sumText->setColor(255, 255, 255);
		sumText->addTextToFrame("Suma: 9 845,- Kc", 14);
		sumText->setMinSize(ISize(1, 80));
		sumText->setMaxSize(ISize(MAX_SIZE, 80));
		itemsAndSumSizer->addWidget(sumText);
	}

	layout();
}

static int awfaf()
{
	return 0;
}

void ListScreen::addSectionButton(std::string textOnBut)
{
	_ASSERT(sectionSizer);
	if (!sectionSizer)
		return;
	constexpr int margin = 4;
	constexpr ISize SECTION_BUTTON_SIZE(250, 133);
	constexpr ISize SECTION_SIZE(SECTION_BUTTON_SIZE.width + 2 * margin, SECTION_BUTTON_SIZE.height + 2 * margin);
	auto sectionCount = sectionSizer->getChildren().size();

	MgeImage buttonImage = MgeImage::loadTexture("D:\\VS_projects\\Filomena\\prototype\\button.png", GraphicItemLayer::GUI_LAYER);

	auto invisFrameAroundButton = std::make_shared<MgeFrame>(FPoint(), SECTION_SIZE);
	invisFrameAroundButton->setMaxSize(SECTION_SIZE);
	invisFrameAroundButton->setMinSize(SECTION_SIZE);
	sectionSizer->addWidget(invisFrameAroundButton);

	auto buttonPart = std::make_shared<MgeButton>(FPoint(), std::move(buttonImage));
	buttonPart->addTextToFrame(textOnBut, 10);
	buttonPart->setDefaultButtonColor(mgeType::Color_RGBA(255, 0, 0));
	buttonPart->setMouseOverButtonColor(mgeType::Color_RGBA(0, 0, 255));


	buttonPart->setOnCursorOver(awfaf);

	buttonPart->setAlignment(WidgetAlignment::Center);
	invisFrameAroundButton->addWidget(buttonPart);
}

