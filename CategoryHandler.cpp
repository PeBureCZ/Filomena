#include "CategoryHandler.h"

#include "MgeButton.h"
#include "MgeSizer.h"
#include "Definitions.h"
#include "GlobalFunctions.h"

CategoryHandler::CategoryHandler()
	: MgeActor(FPoint())
{
	bindEvent<resizeWindowEvent>([this](const resizeWindowEvent&) { onResize(); });
}

void CategoryHandler::addCategoryButton()
{
	_ASSERT(m_categorySizer);
	if (!m_categorySizer)
		return;

	std::string exePath = mgeCore::getExecutablePath();

	MgeImage buttonImage = MgeImage::loadTexture(exePath + "\\images\\category_button.png", GraphicItemLayer::GUI_LAYER);

	auto invisFrameAroundButton = std::make_shared<MgeFrame>(FPoint(), CATEGORY_SIZE);
	invisFrameAroundButton->setMaxSize(CATEGORY_SIZE);
	invisFrameAroundButton->setMinSize(CATEGORY_SIZE);
	invisFrameAroundButton->setColor(INVISIBLE_COLOR);
	m_categorySizer->addWidget(invisFrameAroundButton);

	auto buttonPart = std::make_shared<MgeButton>(FPoint(), std::move(buttonImage));
	buttonPart->addTextToFrame("Nedefinovano", 17);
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
	auto leftBar = std::make_shared<MgeFrame>(FPoint(0, 0), ISize(1, 1));
	leftBar->setMaxSize(ISize(LEFT_BAR_WIDTH, MAX_SIZE));
	leftBar->setMinSize(ISize(LEFT_BAR_WIDTH, 1));
	leftBar->setColor(WHITE_COLOR);
	leftBar->setBorder(BorderSide::Top | BorderSide::Left | BorderSide::Right, BORDER_WIDTH_PXLS, BORDER_GRAY_COLOR);
	contentPanelSizer->addWidget(leftBar);

	m_categorySizer = std::make_shared<MgeSizer>(SizerType::VERTICAL);
	leftBar->addWidget(m_categorySizer);

	std::string exePath = mgeCore::getExecutablePath();

	MgeImage buttonAddImage = MgeImage::loadTexture(exePath + "\\images\\plus_button_s.png", GraphicItemLayer::GUI_LAYER);
	MgeImage buttonRefImage = MgeImage::loadTexture(exePath + "\\images\\ref_button_s.png", GraphicItemLayer::GUI_LAYER);
	_ASSERT(buttonAddImage.getSize() == buttonRefImage.getSize());
	auto butSize = buttonAddImage.getSize();
	auto borderSize = ISize(butSize.width + 10, butSize.height + 10);

	auto invisFrameAroundAddAndRefCategoryButton = std::make_shared<MgeFrame>(FPoint(), CATEGORY_SIZE);
	invisFrameAroundAddAndRefCategoryButton->setMaxSize(ISize(CATEGORY_SIZE.width, borderSize.height));
	invisFrameAroundAddAndRefCategoryButton->setMinSize(ISize(CATEGORY_SIZE.width, borderSize.height));
	invisFrameAroundAddAndRefCategoryButton->setColor(INVISIBLE_COLOR);
	m_categorySizer->addWidget(invisFrameAroundAddAndRefCategoryButton);

	auto butSizer = std::make_shared<MgeSizer>(SizerType::HORIZONTAL);
	invisFrameAroundAddAndRefCategoryButton->addWidget(butSizer);

	auto invisFrameAroundAddButton = std::make_shared<MgeFrame>(FPoint(), borderSize);
	invisFrameAroundAddButton->setMaxSize(borderSize);
	invisFrameAroundAddButton->setColor(0, 0, 0, 0);
	butSizer->addWidget(invisFrameAroundAddButton);
	auto addButton = std::make_shared<MgeButton>(FPoint(), std::move(buttonAddImage));
	addButton->setAlignment(GuiAlign::MiddleCenter);
	addButton->setDefaultButtonColor(DEF_GRAY_COLOR);
	addButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
	addButton->setOnLMBClick( [this]() { addCategoryButton(); });
	invisFrameAroundAddButton->addWidget(addButton);

	auto invisFrameAroundRefButton = std::make_shared<MgeFrame>(FPoint(), borderSize);
	invisFrameAroundRefButton->setMaxSize(borderSize);
	invisFrameAroundRefButton->setColor(0, 0, 0, 0);
	butSizer->addWidget(invisFrameAroundRefButton);
	auto addRefButton = std::make_shared<MgeButton>(FPoint(), std::move(buttonRefImage));
	addRefButton->setAlignment(GuiAlign::MiddleCenter);
	addRefButton->setDefaultButtonColor(DEF_GRAY_COLOR);
	addRefButton->setMouseOverButtonColor(DEF_BLUE_COLOR);
	invisFrameAroundRefButton->addWidget(addRefButton);
}

void CategoryHandler::onResize()
{

}
