#include "AddWindow.h"

#include "MgeButton.h"
#include "Definitions.h"
#include "MgeTextFrame.h"
#include "Events.h"
#include "MgeNumberValidator.h"
#include "Settings.h"

constexpr MgeColor INPUT_COLOR = MgeColor(240, 240, 240);
constexpr MgeColor INPUT_UNDER_EDIT_COLOR = MgeColor(225, 232, 245);
constexpr MgeColor LABEL_COLOR = MgeColor(120, 120, 120);
constexpr unsigned char DEFAULT_ICON_ALPHA = 100;

constexpr int HEADER_HEIGHT_PXLS = 30;
constexpr int LABEL_HEIGHT_PXLS = 20;

namespace
{
	/**finishes a number typed with MgeNumberValidator: removes a trailing separator and a lone minus ("12," -> "12", "-" -> "")*/
	[[nodiscard]] std::string completeNumber(const std::string& text)
	{
		std::string completedText = text;

		if (!completedText.empty() && (completedText.back() == '.' || completedText.back() == ','))
			completedText.pop_back();

		if (completedText == "-")
			completedText.clear();

		return completedText;
	}
}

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

	auto closeButton = createImageButton("close", FPoint(-5.f, 5.f), GuiAlign::TopRight, REMOVE_MOUSE_OVER_COLOR);
	setCloseButton(closeButton);

	auto acceptButton = createImageButton("accept", FPoint(-5.f, -5.f), GuiAlign::BottomRight, ACCEPT_MOUSE_OVER_COLOR);
	acceptButton->setOnLMBClick([this]() { onAcceptClick(); });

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
			ISize(nameX - MARGIN_PXLS - fieldsX, ICON_SIZE_PXLS), DESCRIPTION_TEXT_SIZE_PXLS, GuiAlign::MiddleLeft, m_initialDescription);
		m_descriptionFrame->setPadding(5);
	}

	createLabel(FPoint(static_cast<float>(nameX), labelY), getNameLabelText());
	m_textFrame = createInputField(FPoint(static_cast<float>(nameX), fieldY), ISize(nameWidth, ICON_SIZE_PXLS),
		INPUT_TEXT_SIZE_PXLS, GuiAlign::BottomCenter, m_initialText);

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

std::shared_ptr<MgeTextFrame> AddWindow::createInputField(const FPoint& position, const ISize& size, unsigned int textSize_pxls,
	GuiAlign textAlign, const std::string& initialText_utf8)
{
	auto field = mge::createEditableTextFrame(position, size, L"", textSize_pxls, GraphicItemLayer::WINDOW_LAYER, MgeColor(), INPUT_COLOR);
	field->setDefaultNewTextSize(textSize_pxls);
	field->setUnderEditColors(INPUT_COLOR, INPUT_UNDER_EDIT_COLOR);
	if (!initialText_utf8.empty())
		field->addTextLine(initialText_utf8, textSize_pxls, MgeColor()); //same color as the typed text
	field->setTextsAlign(textAlign);
	m_windowBackground->addWidget(field);
	return field;
}

void AddWindow::setInitialValues(const std::string& text_utf8, const std::string& iconName, const std::string& description_utf8)
{
	_ASSERT(!m_textFrame); //fields are already created
	m_initialText = text_utf8;
	m_iconName = iconName;
	m_initialDescription = description_utf8;
}

mge::Button AddWindow::createImageButton(const std::string& imageName, const FPoint& position, GuiAlign alignment, const MgeColor& mouseOverColor)
{
	_ASSERT(m_windowBackground);
	if (!m_windowBackground)
		return nullptr;

	MgeImage image = MgeImage::loadImageFromDefaultFolder(imageName, GraphicItemLayer::WINDOW_LAYER);
	auto textureId = image.getTextureID();
	auto button = mge::createButton(position, std::move(image), textureId, textureId, GraphicItemLayer::WINDOW_LAYER);
	button->setMouseOverButtonColor(mouseOverColor);
	button->setDefaultButtonColor(WHITE_COLOR);
	button->setAlignment(alignment);
	m_windowBackground->addWidget(button);
	return button;
}

void AddWindow::setValueNumberValidator()
{
	_ASSERT(m_textFrame);
	if (m_textFrame)
	{
		NumberValidatorSettings validatorSettings;
		validatorSettings.m_separator = settings::ITEM_VALUE_SEPARATOR;
		validatorSettings.m_maxIntegerDigits = settings::VALUE_MAX_INTEGER_DIGITS;
		validatorSettings.m_maxDecimals = settings::VALUE_MAX_DECIMALS;
		validatorSettings.m_allowNegative = true;
		m_textFrame->setValidator(mge::createNumberValidator(validatorSettings));
	}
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
	const std::shared_ptr<MgeNumberValidator> numberValidator = m_textFrame->getValidatorAs<MgeNumberValidator>();
	const std::string text = (m_textFrame && numberValidator)
		? completeNumber(getFieldText(m_textFrame))
		: getFieldText(m_textFrame);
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

void AddItemWindow::initialize() noexcept
{
	AddWindow::initialize();
	setValueNumberValidator();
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
