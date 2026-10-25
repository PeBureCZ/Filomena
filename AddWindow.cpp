#include "addWindow.h"

#include "MgeButton.h"
#include "Definitions.h"
#include "MgeTextFrame.h"
#include "Events.h"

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

	auto shape = mgeShape::Rectangle<int>(IPoint(), ISize(size.width, HEADER_HEIGHT_PXLS));
	std::vector<Trigger<int>> snapCollision = { Trigger<int>(true, std::move(shape)) };
}

void AddWindow::setValueText(const std::string& value)
{
	if (m_textFrame && m_textFrame->editTextLines().size() > 0)
		m_textFrame->editTextLines()[0].setText(value);
}

void AddWindow::onTextKeyEntered(const std::string& utf8Char)
{
	if (m_textFrame)
	{
		auto& textLines = m_textFrame->editTextLines();
		if (textLines.size() == 0)
			m_textFrame->addTextLine(utf8Char, m_textFrame->getDefaultNewTextSize());
		else
			textLines.front().appendText(utf8Char);
	}
}

std::string AddWindow::getFiledText()
{
	if (!m_textFrame)
		return {};
	const auto& textLines = m_textFrame->getTextLines();
	_ASSERT(textLines.size() >= 0);
	if (textLines.size() == 0)
		return {};
	return textLines.front().getText();
}

void AddWindow::onKeyClick(const KeyPressEvent& event)
{
	if (event.m_key == MgeKeys::MgeKey::Enter)
		onAcceptClick();
}

AddSectionWindow::AddSectionWindow(const ISize& size)
{
	bindEvent<TextKeyEnteredEvent>([this](const TextKeyEnteredEvent& event) { onTextKeyEntered(event.m_textAsUtf8); });
}

void AddSectionWindow::onAcceptClick()
{
	const std::string name = getFiledText();
	_ASSERT(name.size() > 0); //not solved yet
	if (name.size() > 0)
		sendEvent(AcceptSectionNameEvent{ name });
}

void AddSectionWindow::initialize() noexcept
{
	AddWindow::initialize();
	if (m_windowBackground)
	{
		auto headerTextFrame = mge::createTextFrame(FPoint(5, 5), ISize(1, 1), L"Pøidat sekci", 20, GraphicItemLayer::WINDOW_LAYER, MgeColor(240, 240, 240));
		m_windowBackground->addWidget(headerTextFrame);

		constexpr unsigned int DEFAULT_TEXT_SIZE = 38;
		m_textFrame = mge::createTextFrame(FPoint(5, 50), ISize(AddWindowConstants::WIN_WIDTH_PXLS - 10, 60), L"", DEFAULT_TEXT_SIZE, GraphicItemLayer::WINDOW_LAYER, MgeColor(), MgeColor(240,240,240));
		m_textFrame->setDefaultNewTextSize(DEFAULT_TEXT_SIZE);
		m_textFrame->setTextsAlign(GuiAlign::BottomCenter);
		m_windowBackground->addWidget(m_textFrame);
	}
	layout();
}

AddCategoryWindow::AddCategoryWindow(const ISize& size)
{
	bindEvent<TextKeyEnteredEvent>([this](const TextKeyEnteredEvent& event) { onTextKeyEntered(event.m_textAsUtf8); });
}

void AddCategoryWindow::onAcceptClick()
{
	const std::string name = getFiledText();
	_ASSERT(name.size() > 0); //not solved yet
	if (name.size() > 0)
		sendEvent(AcceptCategoryNameEvent{ name });
}

void AddCategoryWindow::initialize() noexcept
{
	AddWindow::initialize();
	if (m_windowBackground)
	{
		auto headerTextFrame = mge::createTextFrame(FPoint(5, 5), ISize(1, 1), L"Pøidat kategorii", 20, GraphicItemLayer::WINDOW_LAYER, MgeColor(240, 240, 240));
		m_windowBackground->addWidget(headerTextFrame);

		constexpr unsigned int DEFAULT_TEXT_SIZE = 38;
		m_textFrame = mge::createTextFrame(FPoint(5, 50), ISize(AddWindowConstants::WIN_WIDTH_PXLS - 10, 60), L"", DEFAULT_TEXT_SIZE, GraphicItemLayer::WINDOW_LAYER, MgeColor(), MgeColor(240, 240, 240));
		m_textFrame->setDefaultNewTextSize(DEFAULT_TEXT_SIZE);
		m_textFrame->setTextsAlign(GuiAlign::BottomCenter);
		m_windowBackground->addWidget(m_textFrame);
	}
	layout();
}

AddItemWindow::AddItemWindow(const ISize& size)
{
	bindEvent<TextKeyEnteredEvent>([this](const TextKeyEnteredEvent& event) { onTextKeyEntered(event.m_textAsUtf8); });
}

void AddItemWindow::onAcceptClick()
{
	std::string name = getFiledText();
	_ASSERT(name.size() > 0); //not solved yet
	if (name.size() > 0)
	{
		if (name[0] == '\r') //todo: can contain 'enter' or other chars now -> use validator instead of hard remove
			name = name.substr(1, name.size());
		sendEvent(AcceptItemNameEvent{ name });
	}
	setValueText("");
}

void AddItemWindow::initialize() noexcept
{
	AddWindow::initialize();
	if (m_windowBackground)
	{
		auto headerTextFrame = mge::createTextFrame(FPoint(5, 5), ISize(1, 1), L"Pøidat položku", 20, GraphicItemLayer::WINDOW_LAYER, MgeColor(240, 240, 240));
		m_windowBackground->addWidget(headerTextFrame);

		constexpr unsigned int DEFAULT_TEXT_SIZE = 38;
		m_textFrame = mge::createTextFrame(FPoint(5, 50), ISize(AddWindowConstants::WIN_WIDTH_PXLS - 10, 60), L"", DEFAULT_TEXT_SIZE, GraphicItemLayer::WINDOW_LAYER, MgeColor(), MgeColor(240, 240, 240));
		m_textFrame->setDefaultNewTextSize(DEFAULT_TEXT_SIZE);
		m_textFrame->setTextsAlign(GuiAlign::BottomCenter);
		m_windowBackground->addWidget(m_textFrame);
	}
	layout();
}

