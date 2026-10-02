#include "SectionHandler.h"

#include "MgeButton.h"
#include "BasicShapes.h"
#include "MgeSizer.h"
#include "MgeWindow.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"

constexpr bool RIGHT_ARROW_BUTTON = false;
constexpr bool LEFT_ARROW_BUTTON = true;

SectionHandler::SectionHandler()
	: MgeActor(FPoint())
{
	bindEvent<ResizeWindowEvent>([this](const ResizeWindowEvent&) { onResize(); });
}

void SectionHandler::addTopBar(std::shared_ptr<MgeSizer> mainScreenSizer)
{
	_ASSERT(mainScreenSizer);
	if (!mainScreenSizer)
		return;

	m_parentSizer = mainScreenSizer;

	std::string exePath = mgeCore::getExecutablePath();

	const std::string LIST_NAME_TEMP = "2026";

	auto topListBar = mge::createTextFrame(FPoint(), ISize(1, 1));
	mainScreenSizer->addWidget(topListBar);
	topListBar->setMinSize(ISize(1, TOP_BAR_HEIGHT));
	topListBar->setMaxSize(ISize(MAX_SIZE, TOP_BAR_HEIGHT));
	topListBar->setColor(WHITE_COLOR);
	topListBar->addTextLine(LIST_NAME_TEMP, 40);
	topListBar->setTextsAlign(GuiAlign::TopCenter);

	auto sectionButtonInvisBorder = mge::createFrame(FPoint(-10.f, 0.f), ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
	sectionButtonInvisBorder->setColor(0, 0, 0, 0);
	sectionButtonInvisBorder->setAlignment(GuiAlign::MiddleRight);
	MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\plus_button.png", GraphicItemLayer::GUI_LAYER);
	auto addSectionBut = mge::createButton(FPoint(), std::move(buttonImage));
	addSectionBut->setOnLMBClick([this]() {addSectionButton(); });
	addSectionBut->setDefaultButtonColor(DEF_GRAY_COLOR);
	addSectionBut->setMouseOverButtonColor(DEF_BLUE_COLOR);
	addSectionBut->setAlignment(GuiAlign::MiddleCenter);
	topListBar->addWidget(sectionButtonInvisBorder);
	sectionButtonInvisBorder->addWidget(addSectionBut);

	auto referenceButtonInvisBorder = mge::createFrame(FPoint(-80.f, 0.f), ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
	referenceButtonInvisBorder->setColor(0, 0, 0, 0);
	referenceButtonInvisBorder->setAlignment(GuiAlign::MiddleRight);
	MgeImage buttonReferenceImage = MgeImage::loadTexture(exePath + "\\images\\ref_button.png", GraphicItemLayer::GUI_LAYER);
	auto addReferenceButton = mge::createButton(FPoint(), std::move(buttonReferenceImage));
	addReferenceButton->setColor(WHITE_COLOR);
	addReferenceButton->setDefaultButtonColor(DEF_GRAY_COLOR);
	addReferenceButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
	addReferenceButton->setAlignment(GuiAlign::MiddleCenter);
	topListBar->addWidget(referenceButtonInvisBorder);
	referenceButtonInvisBorder->addWidget(addReferenceButton);

	getSectionSizer(); //initialize
}

void SectionHandler::addSectionButton()
{
	_ASSERT(m_sectionSizer);
	if (!m_sectionSizer)
		getSectionSizer(); //initialize if not exists

	std::string exePath = mgeCore::getExecutablePath();

	if (m_sectionAddWindow.expired())
		createSectionWindow();

	if (!m_leftArrowBackground)
		createArrowButton(LEFT_ARROW_BUTTON);

	if (m_rightArrowBackground)
		mge::destroyWidget(std::move(m_rightArrowBackground));

	auto invisFrameAroundButton = mge::createFrame(FPoint(), SECTION_SIZE);
	invisFrameAroundButton->setMaxSize(SECTION_SIZE);
	invisFrameAroundButton->setMinSize(SECTION_SIZE);
	invisFrameAroundButton->setColor(INVISIBLE_COLOR);
	m_sectionSizer->addWidget(invisFrameAroundButton);

	MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\section_button.png", GraphicItemLayer::GUI_LAYER);
	auto buttonPart = mge::createButton(FPoint(), std::move(buttonImage));
	buttonPart->addTextToButton("Nedefinovano", 14);
	buttonPart->setDefaultButtonColor(DEF_GRAY_COLOR);
	buttonPart->setMouseOverButtonColor(DEF_BLUE_COLOR);
	buttonPart->setButtonTextColors(BLACK_COLOR, WHITE_COLOR);
	buttonPart->setAlignment(GuiAlign::MiddleCenter);
	invisFrameAroundButton->addWidget(buttonPart);

	createArrowButton(RIGHT_ARROW_BUTTON);

	_ASSERT(!m_parentSizer.expired());
	if (auto parent = m_parentSizer.lock())
		parent->layout();
}

std::shared_ptr<MgeSizer> SectionHandler::getSectionSizer()
{
	if (!m_sectionSizer)
	{
		if (auto parent = m_parentSizer.lock())
		{
			//add empty element due to hold order in parent que
			auto emptyElementForParentSizer = mge::createFrame(FPoint(), ISize(1, 1));
			emptyElementForParentSizer->setMinSize(ISize(1, SECTION_SIZE.height));
			emptyElementForParentSizer->setMaxSize(ISize(MAX_SIZE, SECTION_SIZE.height));
			emptyElementForParentSizer->setColor(WHITE_COLOR);
			parent->addWidget(emptyElementForParentSizer);

			auto sectionSizer = mge::createSizer(SizerType::HORIZONTAL);
			m_sectionSizer = sectionSizer;
			emptyElementForParentSizer->addWidget(std::move(sectionSizer));
		}
		else
		{
			_ASSERT(false);
		}
	}
	return m_sectionSizer;
}

void SectionHandler::onResize()
{

}

void SectionHandler::createArrowButton(bool leftArrow)
{
	auto& arrowBackground = (leftArrow) ? m_leftArrowBackground : m_rightArrowBackground;

	_ASSERT(!arrowBackground); //arrow but exist
	if (!arrowBackground)
	{
		std::string path = mgeCore::getExecutablePath();
		path += (leftArrow) ? "\\images\\arrow_l.png" : "\\images\\arrow_r.png";

		MgeImage buttonImage = MgeImage::loadTexture(path, GraphicItemLayer::GUI_LAYER);
		ISize imgSize = buttonImage.getSize();

		arrowBackground = mge::createFrame(FPoint(), ISize(imgSize.width + 10, SECTION_SIZE.height));
		arrowBackground->setMaxSize(ISize(imgSize.width + 10, SECTION_SIZE.height));
		arrowBackground->setMinSize(ISize(imgSize.width + 10, SECTION_SIZE.height));
		arrowBackground->setColor(INVISIBLE_COLOR);

		if (leftArrow)
			m_sectionSizer->addWidget(arrowBackground);
		else if (auto parentOfSizer = std::dynamic_pointer_cast<MgeWidget>(m_sectionSizer->getParent()))
		{
			arrowBackground->setAlignment(GuiAlign::MiddleRight);
			parentOfSizer->addWidget(arrowBackground);
		}
		else
		{
			_ASSERT(false); //unhandled
		}

		auto arrowBut = mge::createButton(FPoint(), std::move(buttonImage));
		arrowBut->setMinSize(imgSize);
		arrowBut->setMaxSize(imgSize);
		arrowBut->setDefaultButtonColor(DEF_GRAY_COLOR);
		arrowBut->setMouseOverButtonColor(DEF_BLUE_COLOR);
		arrowBut->setAlignment((leftArrow) ? GuiAlign::MiddleRight : GuiAlign::MiddleLeft);

		arrowBackground->addWidget(arrowBut);
	}
}

void SectionHandler::createSectionWindow()
{
	_ASSERT(m_sectionAddWindow.expired() && !m_parentSizer.expired());

	if (m_parentSizer.expired())
		return;

	constexpr int HEADER_HEIGHT_PXLS = 30;
	constexpr int WIN_WIDTH_PXLS = 300;
	constexpr int WIN_height_PXLS = 180;

	auto windowBackground = mge::createFrame(FPoint(), ISize(WIN_WIDTH_PXLS, WIN_height_PXLS), GraphicItemLayer::WINDOW_LAYER);
	windowBackground->setColor(255, 255, 255);
	windowBackground->setBorder(BorderSide::All, 2, MgeColor(200,200,200));

	auto blockFrame = mge::createFrame(FPoint(), ISize(WIN_WIDTH_PXLS, HEADER_HEIGHT_PXLS), GraphicItemLayer::WINDOW_LAYER);
	blockFrame->setColor(230,230,230);
	windowBackground->addWidget(blockFrame);

	auto closeButton = mge::createButton(FPoint(-5.f, 5.f), ISize(20, 20), GraphicItemLayer::WINDOW_LAYER);
	closeButton->setAlignment(GuiAlign::TopRight);
	closeButton->setButtonTextColors(MgeColor(255, 50, 50), DEF_BLUE_COLOR);
	closeButton->addTextToButton("X", 10, GuiAlign::MiddleCenter, MgeColor(255, 50, 50));
	windowBackground->addWidget(closeButton);

	auto shape = mgeShape::Rectangle<int>(IPoint(), ISize(WIN_WIDTH_PXLS, HEADER_HEIGHT_PXLS));
	std::vector<Trigger<int>> snapCollision = { Trigger<int>(true, std::move(shape)) };

	auto sectionWindow = mge::createCustomWindow(std::move(windowBackground), std::move(snapCollision), closeButton);
	sectionWindow->setAbsolutePosition(FPoint(100, 100));
	m_sectionAddWindow = sectionWindow;

	sectionWindow->layout();

	auto winParent = std::dynamic_pointer_cast<MgeWidget>(m_parentSizer.lock()->getMasterParent());
	_ASSERT(winParent);
	if (winParent)
		winParent->addWidget(sectionWindow);
}
