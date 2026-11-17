#include "CategoryHandler.h"

#include "StyledButton.h"
#include "MgeSizer.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "BudgetElement.h"
#include "AddWindow.h"
#include "ItemHandler.h"
#include "Events.h"

constexpr int CATEGORY_MENU_HEIGHT = 36 + 10; //36 == img size, 10 == invis border size

namespace
{
	//a category needs its section: no active section is a user error, not a bug
	[[nodiscard]] ShowInfoMessageEvent createNoSectionMessage()
	{
		return ShowInfoMessageEvent(L"Kategorii nelze přidat", L"Nejdřív přidejte nebo vyberte sekci.");
	}
}

CategoryHandler::CategoryHandler()
	: MgeActor(FPoint())
{
	bindEvent<ResizeWindowEvent>([this](const ResizeWindowEvent&) { onResize(); });
	bindEvent<AcceptCategoryNameEvent>([this](const AcceptCategoryNameEvent& event) { onAcceptCreateCategoryEvent(event.m_categoryName, event.m_iconName, event.m_id); }); 
	bindEvent<UpdateCategoriesEvent>([this](const UpdateCategoriesEvent&) { updateAllCategoryButtons(); });
}

void CategoryHandler::createCategoryButton(const std::string& name)
{
	_ASSERT(m_categorySizer);
	if (!m_categorySizer)
		return;

	const size_t maxCount = getMaxCategoryCount();
	if (maxCount == 0 || maxCount == m_categoryGuiElements.size())
	{
		displayArrowButtons(true);
		return;
	}

	auto buttonPart = filomena::createStyledButton("category_button");
	_ASSERT(buttonPart->getSize() == CATEGORY_BUTTON_SIZE); //image size must follow the text size + padding
	buttonPart->setButtonText(name, CATEGORY_TEXT_SIZE_PXLS, GuiAlign::MiddleCenter);
	buttonPart->setOnLMBClick([this, buttonId = buttonPart->getId()]() { onCategoryButtonLmbClick(buttonId); });
	buttonPart->setOnRMBClick([this, buttonId = buttonPart->getId()]() { onCategoryButtonRmbClick(buttonId); });

	auto invisFrameAroundButton = filomena::createButtonFrame(buttonPart, CATEGORY_SIZE);
	invisFrameAroundButton->setMinSize(CATEGORY_SIZE);
	invisFrameAroundButton->setMaxSize(getMaxCategorySize());
	m_categorySizer->addWidget(invisFrameAroundButton);
	m_categoryGuiElements.emplace_back(buttonPart, invisFrameAroundButton);

	//TEMP
	makeLayout();
}

void CategoryHandler::addLeftCategoryBar(std::shared_ptr<MgeSizer> contentPanelSizer)
{
	_ASSERT(contentPanelSizer);
	if (!contentPanelSizer)
		return;

	m_parentSizer = contentPanelSizer;

	constexpr int LEFT_BAR_WIDTH = 250;
	auto leftBar = mge::createFrame(FPoint(0, 0), ISize(1, 1));
	leftBar->setMaxSize(ISize(LEFT_BAR_WIDTH, MAX_SIZE));
	leftBar->setMinSize(ISize(LEFT_BAR_WIDTH, 1));
	leftBar->setColor(WHITE_COLOR);
	leftBar->setBorder(BorderSide::Top | BorderSide::Left | BorderSide::Right, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
	contentPanelSizer->addWidget(leftBar);

	m_categorySizer = mge::createSizer(SizerType::VERTICAL);
	leftBar->addWidget(m_categorySizer);

	auto addButton = filomena::createStyledButton("plus_button_s");
	m_arrowUpBut = filomena::createStyledButton("arrow_u");
	m_arrowDownBut = filomena::createStyledButton("arrow_d");
	_ASSERT(addButton->getSize() == m_arrowUpBut->getSize() && addButton->getSize() == m_arrowDownBut->getSize());
	auto butSize = addButton->getSize();
	auto borderSize = ISize(butSize.width + 10, butSize.height + 10);
	_ASSERT(borderSize.height == CATEGORY_MENU_HEIGHT);

	auto invisFrameAroundCategoryMenu = mge::createFrame(FPoint(), CATEGORY_SIZE, GraphicItemLayer::GUI_LAYER, INVISIBLE_COLOR);
	invisFrameAroundCategoryMenu->setMaxSize(ISize(CATEGORY_SIZE.width, CATEGORY_MENU_HEIGHT));
	invisFrameAroundCategoryMenu->setMinSize(ISize(CATEGORY_SIZE.width, CATEGORY_MENU_HEIGHT));
	m_categorySizer->addWidget(invisFrameAroundCategoryMenu);

	auto butSizer = mge::createSizer(SizerType::HORIZONTAL);
	invisFrameAroundCategoryMenu->addWidget(butSizer);

	addButton->setOnLMBClick([this]() { createCategoryWindow(); });
	m_arrowUpBut->setIsVisible(false);
	m_arrowUpBut->setOnLMBClick([this]() { onUpArrowClick(); });
	m_arrowDownBut->setIsVisible(false);
	m_arrowDownBut->setOnLMBClick([this]() { onDownArrowClick(); });

	for (const auto& menuButton : { addButton, m_arrowUpBut, m_arrowDownBut })
	{
		auto menuButtonFrame = filomena::createButtonFrame(menuButton, borderSize);
		menuButtonFrame->setMaxSize(borderSize);
		butSizer->addWidget(menuButtonFrame);
	}
}

void CategoryHandler::onResize()
{
	auto maxCategorySize = getMaxCategorySize();
	for (auto& categoryElement : m_categoryGuiElements)
	{
		if (auto but = categoryElement.button.lock())
		{
			if (auto parentFrame = std::dynamic_pointer_cast<MgeFrame>(but->getParent()))
			{
				parentFrame->setSize(maxCategorySize);
				parentFrame->setMaxSize(maxCategorySize);
			}
		}
	}

	updateAllCategoryButtons();
}

void CategoryHandler::updateAllCategoryButtons()
{
	auto listDataPtr = Filomena::getSafeListData();
	auto activeSection = listDataPtr->getActiveSection();

	PtrBudgetElement activeCategory = listDataPtr->getActiveCategory();
	static PtrBudgetElement lastCategory = nullptr;
	if (!lastCategory || activeCategory != lastCategory)
		sendEvent(UpdateItemsEvent());
	lastCategory = activeCategory;

	if (activeSection && activeSection->getElements().size() != 0)
	{
		const BudgetElements& categories = activeSection->getElements();

		if (categories.size() < m_categoryGuiElements.size())
		{ //may happen during click on another c

			while (m_categoryGuiElements.size() > categories.size() && m_categoryGuiElements.size() != 0)
			{
				mge::destroyWidget(m_categoryGuiElements.back().buttonParentBorder.lock());
				m_categoryGuiElements.pop_back();
			}
		}

		if (m_firstVisibleCategoryIndex + m_categoryGuiElements.size() > categories.size())
			m_firstVisibleCategoryIndex = categories.size() - m_categoryGuiElements.size(); //categories were removed

		_ASSERT(m_firstVisibleCategoryIndex < categories.size());
		if (categories.size() < m_categoryGuiElements.size() || m_firstVisibleCategoryIndex >= categories.size())
			return;

		size_t maxCount = getMaxCategoryCount();
		if (maxCount > m_categoryGuiElements.size() && m_categoryGuiElements.size() < categories.size())
		{
			_ASSERT(m_arrowDownBut);
			if (m_arrowDownBut)
				m_arrowDownBut->setIsVisible(false);
			while (m_categoryGuiElements.size() < maxCount && m_categoryGuiElements.size() < categories.size())
				createCategoryButton("");
		}
		else if (maxCount < m_categoryGuiElements.size())
		{
			while (m_categoryGuiElements.size() > maxCount)
			{
				if (auto sectionElement = m_categoryGuiElements.back().buttonParentBorder.lock())
					mge::destroyActor(std::move(sectionElement));
				m_categoryGuiElements.pop_back();
			}
		}

		if (maxCount == m_categoryGuiElements.size())
			displayArrowButtons(true);
		else if (m_categoryGuiElements.size() < maxCount && m_arrowUpBut && m_arrowUpBut->getIsVisible())
			displayArrowButtons(false);

		resetActiveButton();

		size_t buttonIndex = 0;

		auto maxCategoryElementSize = getMaxCategorySize();
		for (size_t categoryIndex = m_firstVisibleCategoryIndex; categoryIndex < categories.size()
			&& buttonIndex < m_categoryGuiElements.size(); ++categoryIndex, ++buttonIndex)
		{
			const auto& section = categories[categoryIndex];

			if (auto but = m_categoryGuiElements[buttonIndex].button.lock())
			{
				but->setMaxSize(maxCategoryElementSize);
				but->setButtonText(section->getDescription());
			}
		}
	}
	else
	{
		for (auto& gui : m_categoryGuiElements)
			mge::destroyWidget(gui.buttonParentBorder.lock());
		m_categoryGuiElements.clear();
	}

	makeLayout();
}

void CategoryHandler::makeLayout()
{
	_ASSERT(!m_parentSizer.expired());
	if (auto parent = std::dynamic_pointer_cast<MgeWidget>(m_parentSizer.lock()->getMasterParent()))
		parent->layout();
}

ISize CategoryHandler::getMaxCategorySize() const
{
	_ASSERT(m_categorySizer);
	if (!m_categorySizer)
		return CATEGORY_SIZE;

#ifdef _DEBUG
	auto child = std::dynamic_pointer_cast<MgeWidget>(m_categorySizer->getChildren()[0]);
	if (child)
		_ASSERT(CATEGORY_MENU_HEIGHT == child->getSize().height);
#endif

	static_assert(CATEGORY_SIZE.height > 0);

	const auto size = m_categorySizer->getSize();
	const size_t maxCount = getMaxCategoryCount();
	if (maxCount == 0)
		return CATEGORY_SIZE;
	//the space left under the menu is split equally -> every button sits centered in an equally high frame
	const int availableHeight = size.height - CATEGORY_MENU_HEIGHT;
	const int freeHeight = (std::max)(0, availableHeight - static_cast<int>(maxCount) * CATEGORY_SIZE.height);

	return ISize(CATEGORY_SIZE.width, toPixelCenteredFrameSize(CATEGORY_SIZE.height + freeHeight / static_cast<int>(maxCount), CATEGORY_BUTTON_SIZE.height));
}

size_t CategoryHandler::getMaxCategoryCount() const
{
	_ASSERT(m_categorySizer);
	if (!m_categorySizer)
		return 0;

	static_assert(CATEGORY_SIZE.height > 0);

	const auto size = m_categorySizer->getSize();
	return (std::max)(0, (size.height - CATEGORY_MENU_HEIGHT) / CATEGORY_SIZE.height);
}

void CategoryHandler::createNewCategory(const std::string& name, const std::string& iconName, const std::string& id)
{
	auto listData = Filomena::getSafeListData();
	if (auto activeSection = listData->getActiveSection())
	{
		auto category = std::make_shared<BudgetElement>(name, BudgetElement::ElementType::Category, iconName);
		category->setId(id); //created by the add window (may be copied already), kept when unique
		activeSection->editElements().push_back(std::move(category));
		listData->recalculateValues(); //the new category gets its total (0)
	}
}

void CategoryHandler::displayArrowButtons(bool visible)
{
	if (m_arrowUpBut)
		m_arrowUpBut->setIsVisible(visible);
	if (m_arrowDownBut)
		m_arrowDownBut->setIsVisible(visible);
}

void CategoryHandler::createCategoryWindow()
{
	if (!Filomena::getSafeListData()->getActiveSection())
	{
		sendEvent(createNoSectionMessage());
		return;
	}

	auto newAddWindow = std::make_shared<AddCategoryWindow>();
	m_categoryAddWindow = newAddWindow;
	auto winParent = std::dynamic_pointer_cast<MgeWidget>(m_parentSizer.lock()->getMasterParent());
	_ASSERT(winParent);
	if (winParent)
		winParent->addWidget(std::move(newAddWindow));
}

void CategoryHandler::onAcceptCreateCategoryEvent(const std::string& newCategoryName, const std::string& iconName, const std::string& id)
{
	_ASSERT(newCategoryName.size() > 0);
	if (!m_categoryAddWindow.expired())
	{
		m_categoryAddWindow.lock()->closeWindow();
		m_categoryAddWindow.reset(); //close window
	}

	//the section may have been deleted while the add window was open
	if (!Filomena::getSafeListData()->getActiveSection())
	{
		sendEvent(createNoSectionMessage());
		return;
	}

	createNewCategory(newCategoryName, iconName, id);
	createCategoryButton(newCategoryName);
	makeLayout();
}

void CategoryHandler::onCategoryButtonLmbClick(uintptr_t buttonId)
{
	auto buttonIndex_opt = findButtonIndex(m_categoryGuiElements, buttonId);
	_ASSERT(buttonIndex_opt);
	if (!buttonIndex_opt)
		return;

	Filomena::getSafeListData()->setActiveCategory(m_firstVisibleCategoryIndex + buttonIndex_opt.value());
	resetActiveButton();
	sendEvent(UpdateItemsEvent());
}

void CategoryHandler::onCategoryButtonRmbClick(uintptr_t buttonId)
{
	auto buttonIndex_opt = findButtonIndex(m_categoryGuiElements, buttonId);
	auto activeSection = Filomena::getSafeListData()->getActiveSection();
	_ASSERT(buttonIndex_opt && activeSection);
	if (!buttonIndex_opt || !activeSection)
		return;

	const BudgetElements& categories = activeSection->getElements();
	const size_t categoryIndex = m_firstVisibleCategoryIndex + buttonIndex_opt.value();
	_ASSERT(categoryIndex < categories.size());
	if (categoryIndex < categories.size())
		sendEvent(OpenEditWindowEvent(categories[categoryIndex]));
}

void CategoryHandler::onUpArrowClick()
{
	auto listData = Filomena::getSafeListData();
	auto activeSection = listData->getActiveSection();
	if (!activeSection)
		return;

	_ASSERT(activeSection->size() > 0);
	if (activeSection->size() > 0 && m_firstVisibleCategoryIndex > 0)
	{
		--m_firstVisibleCategoryIndex;
		updateAllCategoryButtons();
	}
}

void CategoryHandler::onDownArrowClick()
{
	auto listData = Filomena::getSafeListData();
	auto activeSection = listData->getActiveSection();
	if (!activeSection)
		return;

	_ASSERT(activeSection->size() > 0);
	size_t maxCount = getMaxCategoryCount();
	if (activeSection->size() > 0 && m_firstVisibleCategoryIndex + maxCount < activeSection->size())
	{
		++m_firstVisibleCategoryIndex;
		updateAllCategoryButtons();
	}
}

void CategoryHandler::resetActiveButton()
{
	auto activeSection = Filomena::getSafeListData()->getActiveSection();
	updateActiveButton(m_categoryGuiElements, m_firstVisibleCategoryIndex,
		(activeSection) ? activeSection->getActiveElementIndex() : std::nullopt);
}

//due to use unique_ptr on Section, we need to define destructor in cpp file to avoid incomplete type error
CategoryHandler::~CategoryHandler() = default;
