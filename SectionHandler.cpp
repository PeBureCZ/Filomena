#include "SectionHandler.h"

#include "MgeButton.h"
#include "MgeSizer.h"
#include "Definitions.h"
#include "GlobalFunctions.h"

SectionHandler::SectionHandler()
	: MgeActor(FPoint())
{
	bindEvent<resizeWindowEvent>([this](const resizeWindowEvent&) { onResize(); });


}

void SectionHandler::addTopBar(std::shared_ptr<MgeSizer> mainScreenSizer)
{
	_ASSERT(mainScreenSizer);
	if (!mainScreenSizer)
		return;

	m_parentSizer = mainScreenSizer;

	std::string exePath = mgeCore::getExecutablePath();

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
	sectionButtonInvisBorder->setColor(0, 0, 0, 0);
	sectionButtonInvisBorder->setMinSize(ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
	sectionButtonInvisBorder->setMaxSize(ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
	MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\plus_button.png", GraphicItemLayer::GUI_LAYER);
	auto addSectionBut = std::make_shared<MgeButton>(FPoint(), std::move(buttonImage));
	addSectionBut->setOnLMBClick([this]() {addSectionButton(); });
	addSectionBut->setColor(0, 0, 255);
	addSectionBut->setDefaultButtonColor(DEF_GRAY_COLOR);
	addSectionBut->setMouseOverButtonColor(DEF_BLUE_COLOR);
	addSectionBut->setAlignment(GuiAlign::MiddleCenter);
	topListSizer->addWidget(sectionButtonInvisBorder);
	sectionButtonInvisBorder->addWidget(addSectionBut);

	auto referenceButtonInvisBorder = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
	referenceButtonInvisBorder->setColor(0, 0, 0, 0);
	referenceButtonInvisBorder->setMinSize(ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
	referenceButtonInvisBorder->setMaxSize(ISize(TOP_BAR_HEIGHT, TOP_BAR_HEIGHT));
	MgeImage buttonReferenceImage = MgeImage::loadTexture(exePath + "\\images\\ref_button.png", GraphicItemLayer::GUI_LAYER);
	auto addReferenceButton = std::make_shared<MgeButton>(FPoint(), std::move(buttonReferenceImage));
	addReferenceButton->setColor(0, 252, 0);
	addReferenceButton->setDefaultButtonColor(DEF_GRAY_COLOR);
	addReferenceButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
	addReferenceButton->setAlignment(GuiAlign::MiddleCenter);
	topListSizer->addWidget(referenceButtonInvisBorder);
	referenceButtonInvisBorder->addWidget(addReferenceButton);

	auto emptyBorder = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
	emptyBorder->setMinSize(ISize(10, 1));
	emptyBorder->setMaxSize(ISize(10, 80));
	emptyBorder->setColor(255, 255, 255);
	topListSizer->addWidget(emptyBorder);

	getSectionSizer(); //initialize
}

void SectionHandler::addSectionButton()
{
	_ASSERT(m_sectionSizer);
	if (!m_sectionSizer)
		getSectionSizer(); //initialize if not exists

	std::string exePath = mgeCore::getExecutablePath();

	auto sectionCount = m_sectionSizer->getChildren().size();

	MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\section_button.png", GraphicItemLayer::GUI_LAYER);

	auto invisFrameAroundButton = std::make_shared<MgeFrame>(FPoint(), SECTION_SIZE);
	invisFrameAroundButton->setMaxSize(SECTION_SIZE);
	invisFrameAroundButton->setMinSize(SECTION_SIZE);
	invisFrameAroundButton->setColor(INVISIBLE_COLOR);
	m_sectionSizer->addWidget(invisFrameAroundButton);

	auto buttonPart = std::make_shared<MgeButton>(FPoint(), std::move(buttonImage));
	buttonPart->addTextToFrame("Nedefinovano", 14);
	buttonPart->setDefaultButtonColor(DEF_GRAY_COLOR);
	buttonPart->setMouseOverButtonColor(DEF_BLUE_COLOR);
	buttonPart->setButtonTextColors(BLACK_COLOR, WHITE_COLOR);

	buttonPart->setAlignment(GuiAlign::MiddleCenter);
	invisFrameAroundButton->addWidget(buttonPart);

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
			auto emptyElementForParentSizer = std::make_shared<MgeFrame>(FPoint(), ISize(1, 1));
			emptyElementForParentSizer->setMinSize(ISize(1, 1));
			emptyElementForParentSizer->setMaxSize(ISize(MAX_SIZE, 1));
			emptyElementForParentSizer->setColor(WHITE_COLOR);
			parent->addWidget(emptyElementForParentSizer);

			m_sectionSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
			emptyElementForParentSizer->addWidget(m_sectionSizer);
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
