#include "AddWindow.h"

#include "MgeButton.h"
#include "Definitions.h"
#include "MgeTextFrame.h"
#include "Events.h"

constexpr MgeColor INPUT_COLOR = MgeColor(240, 240, 240);
constexpr MgeColor INPUT_UNDER_EDIT_COLOR = MgeColor(225, 232, 245);
constexpr MgeColor LABEL_COLOR = MgeColor(120, 120, 120);
constexpr unsigned char DEFAULT_ICON_ALPHA = 100;

constexpr int HEADER_HEIGHT_PXLS = 30;
constexpr int LABEL_HEIGHT_PXLS = 20;

AddWindow::AddWindow(const ISize& size)
	: MgeWindow(FPoint(200, 200), size)
{
	bindEvent<KeyPressEvent>([this](const KeyPressEvent& event) { onKeyClick(event); });
}

void AddWindow::initialize() noexcept
{
	using namespace AddWindowConstants;

	auto winParent = std::dynamic_pointer_cast<MgeWidget>(getParent());
	_ASSERT(winParent);
	if (!winParent)
		return;

	auto size = getSize();
	auto renderWinSize = ML_wrapper::getGlobalMlWrapper()->getRenderWindowSize();
	setAbsolutePosition(IPoint(renderWinSize.width / 2 - size.width / 2, renderWinSize.height / 2 - size.height / 2).asFloat());

	m_windowBackground = mge::createFrame(FPoint(), ISize(size.width, size.height), GraphicItemLayer::WINDOW_LAYER);
	m_windowBackground->setColor(255, 255, 255);
	m_windowBackground->setBorder(BorderSide::All, 2, MgeColor(200, 200, 200));
	addWidget(m_windowBackground);

	auto blockFrame = mge::createFrame(FPoint(), ISize(size.width, HEADER_HEIGHT_PXLS), GraphicItemLayer::WINDOW_LAYER);
	m_windowBackground->addWidget(blockFrame);

	auto headerTextFrame = mge::createTextFrame(FPoint(5, 5), ISize(1, 1), getHeaderText(), 20, GraphicItemLayer::WINDOW_LAYER, MgeColor(240, 240, 240));
	m_windowBackground->addWidget(headerTextFrame);

	auto closeButton = mge::createButton(FPoint(-5.f, 5.f), ISize(20, 20), GraphicItemLayer::WINDOW_LAYER);
	closeButton->setAlignment(GuiAlign::TopRight);
	closeButton->setButtonTextColors(MgeColor(255, 50, 50), DEF_BLUE_COLOR);
	closeButton->setButtonText("X", 10, GuiAlign::MiddleCenter);
	m_windowBackground->addWidget(closeButton);
	setCloseButton(closeButton);

	MgeImage acceptImg = MgeImage::loadImageFromDefaultFolder("accept", GraphicItemLayer::WINDOW_LAYER);
	auto textureId = acceptImg.getTextureID();
	auto acceptButton = mge::createButton(FPoint(-5.f, -5.f), std::move(acceptImg), textureId, textureId, GraphicItemLayer::WINDOW_LAYER);
	acceptButton->setOnLMBClick([this]() { onAcceptClick(); });
	acceptButton->setMouseOverButtonColor(MgeColor(200, 255, 200));
	acceptButton->setDefaultButtonColor(MgeColor(255, 255, 255));
	acceptButton->setAlignment(GuiAlign::BottomRight);
	m_windowBackground->addWidget(acceptButton);

	const float labelY = static_cast<float>(HEADER_HEIGHT_PXLS + MARGIN_PXLS);
	const float fieldY = labelY + LABEL_HEIGHT_PXLS;
	const int fieldsX = MARGIN_PXLS + ICON_SIZE_PXLS + MARGIN_PXLS;
	const int nameWidth = (hasDescription()) ? ITEM_VALUE_WIDTH_PXLS : size.width - fieldsX - MARGIN_PXLS;
	const int nameX = size.width - MARGIN_PXLS - nameWidth;

	createLabel(FPoint(static_cast<float>(MARGIN_PXLS), labelY), L"Ikona");
	createIconButton(FPoint(static_cast<float>(MARGIN_PXLS), fieldY));

	if (hasDescription())
	{
		createLabel(FPoint(static_cast<float>(fieldsX), labelY), L"Popis");
		m_descriptionFrame = createInputField(FPoint(static_cast<float>(fieldsX), fieldY),
			ISize(nameX - MARGIN_PXLS - fieldsX, ICON_SIZE_PXLS), DESCRIPTION_TEXT_SIZE_PXLS, GuiAlign::MiddleLeft);
		m_descriptionFrame->setPadding(5);
	}

	createLabel(FPoint(static_cast<float>(nameX), labelY), getNameLabelText());
	m_textFrame = createInputField(FPoint(static_cast<float>(nameX), fieldY), ISize(nameWidth, ICON_SIZE_PXLS),
		INPUT_TEXT_SIZE_PXLS, GuiAlign::BottomCenter);

	m_textFrame->requestFocus(); //user can type immediately (no extra click needed)

	layout();
}

std::wstring AddWindow::getNameLabelText() const
{
	return L"N\u00e1zev"; //only czech localization is supported for now
}

void AddWindow::createLabel(const FPoint& position, const std::wstring& text)
{
	auto label = mge::createTextFrame(position, ISize(1, 1), text, AddWindowConstants::LABEL_TEXT_SIZE_PXLS,
		GraphicItemLayer::WINDOW_LAYER, LABEL_COLOR);
	m_windowBackground->addWidget(label);
}

void AddWindow::createIconButton(const FPoint& position)
{
	const bool isDefaultIcon = m_iconName.empty();
	MgeImage iconImg = MgeImage::loadImageFromDefaultFolder((isDefaultIcon) ? DEFAULT_ICON_NAME : m_iconName, GraphicItemLayer::WINDOW_LAYER);
	_ASSERT(iconImg.getSize() == ISize(AddWindowConstants::ICON_SIZE_PXLS, AddWindowConstants::ICON_SIZE_PXLS));
	m_iconButton = mge::createButton(position, std::move(iconImg), TextureId(), TextureId(), GraphicItemLayer::WINDOW_LAYER);

	MgeColor defaultColor = DEF_GRAY_COLOR;
	MgeColor mouseOverColor = DEF_BLUE_COLOR;
	if (isDefaultIcon)
		defaultColor.a = mouseOverColor.a = DEFAULT_ICON_ALPHA;
	m_iconButton->setDefaultButtonColor(defaultColor);
	m_iconButton->setMouseOverButtonColor(mouseOverColor);
	//todo: icon selection - only the default icon exists now
	m_windowBackground->addWidget(m_iconButton);
}

std::shared_ptr<MgeTextFrame> AddWindow::createInputField(const FPoint& position, const ISize& size, unsigned int textSize_pxls, GuiAlign textAlign)
{
	auto field = mge::createEditableTextFrame(position, size, L"", textSize_pxls, GraphicItemLayer::WINDOW_LAYER, MgeColor(), INPUT_COLOR);
	field->setDefaultNewTextSize(textSize_pxls);
	field->setUnderEditColors(INPUT_COLOR, INPUT_UNDER_EDIT_COLOR);
	field->setTextsAlign(textAlign);
	m_windowBackground->addWidget(field);
	return field;
}

void AddWindow::clearFieldTexts()
{
	if (m_descriptionFrame)
		m_descriptionFrame->clear();

	if (!m_textFrame)
		return;
	m_textFrame->clear();
	m_textFrame->requestFocus(); //focus is lost when the accept button is clicked
}

void AddWindow::onAcceptClick()
{
	const std::string text = getFieldText(m_textFrame);
	if (text.empty())
	{
		clearFieldTexts();
		return;
	}
	onAccept(text, m_iconName, getFieldText(m_descriptionFrame));
}

void AddWindow::onKeyClick(const KeyPressEvent& event)
{
	if (event.m_key == MgeKeys::MgeKey::Enter)
		onAcceptClick();
}

std::string AddWindow::getFieldText(const std::shared_ptr<MgeTextFrame>& textFrame)
{
	if (!textFrame)
		return {};

	std::string text;
	for (const auto& textLine : textFrame->getTextLines()) 
		text += textLine.getText();
	return text;
}

void AddSectionWindow::onAccept(const std::string& text, const std::string& iconName, const std::string& /*description - not yet*/)
{
	sendEvent(AcceptSectionNameEvent{ text, iconName });
}

std::wstring AddSectionWindow::getHeaderText() const
{
	return L"P\u0159idat sekci";
}

void AddCategoryWindow::onAccept(const std::string& text, const std::string& iconName, const std::string& /*description - not yet*/)
{
	sendEvent(AcceptCategoryNameEvent{ text, iconName });
}

std::wstring AddCategoryWindow::getHeaderText() const
{
	return L"P\u0159idat kategorii";
}

AddItemWindow::AddItemWindow(const ISize& size)
	: AddWindow(size)
{
}

void AddItemWindow::onAccept(const std::string& text, const std::string& iconName, const std::string& description)
{
	sendEvent(AcceptItemNameEvent{ text, iconName, description });
	clearFieldTexts(); //window stays open for the next item
}

std::wstring AddItemWindow::getHeaderText() const
{
	return L"P\u0159idat polo\u017eku";
}

std::wstring AddItemWindow::getNameLabelText() const
{
	return L"Hodnota";
}
