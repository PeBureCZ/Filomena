#include "CategoryHandler.h"

#include "MgeButton.h"
#include "MgeSizer.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "BudgetElement.h"
#include "AddWindow.h"
#include "ItemHandler.h"
#include "Events.h"

constexpr ISize CATEGORY_BUT_SIZE = ISize(230, 78);
constexpr int CATEGORY_MENU_HEIGHT = 36 + 10; //36 == img size, 10 == invis border size

CategoryHandler::CategoryHandler()
	: MgeActor(FPoint())
{
	bindEvent<ResizeWindowEvent>([this](const ResizeWindowEvent&) { onResize(); });
	bindEvent<AcceptCategoryNameEvent>([this](const AcceptCategoryNameEvent& event) { onAcceptCreateCategoryEvent(event.m_categoryName, event.m_iconName); }); 
	bindEvent<CategoryButtonClickEvent>([this](const CategoryButtonClickEvent& event) { onCategoryButtonLmbClick(event.buttonId); });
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

	MgeImage buttonImage = MgeImage::loadImageFromDefaultFolder("category_button", GraphicItemLayer::GUI_LAYER); 
	_ASSERT(CATEGORY_BUT_SIZE.width == buttonImage.getSize().width && CATEGORY_BUT_SIZE.height == buttonImage.getSize().height);

	auto maxCategoryElementSize = getMaxCategorySize();

	auto invisFrameAroundButton = mge::createFrame(FPoint(), ISize(1,1));
	invisFrameAroundButton->setMinSize(CATEGORY_SIZE);
	invisFrameAroundButton->setMaxSize(maxCategoryElementSize);
	invisFrameAroundButton->setColor(INVIS_COLOR);
	m_categorySizer->addWidget(invisFrameAroundButton);

	auto buttonPart = mge::createButton(FPoint(), std::move(buttonImage));

	buttonPart->setButtonText(name, 17, GuiAlign::MiddleCenter);
	buttonPart->setDefaultButtonColor(DEF_GRAY_COLOR);
	buttonPart->setMouseOverButtonColor(DEF_BLUE_COLOR);
	buttonPart->setButtonTextColors(BLACK_COLOR, WHITE_COLOR);

	auto buttonClickLambda = [this, name, buttonId = buttonPart->getId()]()
		{ sendEvent(CategoryButtonClickEvent(buttonId)); };
	buttonPart->setOnLMBClick(std::move(buttonClickLambda));
	buttonPart->setOnRMBClick([this, buttonId = buttonPart->getId()]() { onCategoryButtonRmbClick(buttonId); });

	buttonPart->setAlignment(GuiAlign::MiddleCenter);
	m_categoryGuiElements.emplace_back(buttonPart, invisFrameAroundButton);
	invisFrameAroundButton->addWidget(buttonPart);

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

	MgeImage buttonAddImage = MgeImage::loadImageFromDefaultFolder("plus_button_s", GraphicItemLayer::GUI_LAYER);
	MgeImage buttonRefImage = MgeImage::loadImageFromDefaultFolder("ref_button_s", GraphicItemLayer::GUI_LAYER);
	MgeImage arrowUpButImage = MgeImage::loadImageFromDefaultFolder("arrow_u", GraphicItemLayer::GUI_LAYER);
	MgeImage arrowDownButImage = MgeImage::loadImageFromDefaultFolder("arrow_d", GraphicItemLayer::GUI_LAYER);
	_ASSERT(buttonAddImage.getSize() == buttonRefImage.getSize() && buttonRefImage.getSize() == arrowUpButImage.getSize()
		&& buttonRefImage.getSize() == arrowDownButImage.getSize());
	auto butSize = buttonAddImage.getSize();
	auto borderSize = ISize(butSize.width + 10, butSize.height + 10);
	_ASSERT(borderSize.height == CATEGORY_MENU_HEIGHT);

	auto invisFrameAroundCategoryMenu = mge::createFrame(FPoint(), CATEGORY_SIZE);
	invisFrameAroundCategoryMenu->setMaxSize(ISize(CATEGORY_SIZE.width, CATEGORY_MENU_HEIGHT));
	invisFrameAroundCategoryMenu->setMinSize(ISize(CATEGORY_SIZE.width, CATEGORY_MENU_HEIGHT));
	invisFrameAroundCategoryMenu->setColor(INVIS_COLOR);
	m_categorySizer->addWidget(invisFrameAroundCategoryMenu);

	auto butSizer = mge::createSizer(SizerType::HORIZONTAL);
	invisFrameAroundCategoryMenu->addWidget(butSizer);

	//ADD BUT
	auto invisFrameAroundAddButton = mge::createFrame(FPoint(), borderSize);
	invisFrameAroundAddButton->setMaxSize(borderSize);
	invisFrameAroundAddButton->setColor(INVIS_COLOR);
	butSizer->addWidget(invisFrameAroundAddButton);
	auto addButton = mge::createButton(FPoint(), std::move(buttonAddImage));
	addButton->setAlignment(GuiAlign::MiddleCenter);
	addButton->setDefaultButtonColor(DEF_GRAY_COLOR);
	addButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
	addButton->setOnLMBClick( [this]() { createCategoryWindow(); });
	invisFrameAroundAddButton->addWidget(addButton);

	//REFERENCE BUT
	auto invisFrameAroundRefButton = mge::createFrame(FPoint(), borderSize);
	invisFrameAroundRefButton->setMaxSize(borderSize);
	invisFrameAroundRefButton->setColor(INVIS_COLOR);
	butSizer->addWidget(invisFrameAroundRefButton);
	auto addRefButton = mge::createButton(FPoint(), std::move(buttonRefImage));
	addRefButton->setAlignment(GuiAlign::MiddleCenter);
	addRefButton->setDefaultButtonColor(DEF_GRAY_COLOR);
	addRefButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
	invisFrameAroundRefButton->addWidget(addRefButton);

	//ARROW UP BUT
	auto invisFrameAroundArrowUpButton = mge::createFrame(FPoint(), borderSize);
	invisFrameAroundArrowUpButton->setMaxSize(borderSize);
	invisFrameAroundArrowUpButton->setColor(INVIS_COLOR);
	butSizer->addWidget(invisFrameAroundArrowUpButton);
	m_arrowUpBut = mge::createButton(FPoint(), std::move(arrowUpButImage));
	m_arrowUpBut->setAlignment(GuiAlign::MiddleCenter);
	m_arrowUpBut->setDefaultButtonColor(DEF_GRAY_COLOR);
	m_arrowUpBut->setMouseOverButtonColor(DEF_BLUE_COLOR);
	m_arrowUpBut->setIsVisible(false);
	m_arrowUpBut->setOnLMBClick([this]() {onUpArrowClick(); });
	invisFrameAroundArrowUpButton->addWidget(m_arrowUpBut);

	//ARROW DOWN BUT
	auto invisFrameAroundArrowDownButton = mge::createFrame(FPoint(), borderSize);
	invisFrameAroundArrowDownButton->setMaxSize(borderSize);
	invisFrameAroundArrowDownButton->setColor(INVIS_COLOR);
	butSizer->addWidget(invisFrameAroundArrowDownButton);
	m_arrowDownBut = mge::createButton(FPoint(), std::move(arrowDownButImage));
	m_arrowDownBut->setAlignment(GuiAlign::MiddleCenter);
	m_arrowDownBut->setDefaultButtonColor(DEF_GRAY_COLOR);
	m_arrowDownBut->setMouseOverButtonColor(DEF_BLUE_COLOR);
	m_arrowDownBut->setIsVisible(false);
	m_arrowDownBut->setOnLMBClick([this]() {onDownArrowClick(); });
	invisFrameAroundArrowDownButton->addWidget(m_arrowDownBut);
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
				but->setButtonText(section->getValue());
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
	const int availableHeight = (int)maxCount * CATEGORY_SIZE.height - CATEGORY_MENU_HEIGHT;
	const int freeHeight = (std::max)(0, availableHeight - (int)maxCount * CATEGORY_SIZE.height);

	return ISize(CATEGORY_SIZE.width, CATEGORY_SIZE.height + (freeHeight / (int)maxCount));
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

void CategoryHandler::createNewCategory(const std::string& name, const std::string& iconName)
{
	auto listData = Filomena::getSafeListData();
	_ASSERT(listData->getActiveSection());
	if (auto activeSection = listData->getActiveSection())
	{
		auto category = std::make_shared<BudgetElement>(name, BudgetElement::ElementType::Category, iconName);
		activeSection->editElements().push_back(std::move(category));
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
	auto newAddWindow = std::make_shared<AddCategoryWindow>();
	m_categoryAddWindow = newAddWindow;
	auto winParent = std::dynamic_pointer_cast<MgeWidget>(m_parentSizer.lock()->getMasterParent());
	_ASSERT(winParent);
	if (winParent)
		winParent->addWidget(std::move(newAddWindow));
}

void CategoryHandler::onAcceptCreateCategoryEvent(const std::string& newCategoryName, const std::string& iconName)
{
	_ASSERT(newCategoryName.size() > 0);
	if (!m_categoryAddWindow.expired())
	{
		m_categoryAddWindow.lock()->closeWindow();
		m_categoryAddWindow.reset(); //close window
	}

	auto listData = Filomena::getSafeListData();
	_ASSERT(listData->getActiveSection());
	if (auto activeSection = listData->getActiveSection())
	{
		createNewCategory(newCategoryName, iconName);
		createCategoryButton(newCategoryName);
		makeLayout();
	}
}

void CategoryHandler::onCategoryButtonLmbClick(uintptr_t buttonId)
{
	size_t actualButtonIndex = 0;
	for (auto& categoryElement : m_categoryGuiElements)
	{
		if (auto but = categoryElement.button.lock())
		{
			if (but->getId() != buttonId)
			{
				++actualButtonIndex;
				continue;
			}

			if (auto previousButton = m_activeCategoryButton.lock())
			{
				previousButton->setColor(DEF_GRAY_COLOR);
				previousButton->setDefaultButtonColor(DEF_GRAY_COLOR);
			}
			but->setColor(DEF_BLUE_COLOR);
			but->setDefaultButtonColor(DEF_BLUE_COLOR);
			m_activeCategoryButton = but;
			auto list = Filomena::getSafeListData();
			size_t sectionIndex = m_firstVisibleCategoryIndex + actualButtonIndex;
			list->setActiveCategory(sectionIndex);
			sendEvent(UpdateItemsEvent());
			break;
		}
		_ASSERT(false); //wrong behavior
		++actualButtonIndex;
	}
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
	auto list = Filomena::getSafeListData();

	//button color
	auto activeSection = list->getActiveSection();
	if (!activeSection)
		return;

	auto activeCategoryIndex_opt = activeSection->getActiveElementIndex();

	if (!activeCategoryIndex_opt)
	{
		if (auto activeSectionButton = m_activeCategoryButton.lock())
		{
			activeSectionButton->setColor(DEF_GRAY_COLOR);
			activeSectionButton->setDefaultButtonColor(DEF_GRAY_COLOR);
		}
		m_activeCategoryButton.reset();
		return;
	}
	else if (activeCategoryIndex_opt.value() <= m_firstVisibleCategoryIndex + m_categoryGuiElements.size())
	{
		if (auto activeSectionButton = m_activeCategoryButton.lock())
		{
			activeSectionButton->setDefaultButtonColor(DEF_GRAY_COLOR);
			activeSectionButton->setColor(DEF_GRAY_COLOR);
		}
		if (activeCategoryIndex_opt.value() >= m_firstVisibleCategoryIndex
			&& activeCategoryIndex_opt.value() - m_firstVisibleCategoryIndex < m_categoryGuiElements.size())
		{
			m_activeCategoryButton = m_categoryGuiElements[activeCategoryIndex_opt.value() - m_firstVisibleCategoryIndex].button;
			_ASSERT(!m_activeCategoryButton.expired());
			if (auto actualButton = m_activeCategoryButton.lock())
			{
				actualButton->setDefaultButtonColor(DEF_BLUE_COLOR);
				actualButton->setColor(DEF_BLUE_COLOR);
			}
		}
		//else -> out of range
	}
	else if (auto activeSectionButton = m_activeCategoryButton.lock())
		m_activeCategoryButton.reset();
}

//due to use unique_ptr on Section, we need to define destructor in cpp file to avoid incomplete type error
CategoryHandler::~CategoryHandler() = default;
