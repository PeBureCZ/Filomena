#include "SectionHandler.h"

#include "StyledButton.h"
#include "BasicShapes.h"
#include "MgeSizer.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "AddWindow.h"
#include "BudgetElement.h"
#include "Events.h"
#include "ListData.h"
#include "MgeButton.h"

constexpr bool RIGHT_ARROW_BUTTON = false;
constexpr bool LEFT_ARROW_BUTTON = true;

constexpr ISize ARROW_BUT_SIZE(55, 45);
constexpr float TOP_BUTTON_EDGE_OFFSET = 10.f; //top bar buttons to the window edge
constexpr float TOP_BUTTON_SPACING = 4.f; //between the frames of exit and save (+ 2 px inside each frame)
constexpr ISize LIST_NAME_BUTTON_SIZE(550, 56); //filomena::LIST_NAME_MAX_LENGTH characters of LIST_NAME_TEXT_SIZE_PXLS
constexpr unsigned int LIST_NAME_TEXT_SIZE_PXLS = 40;

SectionHandler::SectionHandler()
	: MgeActor(FPoint())
{
	bindEvent<ResizeWindowEvent>([this](const ResizeWindowEvent&) { onResize(); });
	bindEvent<AcceptSectionNameEvent>([this](const AcceptSectionNameEvent& event) { onAcceptCreateSectionEvent(event.m_sectionName, event.m_iconName, event.m_id); });
}

void SectionHandler::addTopBar(std::shared_ptr<MgeSizer> mainScreenSizer)
{
	_ASSERT(mainScreenSizer);
	if (!mainScreenSizer)
		return;

	m_parentSizer = mainScreenSizer;

	auto topListBar = mge::createTextFrame(FPoint(), ISize(1, 1), "");
	mainScreenSizer->addWidget(topListBar);
	topListBar->setMinSize(ISize(1, TOP_BAR_HEIGHT));
	topListBar->setMaxSize(ISize(MAX_SIZE, TOP_BAR_HEIGHT));
	topListBar->setColor(WHITE_COLOR);

	//list name: looks like an input field (gray, blue when hovered), a left or right click opens RenameListWindow
	static_assert(LIST_NAME_BUTTON_SIZE.height <= TOP_BAR_HEIGHT);
	m_listNameButton = mge::createButton(FPoint(0.f, static_cast<float>(TOP_BAR_HEIGHT - LIST_NAME_BUTTON_SIZE.height) / 2.f), LIST_NAME_BUTTON_SIZE);
	m_listNameButton->setButtonColors(INPUT_COLOR, INPUT_UNDER_EDIT_COLOR, INPUT_COLOR, INPUT_COLOR, INPUT_UNDER_EDIT_COLOR);
	m_listNameButton->setAlignment(GuiAlign::TopCenter);
	//RMB == edit everywhere in the list; LMB too, the name has no other action
	m_listNameButton->setOnLMBClick([this]() { sendEvent(OpenRenameListWindowEvent()); });
	m_listNameButton->setOnRMBClick([this]() { sendEvent(OpenRenameListWindowEvent()); });
	topListBar->addWidget(m_listNameButton);
	updateListName();

	//frames around the top buttons
	auto addTopButton = [&topListBar](const std::string& imageName, float x, GuiAlign frameAlign, VoidCallback onClick)
		{
			auto button = filomena::createStyledButton(imageName);
			button->setOnLMBClick(std::move(onClick));
			const ISize buttonSize = button->getSize();
			const ISize frameSize(toPixelCenteredFrameSize(TOP_BAR_HEIGHT, buttonSize.width), toPixelCenteredFrameSize(TOP_BAR_HEIGHT, buttonSize.height));
			auto frame = filomena::createButtonFrame(button, frameSize, FPoint(x, 0.f));
			frame->setAlignment(frameAlign); //Middle* would center the odd-sized frame on x.5
			topListBar->addWidget(frame);
			return frame;
		};

	//right side: add section
	addTopButton("plus_button", -TOP_BUTTON_EDGE_OFFSET, GuiAlign::TopRight, [this]() { onAddSection(); });

	auto exitFrame = addTopButton("exit", TOP_BUTTON_EDGE_OFFSET, GuiAlign::TopLeft, [this]() { sendEvent(LeaveListRequestEvent()); });
	const float saveX = TOP_BUTTON_EDGE_OFFSET + static_cast<float>(exitFrame->getSize().width) + TOP_BUTTON_SPACING;
	addTopButton("save_button", saveX, GuiAlign::TopLeft, [this]() { sendEvent(SaveListRequestEvent()); });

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

void SectionHandler::updateListName()
{
	_ASSERT(m_listNameButton);
	if (m_listNameButton)
		m_listNameButton->setButtonText(Filomena::getSafeListData()->getName(), LIST_NAME_TEXT_SIZE_PXLS, GuiAlign::MiddleCenter);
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
		auto arrowBut = filomena::createStyledButton((leftArrow) ? "arrow_l" : "arrow_r");
		const ISize imgSize = arrowBut->getSize();
		_ASSERT(ARROW_BUT_SIZE == ISize(imgSize.width + 10, imgSize.height));
		arrowBut->setMinSize(imgSize);
		arrowBut->setMaxSize(imgSize);

		if (leftArrow)
			arrowBut->setOnLMBClick([this]() {onLeftArrowClick(); });
		else
			arrowBut->setOnLMBClick([this]() {onRightArrowClick(); });

		arrowBackground = filomena::createButtonFrame(arrowBut, ARROW_BUT_SIZE);
		arrowBut->setAlignment((leftArrow) ? GuiAlign::MiddleRight : GuiAlign::MiddleLeft); //towards the section buttons
		arrowBackground->setMaxSize(ARROW_BUT_SIZE);
		arrowBackground->setMinSize(ARROW_BUT_SIZE);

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

	auto buttonPart = filomena::createStyledButton("section_button");
	buttonPart->setButtonText(name, 14, GuiAlign::MiddleCenter);
	buttonPart->setOnLMBClick([this, buttonId = buttonPart->getId()]() { onSectionButtonClick(buttonId); });
	buttonPart->setOnRMBClick([this, buttonId = buttonPart->getId()]() { onSectionButtonRmbClick(buttonId); });

	auto invisFrameAroundButton = filomena::createButtonFrame(buttonPart, SECTION_SIZE);
	invisFrameAroundButton->setMaxSize(getMaxSectionSize());
	invisFrameAroundButton->setMinSize(SECTION_SIZE);

	m_sectionGuiElements.emplace_back(buttonPart, invisFrameAroundButton);
	m_sectionSizer->addWidget(invisFrameAroundButton);
}

void SectionHandler::createNewSection(const std::string& name, const std::string& iconName, const std::string& id)
{
	auto listData = Filomena::getSafeListData();
	listData->addSection(name, iconName);
	listData->editElements().back()->setId(id); //created by the add window (may be copied already), kept when unique
	listData->recalculateValues(); //the new section gets its total (0)
}

void SectionHandler::makeLayout()
{
	_ASSERT(!m_parentSizer.expired());
	if (auto parent = std::dynamic_pointer_cast<MgeWidget>(m_parentSizer.lock()->getMasterParent()))
		parent->layout();
}

void SectionHandler::updateAllSectionButtons()
{
	auto listDataPtr = Filomena::getSafeListData();
	BudgetElements& sections = listDataPtr->editElements();
	if (m_sectionGuiElements.size() > sections.size())
	{ //sections were removed -> all remaining sections fit without arrows
		while (m_sectionGuiElements.size() > sections.size())
		{
			if (auto sectionElement = m_sectionGuiElements.back().buttonParentBorder.lock())
				mge::destroyActor(std::move(sectionElement));
			m_sectionGuiElements.pop_back();
		}
		if (m_rightArrowBackground)
			mge::destroyActor(std::move(m_rightArrowBackground));
		if (m_leftArrowBackground)
			mge::destroyActor(std::move(m_leftArrowBackground));
		m_firstVisibleSectionIndex = 0;

		if (sections.size() == 0)
			makeLayout();
	}

	if (sections.size() == 0)
		return;

	_ASSERT(sections.size() >= m_sectionGuiElements.size());
	_ASSERT(m_firstVisibleSectionIndex < sections.size());
	if (sections.size() < m_sectionGuiElements.size() || m_firstVisibleSectionIndex >= sections.size())
		return;

	size_t maxCount = getMaxSectionCount();

	if (m_firstVisibleSectionIndex + m_sectionGuiElements.size() >= sections.size())
	{
		if (m_sectionGuiElements.size() < m_firstVisibleSectionIndex)
			m_firstVisibleSectionIndex -= (maxCount - m_sectionGuiElements.size());
		else if (m_firstVisibleSectionIndex + maxCount >= sections.size() && sections.size() > maxCount)
			m_firstVisibleSectionIndex = sections.size() - maxCount;
		else if (sections.size() <= maxCount)
			m_firstVisibleSectionIndex = 0;
	}

	if (maxCount > m_sectionGuiElements.size() && m_sectionGuiElements.size() < sections.size())
	{
		if (m_rightArrowBackground)
			mge::destroyActor(std::move(m_rightArrowBackground));
		if (m_leftArrowBackground)
			mge::destroyActor(std::move(m_leftArrowBackground));
		
		while (m_sectionGuiElements.size() < maxCount && m_sectionGuiElements.size() < sections.size())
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

	resetActiveButton();

	size_t buttonIndex = 0;
	auto maxSectionElementSize = getMaxSectionSize();
	for (size_t sectionIndex = m_firstVisibleSectionIndex; sectionIndex < sections.size()
		&& buttonIndex < m_sectionGuiElements.size(); ++sectionIndex, ++buttonIndex)
	{
		const auto& section = sections[sectionIndex];

		if (auto but = m_sectionGuiElements[buttonIndex].button.lock())
		{
			but->setButtonText(section->getDescription());
			but->setMaxSize(maxSectionElementSize);
		}
	}

	makeLayout();
}

void SectionHandler::resetActiveButton()
{
	updateActiveButton(m_sectionGuiElements, m_firstVisibleSectionIndex, Filomena::getSafeListData()->getActiveSectionIndex());
}

void SectionHandler::onRightArrowClick()
{
	auto listDataPtr = Filomena::getSafeListData();
	const BudgetElements& sections = listDataPtr->getElements();
	_ASSERT(sections.size() > 0);
	size_t maxCount = getMaxSectionCount();
	if (sections.size() > 0 && m_firstVisibleSectionIndex + maxCount < sections.size())
	{
		++m_firstVisibleSectionIndex;
		updateAllSectionButtons();
	}
}

void SectionHandler::onLeftArrowClick()
{
	auto listDataPtr = Filomena::getSafeListData();
	const BudgetElements& sections = listDataPtr->getElements();
	_ASSERT(sections.size() > 0);
	if (sections.size() > 0 && m_firstVisibleSectionIndex > 0)
	{
		--m_firstVisibleSectionIndex;
		updateAllSectionButtons();
	}
}

void SectionHandler::onSectionButtonClick(uintptr_t buttonId)
{
	auto buttonIndex_opt = findButtonIndex(m_sectionGuiElements, buttonId);
	_ASSERT(buttonIndex_opt);
	if (!buttonIndex_opt)
		return;

	Filomena::getSafeListData()->setActiveSection(m_firstVisibleSectionIndex + buttonIndex_opt.value());
	resetActiveButton();
	sendEvent(UpdateCategoriesEvent());
}

void SectionHandler::onSectionButtonRmbClick(uintptr_t buttonId)
{
	auto buttonIndex_opt = findButtonIndex(m_sectionGuiElements, buttonId);
	_ASSERT(buttonIndex_opt);
	if (!buttonIndex_opt)
		return;

	const BudgetElements& sections = Filomena::getSafeListData()->getElements();
	const size_t sectionIndex = m_firstVisibleSectionIndex + buttonIndex_opt.value();
	_ASSERT(sectionIndex < sections.size());
	if (sectionIndex < sections.size())
		sendEvent(OpenEditWindowEvent(sections[sectionIndex]));
}

void SectionHandler::onAcceptCreateSectionEvent(const std::string& newSectionName, const std::string& iconName, const std::string& id)
{
	_ASSERT(newSectionName.size() > 0);

	if (!m_sectionAddWindow.expired())
	{
		m_sectionAddWindow.lock()->closeWindow();
		m_sectionAddWindow.reset(); //close window
	}
	createNewSection(newSectionName, iconName, id);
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
	const size_t maxCount = getMaxSectionCount();
	if (maxCount == 0)
		return SECTION_SIZE;
	const int usedWidth = (int)maxCount * SECTION_SIZE.width + 2 * ARROW_BUT_SIZE.width;
	const int freeWidth = (std::max)(0, size.width - usedWidth);

	return ISize(toPixelCenteredFrameSize(SECTION_SIZE.width + freeWidth / static_cast<int>(maxCount), SECTION_BUTTON_SIZE.width), SECTION_SIZE.height);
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
