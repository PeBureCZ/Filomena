#include "AddWindow.h"

#include "MgeButton.h"
#include "Definitions.h"
#include "MgeTextFrame.h"
#include "Events.h"

constexpr MgeColor INPUT_COLOR = MgeColor(240, 240, 240);
constexpr MgeColor INPUT_UNDER_EDIT_COLOR = MgeColor(225, 232, 245);

AddWindow::AddWindow(const ISize& size)
	: MgeWindow(FPoint(200, 200), size) //is defined during initialisation
{
	bindEvent<KeyPressEvent>([this](const KeyPressEvent& event) { onKeyClick(event); });
}

void AddWindow::initialize() noexcept
{
	auto winParent = std::dynamic_pointer_cast<MgeWidget>(getParent());
	_ASSERT(winParent);
	if (!winParent)
		return;

	constexpr int HEADER_HEIGHT_PXLS = 30;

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

	m_textFrame = mge::createEditableTextFrame(FPoint(5, 50), ISize(AddWindowConstants::WIN_WIDTH_PXLS - 10, 60), L"", AddWindowConstants::INPUT_TEXT_SIZE_PXLS,
		GraphicItemLayer::WINDOW_LAYER, MgeColor(), INPUT_COLOR);
	m_textFrame->setDefaultNewTextSize(AddWindowConstants::INPUT_TEXT_SIZE_PXLS);
	m_textFrame->setUnderEditColors(INPUT_COLOR, INPUT_UNDER_EDIT_COLOR);
	m_textFrame->setTextsAlign(GuiAlign::BottomCenter);
	m_windowBackground->addWidget(m_textFrame);
	m_textFrame->requestFocus(); //user can type immediately

	layout();
}

void AddWindow::clearFieldText()
{
	if (!m_textFrame)
		return;
	m_textFrame->clear();
	m_textFrame->requestFocus(); //focus is lost when the accept button is clicked
}

void AddWindow::onAcceptClick()
{
	const std::string text = getFieldText();
	if (text.empty())
	{
		clearFieldText(); //removes empty lines created by Enter
		return;
	}
	onAcceptText(text);
}

void AddWindow::onKeyClick(const KeyPressEvent& event)
{
	if (event.m_key == MgeKeys::MgeKey::Enter)
		onAcceptClick();
}

std::string AddWindow::getFieldText() const
{
	if (!m_textFrame)
		return {};

	std::string text;
	for (const auto& textLine : m_textFrame->getTextLines()) //Enter in the focused field adds a new line
		text += textLine.getText();
	return text;
}

void AddSectionWindow::onAcceptText(const std::string& text)
{
	sendEvent(AcceptSectionNameEvent{ text });
}

std::wstring AddSectionWindow::getHeaderText() const
{
	return L"Pøidat sekci";
}

void AddCategoryWindow::onAcceptText(const std::string& text)
{
	sendEvent(AcceptCategoryNameEvent{ text });
}

std::wstring AddCategoryWindow::getHeaderText() const
{
	return L"Pøidat kategorii";
}

void AddItemWindow::onAcceptText(const std::string& text)
{
	sendEvent(AcceptItemNameEvent{ text });
	clearFieldText(); //window stays open for the next item
}

std::wstring AddItemWindow::getHeaderText() const
{
	return L"Pøidat položku";
}
