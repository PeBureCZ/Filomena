#include "SectionHandler.h"

#include "MgeButton.h"
#include "BasicShapes.h"
#include "MgeSizer.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "AddWindow.h"
#include "Section.h"
#include "Events.h"

constexpr bool RIGHT_ARROW_BUTTON = false;
constexpr bool LEFT_ARROW_BUTTON = true;

constexpr ISize ARROW_BUT_SIZE(55, 45);

SectionHandler::SectionHandler()
	: MgeActor(FPoint())
{
	bindEvent<ResizeWindowEvent>([this](const ResizeWindowEvent&) { onResize(); });
	bindEvent<SectionButtonClickEvent>([this](const SectionButtonClickEvent& event) { onSectionButtonClick(event.buttonId); });
	bindEvent<AcceptSectionNameEvent>([this](const AcceptSectionNameEvent& event) { onAcceptCreateSectionEvent(event.m_sectionName); });
}

void SectionHandler::addTopBar(std::shared_ptr<MgeSizer> mainScreenSizer)
{
	_ASSERT(mainScreenSizer);
	if (!mainScreenSizer)
		return;

	m_parentSizer = mainScreenSizer;

	std::string exePath = mgeCore::getExecutablePath();

	const std::string LIST_NAME_TEMP = "2026";

	auto topListBar = mge::createTextFrame(FPoint(), ISize(1, 1), "");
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
	addSectionBut->setOnLMBClick([this]() {onAddSection(); });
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

void SectionHandler::onAddSection(const std::string& name)
{
	_ASSERT(m_sectionSizer);
	if (!m_sectionSizer)
		getSectionSizer(); //initialize if not exists

	if (m_sectionAddWindow.expired())
		createSectionWindow();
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
	auto maxSectionSize = getMaxSectionSize();
	for (auto& sectionElement : m_sectionGuiElements)
	{
		if (auto but = sectionElement.button.lock())
		{
			if (auto parentFrame = std::dynamic_pointer_cast<MgeFrame>(but->getParent()))
			{
				parentFrame->setSize(maxSectionSize);
				parentFrame->setMaxSize(maxSectionSize);
			}
		}
	}

	updateAllSectionButtons();
}

void SectionHandler::createArrowButtonsIfNeeded()
{
	if (!m_leftArrowBackground)
		createArrowButton(LEFT_ARROW_BUTTON);

	if (!m_rightArrowBackground)
		createArrowButton(RIGHT_ARROW_BUTTON);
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

		arrowBackground = mge::createFrame(FPoint(), ARROW_BUT_SIZE);
		arrowBackground->setMaxSize(ARROW_BUT_SIZE);
		arrowBackground->setMinSize(ARROW_BUT_SIZE);
		arrowBackground->setColor(INVISIBLE_COLOR);
		ISize imgSize = buttonImage.getSize();
		_ASSERT(ARROW_BUT_SIZE == ISize(imgSize.width + 10, imgSize.height));

		constexpr size_t firstIndex = 0;

		if (leftArrow)
			m_sectionSizer->addWidget(arrowBackground, firstIndex);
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

		if (leftArrow)
			arrowBut->setOnLMBClick([this]() {onLeftArrowClick(); });
		else
			arrowBut->setOnLMBClick([this]() {onRightArrowClick(); });

		arrowBackground->addWidget(arrowBut);
	}
}

void SectionHandler::createSectionWindow()
{
	auto newAddWindow = std::make_shared<AddSectionWindow>();
	m_sectionAddWindow = newAddWindow;
	auto winParent = std::dynamic_pointer_cast<MgeWidget>(m_parentSizer.lock()->getMasterParent());
	_ASSERT(winParent);
	if (winParent)
		winParent->addWidget(std::move(newAddWindow));
}

void SectionHandler::createSectionButton(const std::string& name)
{
	const size_t maxCount = getMaxSectionCount();
	if (maxCount == 0 || maxCount == m_sectionGuiElements.size())
	{
		createArrowButtonsIfNeeded();
		return;
	}

	std::string exePath = mgeCore::getExecutablePath();

	auto maxSectionSize = getMaxSectionSize();

	auto invisFrameAroundButton = mge::createFrame(FPoint(), ISize(1, 1));
	invisFrameAroundButton->setMaxSize(maxSectionSize);
	invisFrameAroundButton->setMinSize(SECTION_SIZE);
	invisFrameAroundButton->setColor(INVISIBLE_COLOR);

	MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\section_button.png", GraphicItemLayer::GUI_LAYER);
	auto buttonPart = mge::createButton(FPoint(), std::move(buttonImage));

	buttonPart->setButtonText(name, 14, GuiAlign::MiddleCenter);
	buttonPart->setDefaultButtonColor(DEF_GRAY_COLOR);
	buttonPart->setMouseOverButtonColor(DEF_BLUE_COLOR);
	buttonPart->setButtonTextColors(BLACK_COLOR, WHITE_COLOR);

	auto buttonClickLambda = [this, name, buttonId = buttonPart->getId()]()
		{ sendEvent(SectionButtonClickEvent(buttonId)); };

	buttonPart->setOnLMBClick(std::move(buttonClickLambda));
	buttonPart->setAlignment(GuiAlign::MiddleCenter);

	m_sectionGuiElements.emplace_back(buttonPart, invisFrameAroundButton);
	invisFrameAroundButton->addWidget(buttonPart);

	m_sectionSizer->addWidget(invisFrameAroundButton);
}

void SectionHandler::createNewSection(const std::string& name)
{
	m_sections.emplace_back(std::make_unique<Section>(name));
}

void SectionHandler::makeLayout()
{
	_ASSERT(!m_parentSizer.expired());
	if (auto parent = std::dynamic_pointer_cast<MgeWidget>(m_parentSizer.lock()->getMasterParent()))
		parent->layout();
}

void SectionHandler::updateAllSectionButtons()
{
	_ASSERT(m_sections.size() >= m_sectionGuiElements.size());
	_ASSERT(m_firstVisibleSectionIndex < m_sections.size());
	if (m_sections.size() < m_sectionGuiElements.size() || m_firstVisibleSectionIndex >= m_sections.size())
		return;

	size_t maxCount = getMaxSectionCount();
	if (maxCount > m_sectionGuiElements.size() && m_sectionGuiElements.size() < m_sections.size())
	{
		if (m_rightArrowBackground)
			mge::destroyActor(std::move(m_rightArrowBackground));
		while (m_sectionGuiElements.size() < maxCount && m_sectionGuiElements.size() < m_sections.size())
			createSectionButton("");
	}
	else if (maxCount < m_sectionGuiElements.size())
	{
		while (m_sectionGuiElements.size() > maxCount)
		{
			if (auto sectionElement = m_sectionGuiElements.back().buttonParentBorder.lock())
				mge::destroyActor(std::move(sectionElement));
			m_sectionGuiElements.pop_back();
		}
	}

	if (maxCount == m_sectionGuiElements.size())
		createArrowButtonsIfNeeded();

	size_t buttonIndex = 0;

	for (size_t sectionIndex = m_firstVisibleSectionIndex; sectionIndex < m_sections.size()
		&& buttonIndex < m_sectionGuiElements.size(); ++sectionIndex, ++buttonIndex)
	{
		const auto& section = m_sections[sectionIndex];

		if (auto but = m_sectionGuiElements[buttonIndex].button.lock())
			but->setButtonText(section->getName());
	}

	makeLayout();
}

void SectionHandler::onRightArrowClick()
{
	_ASSERT(m_sections.size() > 0);
	size_t maxCount = getMaxSectionCount();
	if (m_sections.size() > 0 && m_firstVisibleSectionIndex + maxCount < m_sections.size())
	{
		++m_firstVisibleSectionIndex;
		updateAllSectionButtons();
	}
}

void SectionHandler::onLeftArrowClick()
{
	_ASSERT(m_sections.size() > 0);
	if (m_sections.size() > 0 && m_firstVisibleSectionIndex > 0)
	{
		--m_firstVisibleSectionIndex;
		updateAllSectionButtons();
	}
}

void SectionHandler::onSectionButtonClick(uintptr_t buttonId)
{
	for (auto& sectionElement : m_sectionGuiElements)
	{
		if (auto but = sectionElement.button.lock())
		{
			if (but->getId() == buttonId)
			{
				//not yet
				break;
			}
		}
	}
}

void SectionHandler::onAcceptCreateSectionEvent(const std::string& newSectionName)
{
	_ASSERT(newSectionName.size() > 0);

	if (!m_sectionAddWindow.expired())
	{
		m_sectionAddWindow.lock()->closeWindow();
		m_sectionAddWindow.reset(); //close window
	}
	createNewSection(newSectionName);
	createSectionButton(newSectionName);
	makeLayout();
}

ISize SectionHandler::getMaxSectionSize() const
{
	_ASSERT(m_sectionSizer);
	if (!m_sectionSizer)
		return SECTION_SIZE;

	static_assert(SECTION_SIZE.width > 0);

	const auto size = m_sectionSizer->getSize();
	const int availableWidth = size.width - 2 * ARROW_BUT_SIZE.width;
	const size_t maxCount = getMaxSectionCount();
	if (maxCount == 0)
		return SECTION_SIZE;
	const int usedWidth = (int)maxCount * SECTION_SIZE.width + 2 * ARROW_BUT_SIZE.width;
	const int freeWidth = (std::max)(0, size.width - usedWidth);

	return ISize(SECTION_SIZE.width + freeWidth / (int)maxCount, SECTION_SIZE.height);
}

size_t SectionHandler::getMaxSectionCount() const
{
	_ASSERT(m_sectionSizer);
	if (!m_sectionSizer)
		return 0;

	static_assert(SECTION_SIZE.width > 0);

	const auto size = m_sectionSizer->getSize();
	const int availableWidth = size.width - 2 * ARROW_BUT_SIZE.width;
	return (std::max)(1, availableWidth / SECTION_SIZE.width);
}

//due to use unique_ptr on Section, we need to define destructor in cpp file to avoid incomplete type error
SectionHandler::~SectionHandler() = default;
