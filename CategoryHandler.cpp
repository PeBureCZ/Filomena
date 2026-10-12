#include "CategoryHandler.h"

#include "MgeButton.h"
#include "MgeSizer.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "BudgetElement.h"
#include "AddWindow.h"
#include "Events.h"

constexpr ISize CATEGORY_BUT_SIZE = ISize(230, 78);
constexpr int CATEGORY_MENU_HEIGHT = 36 + 10; //36 == img size, 10 == invis border size

CategoryHandler::CategoryHandler()
	: MgeActor(FPoint())
{
	bindEvent<ResizeWindowEvent>([this](const ResizeWindowEvent&) { onResize(); });
	bindEvent<AcceptCategoryNameEvent>([this](const AcceptCategoryNameEvent& event) { onAcceptCreateCategoryEvent(event.m_categoryName); });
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
	invisFrameAroundAddButton->setColor(0, 0, 0, 0);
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
	invisFrameAroundRefButton->setColor(0, 0, 0, 0);
	butSizer->addWidget(invisFrameAroundRefButton);
	auto addRefButton = mge::createButton(FPoint(), std::move(buttonRefImage));
	addRefButton->setAlignment(GuiAlign::MiddleCenter);
	addRefButton->setDefaultButtonColor(DEF_GRAY_COLOR);
	addRefButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
	invisFrameAroundRefButton->addWidget(addRefButton);

	//ARROW UP BUT
	auto invisFrameAroundArrowUpButton = mge::createFrame(FPoint(), borderSize);
	invisFrameAroundArrowUpButton->setMaxSize(borderSize);
	invisFrameAroundArrowUpButton->setColor(0, 0, 0, 0);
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
	invisFrameAroundArrowDownButton->setColor(0, 0, 0, 0);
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
	if (m_categories.size() == 0)
		return;

	_ASSERT(m_categories.size() >= m_categoryGuiElements.size());
	_ASSERT(m_firstVisibleCategoryIndex < m_categories.size());
	if (m_categories.size() < m_categoryGuiElements.size() || m_firstVisibleCategoryIndex >= m_categories.size())
		return;

	size_t maxCount = getMaxCategoryCount();
	if (maxCount > m_categoryGuiElements.size() && m_categoryGuiElements.size() < m_categories.size())
	{
		_ASSERT(m_arrowDownBut);
		if (m_arrowDownBut)
			m_arrowDownBut->setIsVisible(false);
		while (m_categoryGuiElements.size() < maxCount && m_categoryGuiElements.size() < m_categories.size())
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

	size_t buttonIndex = 0;

	auto maxCategoryElementSize = getMaxCategorySize();
	for (size_t categoryIndex = m_firstVisibleCategoryIndex; categoryIndex < m_categories.size()
		&& buttonIndex < m_categoryGuiElements.size(); ++categoryIndex, ++buttonIndex)
	{
		const auto& section = m_categories[categoryIndex];

		if (auto but = m_categoryGuiElements[buttonIndex].button.lock())
		{
			but->setMaxSize(maxCategoryElementSize);
			but->setButtonText(section->getName());
		}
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

void CategoryHandler::createNewCategory(const std::string& name)
{
	m_categories.emplace_back(std::make_unique<BudgetElement>(name));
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

void CategoryHandler::onAcceptCreateCategoryEvent(const std::string& newCategoryName)
{
	_ASSERT(newCategoryName.size() > 0);
	if (!m_categoryAddWindow.expired())
	{
		m_categoryAddWindow.lock()->closeWindow();
		m_categoryAddWindow.reset(); //close window
	}
	createNewCategory(newCategoryName);
	createCategoryButton(newCategoryName);
	makeLayout();
}

void CategoryHandler::onUpArrowClick()
{
	_ASSERT(m_categories.size() > 0);
	if (m_categories.size() > 0 && m_firstVisibleCategoryIndex > 0)
	{
		--m_firstVisibleCategoryIndex;
		updateAllCategoryButtons();
	}
}

void CategoryHandler::onDownArrowClick()
{
	_ASSERT(m_categories.size() > 0);
	size_t maxCount = getMaxCategoryCount();
	if (m_categories.size() > 0 && m_firstVisibleCategoryIndex + maxCount < m_categories.size())
	{
		++m_firstVisibleCategoryIndex;
		updateAllCategoryButtons();
	}
}

//due to use unique_ptr on Section, we need to define destructor in cpp file to avoid incomplete type error
CategoryHandler::~CategoryHandler() = default;
