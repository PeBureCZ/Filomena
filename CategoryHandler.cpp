#include "CategoryHandler.h"

#include "MgeButton.h"
#include "MgeSizer.h"
#include "Definitions.h"
#include "GlobalFunctions.h"

CategoryHandler::CategoryHandler()
	: MgeActor(FPoint())
{
	bindEvent<ResizeWindowEvent>([this](const ResizeWindowEvent&) { onResize(); });
}

void CategoryHandler::addCategoryButton()
{
	_ASSERT(m_categorySizer);
	if (!m_categorySizer)
		return;

	std::string exePath = mgeCore::getExecutablePath();

	MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\category_button.png", GraphicItemLayer::GUI_LAYER);

	auto invisFrameAroundButton = mge::createFrame(FPoint(), CATEGORY_SIZE);
	invisFrameAroundButton->setMaxSize(CATEGORY_SIZE);
	invisFrameAroundButton->setMinSize(CATEGORY_SIZE);
	invisFrameAroundButton->setColor(INVIS_COLOR);
	m_categorySizer->addWidget(invisFrameAroundButton);

	auto buttonPart = mge::createButton(FPoint(), std::move(buttonImage));
	buttonPart->setButtonText("Nedefinovano", 17, GuiAlign::MiddleCenter);
	buttonPart->setDefaultButtonColor(DEF_GRAY_COLOR);
	buttonPart->setMouseOverButtonColor(DEF_BLUE_COLOR);
	buttonPart->setButtonTextColors(BLACK_COLOR, WHITE_COLOR);

	buttonPart->setAlignment(GuiAlign::MiddleCenter);
	invisFrameAroundButton->addWidget(buttonPart);

	_ASSERT(!m_parentSizer.expired());
	if (auto parent = m_parentSizer.lock())
		parent->layout();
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

	std::string exePath = mgeCore::getExecutablePath();

	MgeImage buttonAddImage = MgeImage::loadTexture(exePath + "\\images\\plus_button_s.png", GraphicItemLayer::GUI_LAYER);
	MgeImage buttonRefImage = MgeImage::loadTexture(exePath + "\\images\\ref_button_s.png", GraphicItemLayer::GUI_LAYER);
	_ASSERT(buttonAddImage.getSize() == buttonRefImage.getSize());
	auto butSize = buttonAddImage.getSize();
	auto borderSize = ISize(butSize.width + 10, butSize.height + 10);

	auto invisFrameAroundAddAndRefCategoryButton = mge::createFrame(FPoint(), CATEGORY_SIZE);
	invisFrameAroundAddAndRefCategoryButton->setMaxSize(ISize(CATEGORY_SIZE.width, borderSize.height));
	invisFrameAroundAddAndRefCategoryButton->setMinSize(ISize(CATEGORY_SIZE.width, borderSize.height));
	invisFrameAroundAddAndRefCategoryButton->setColor(INVIS_COLOR);
	m_categorySizer->addWidget(invisFrameAroundAddAndRefCategoryButton);

	auto butSizer = mge::createSizer(SizerType::HORIZONTAL);
	invisFrameAroundAddAndRefCategoryButton->addWidget(butSizer);

	auto invisFrameAroundAddButton = mge::createFrame(FPoint(), borderSize);
	invisFrameAroundAddButton->setMaxSize(borderSize);
	invisFrameAroundAddButton->setColor(0, 0, 0, 0);
	butSizer->addWidget(invisFrameAroundAddButton);
	auto addButton = mge::createButton(FPoint(), std::move(buttonAddImage));
	addButton->setAlignment(GuiAlign::MiddleCenter);
	addButton->setDefaultButtonColor(DEF_GRAY_COLOR);
	addButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
	addButton->setOnLMBClick( [this]() { addCategoryButton(); });
	invisFrameAroundAddButton->addWidget(addButton);

	auto invisFrameAroundRefButton = mge::createFrame(FPoint(), borderSize);
	invisFrameAroundRefButton->setMaxSize(borderSize);
	invisFrameAroundRefButton->setColor(0, 0, 0, 0);
	butSizer->addWidget(invisFrameAroundRefButton);
	auto addRefButton = mge::createButton(FPoint(), std::move(buttonRefImage));
	addRefButton->setAlignment(GuiAlign::MiddleCenter);
	addRefButton->setDefaultButtonColor(DEF_GRAY_COLOR);
	addRefButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
	invisFrameAroundRefButton->addWidget(addRefButton);
}

void CategoryHandler::onResize()
{

}
