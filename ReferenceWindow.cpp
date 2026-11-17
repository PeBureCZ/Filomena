#include "ReferenceWindow.h"

#include <filesystem>
#include <utility>

#include "GlobalEvents.h"
#include "MgeButton.h"
#include "MgeMessageWindow.h"
#include "MgeTextFrame.h"
#include "MgeTextInputRules.h"

#include "Definitions.h"
#include "ListData.h"
#include "ReferenceId.h"
#include "StyledButton.h"
#include "InfoMessage.h"

namespace
{
	constexpr MgeColor LABEL_COLOR = MgeColor(120, 120, 120);

	[[nodiscard]] std::wstring toWide(const std::string& text_utf8)
	{
		return std::filesystem::path(std::u8string(text_utf8.begin(), text_utf8.end())).wstring();
	}
}

ReferenceWindow::ReferenceWindow(uintptr_t ownerWindowId, const std::wstring& headerText, const std::string& id,
	std::optional<size_t> referencingCount)
	: MgeWindow(FPoint(200, 200), ISize(ReferenceWindowConstants::WIN_WIDTH_PXLS, ReferenceWindowConstants::OFFER_WIN_HEIGHT_PXLS))
	, m_ownerWindowId(ownerWindowId)
	, m_headerText(headerText)
	, m_id(id)
	, m_referencingCount(referencingCount)
{
	bindEvents();
}

ReferenceWindow::ReferenceWindow(uintptr_t ownerWindowId, const std::string& id, const std::string& referenceId, std::optional<size_t> referencingCount,
	ReferenceCheck checkReference, ReferenceAcceptedCallback onReferenceAccepted)
	: MgeWindow(FPoint(200, 200), ISize(ReferenceWindowConstants::WIN_WIDTH_PXLS, ReferenceWindowConstants::ITEM_WIN_HEIGHT_PXLS))
	, m_ownerWindowId(ownerWindowId)
	, m_headerText(L"Odkaz položky")
	, m_id(id)
	, m_referencingCount(referencingCount)
	, m_isItemVariant(true)
	, m_initialReferenceId(referenceId)
	, m_checkReference(std::move(checkReference))
	, m_onReferenceAccepted(std::move(onReferenceAccepted))
{
	_ASSERT(m_checkReference);
	bindEvents();
}

void ReferenceWindow::bindEvents()
{
	bindEvent<CloseMgeWindowEvent>([this](const CloseMgeWindowEvent& event) { onWindowClosed(event); });
	bindEvent<KeyPressEvent>([this](const KeyPressEvent& event) { onKeyPress(event); });
}

void ReferenceWindow::initialize() noexcept
{
	using namespace ReferenceWindowConstants;

	const ISize size = getSize();
	auto renderWinSize = ML_wrapper::getGlobalMlWrapper()->getRenderWindowSize();
	setAbsolutePosition(IPoint(renderWinSize.width / 2 - size.width / 2, renderWinSize.height / 2 - size.height / 2).asFloat());

	m_windowBackground = mge::createFrame(FPoint(), size, GraphicItemLayer::WINDOW_LAYER);
	m_windowBackground->setColor(255, 255, 255);
	m_windowBackground->setBorder(BorderSide::All, 2, MgeColor(200, 200, 200));
	addWidget(m_windowBackground);

	auto headerFrame = mge::createFrame(FPoint(), ISize(size.width, HEADER_HEIGHT_PXLS), GraphicItemLayer::WINDOW_LAYER);
	m_windowBackground->addWidget(headerFrame);
	auto headerText = mge::createTextFrame(FPoint(5, 5), ISize(1, 1), m_headerText, 20, GraphicItemLayer::WINDOW_LAYER, MgeColor(240, 240, 240));
	m_windowBackground->addWidget(headerText);

	auto closeButton = filomena::createStyledButton("close", GraphicItemLayer::WINDOW_LAYER, FPoint(-5.f, 5.f));
	closeButton->setAlignment(GuiAlign::TopRight);
	m_windowBackground->addWidget(closeButton);
	setCloseButton(closeButton);

	const float firstRowY = static_cast<float>(HEADER_HEIGHT_PXLS + MARGIN_PXLS);
	createIdRow(firstRowY);

	const float secondRowY = firstRowY + LABEL_HEIGHT_PXLS + FIELD_HEIGHT_PXLS + MARGIN_PXLS;
	if (m_isItemVariant)
	{
		createReferenceRow(secondRowY);

		auto acceptButton = filomena::createStyledButton("accept", GraphicItemLayer::WINDOW_LAYER, FPoint(-5.f, -5.f));
		acceptButton->setAlignment(GuiAlign::BottomRight);
		acceptButton->setOnLMBClick([this]() { onAccept(); });
		m_windowBackground->addWidget(acceptButton);

		m_referenceField->requestFocus();
	}
	else
		createLabel(FPoint(static_cast<float>(MARGIN_PXLS), secondRowY), L"Zkopírované ID vložte v okně odkazu položky.");

	layout();
}

void ReferenceWindow::createLabel(const FPoint& position, const std::wstring& text)
{
	auto label = mge::createTextFrame(position, ISize(1, 1), text, ReferenceWindowConstants::LABEL_TEXT_SIZE_PXLS,
		GraphicItemLayer::WINDOW_LAYER, LABEL_COLOR);
	m_windowBackground->addWidget(label);
}

std::shared_ptr<MgeButton> ReferenceWindow::createTextButton(const FPoint& position, const std::string& text_utf8)
{
	using namespace ReferenceWindowConstants;

	auto button = mge::createButton(position, ISize(TEXT_BUTTON_WIDTH_PXLS, FIELD_HEIGHT_PXLS), GraphicItemLayer::WINDOW_LAYER);
	button->setButtonColors(INPUT_COLOR, INPUT_UNDER_EDIT_COLOR, INPUT_COLOR, INPUT_COLOR, INPUT_UNDER_EDIT_COLOR);
	m_windowBackground->addWidget(button);
	button->setButtonText(text_utf8, BUTTON_TEXT_SIZE_PXLS, GuiAlign::MiddleCenter); //created in the button's (window) layer
	return button;
}

void ReferenceWindow::createIdRow(float y)
{
	using namespace ReferenceWindowConstants;

	std::wstring labelText = L"ID pro odkaz";
	if (m_referencingCount.has_value())
		labelText += L" (odkazuje sem položek: " + std::to_wstring(m_referencingCount.value()) + L")";
	createLabel(FPoint(static_cast<float>(MARGIN_PXLS), y), labelText);

	const float fieldY = y + LABEL_HEIGHT_PXLS;
	const int fieldWidth = WIN_WIDTH_PXLS - 3 * MARGIN_PXLS - TEXT_BUTTON_WIDTH_PXLS;
	auto idField = mge::createTextFrame(FPoint(static_cast<float>(MARGIN_PXLS), fieldY), ISize(fieldWidth, FIELD_HEIGHT_PXLS), m_id,
		ID_TEXT_SIZE_PXLS, GraphicItemLayer::WINDOW_LAYER, MgeColor(), INPUT_COLOR);
	idField->setTextsAlign(GuiAlign::MiddleCenter);
	m_windowBackground->addWidget(idField);

	m_copyButton = createTextButton(FPoint(static_cast<float>(MARGIN_PXLS + fieldWidth + MARGIN_PXLS), fieldY), "Kopírovat");
	m_copyButton->setOnLMBClick([this]() { onCopyClick(); });
}

void ReferenceWindow::createReferenceRow(float y)
{
	using namespace ReferenceWindowConstants;

	createLabel(FPoint(static_cast<float>(MARGIN_PXLS), y), L"Odkaz na ID (prázdné pole = bez odkazu)");

	const float fieldY = y + LABEL_HEIGHT_PXLS;
	const int fieldWidth = WIN_WIDTH_PXLS - 3 * MARGIN_PXLS - TEXT_BUTTON_WIDTH_PXLS;
	m_referenceField = mge::createEditableTextFrame(FPoint(static_cast<float>(MARGIN_PXLS), fieldY), ISize(fieldWidth, FIELD_HEIGHT_PXLS), L"",
		ID_TEXT_SIZE_PXLS, GraphicItemLayer::WINDOW_LAYER, MgeColor(), INPUT_COLOR);
	m_referenceField->setDefaultNewTextSize(ID_TEXT_SIZE_PXLS);
	m_referenceField->setUnderEditColors(INPUT_COLOR, INPUT_UNDER_EDIT_COLOR);
	m_referenceField->addInputRule([](wchar_t newChar, std::wstring_view) { return filomena::isReferenceIdChar(newChar); });
	m_referenceField->addInputRule(mge::inputRules::maxLength(filomena::REFERENCE_ID_LENGTH));
	m_windowBackground->addWidget(m_referenceField);
	setReferenceFieldText(m_initialReferenceId);

	auto pasteButton = createTextButton(FPoint(static_cast<float>(MARGIN_PXLS + fieldWidth + MARGIN_PXLS), fieldY), "Vložit");
	pasteButton->setOnLMBClick([this]() { onPasteClick(); });
}

void ReferenceWindow::onCopyClick()
{
	filomena::copyReferenceId(m_id);
	if (m_copyButton)
		m_copyButton->setButtonText("Zkopírováno", ReferenceWindowConstants::BUTTON_TEXT_SIZE_PXLS, GuiAlign::MiddleCenter);
}

void ReferenceWindow::onPasteClick()
{
	const std::string& copiedId = filomena::getCopiedReferenceId();
	if (copiedId.empty())
	{
		showMessage(L"Nic není zkopírováno", L"Nejdřív zkopírujte ID v okně odkazu sekce, kategorie, položky nebo listu.", std::wstring());
		return;
	}
	setReferenceFieldText(copiedId);
	if (m_referenceField)
		m_referenceField->requestFocus();
}

void ReferenceWindow::onAccept()
{
	const std::string referenceId = getReferenceFieldText();
	const auto result = m_checkReference ? m_checkReference(referenceId) : ListData::ReferenceResult::NotFound;
	switch (result)
	{
	case ListData::ReferenceResult::Set:
	case ListData::ReferenceResult::Cleared:
		break;
	case ListData::ReferenceResult::NotFound:
		setReferenceFieldText(std::string());
		showMessage(L"Neplatný odkaz", L"Prvek s ID „" + toWide(referenceId) + L"“ v tomto listu neexistuje.", std::wstring());
		return;
	case ListData::ReferenceResult::Cyclic:
		setReferenceFieldText(std::string());
		showMessage(L"Neplatný odkaz", L"Položka nemůže odkazovat na sebe, na svou kategorii, sekci, list",
			L"ani na prvek, jehož hodnota závisí na této položce.");
		return;
	}

	if (m_onReferenceAccepted)
		m_onReferenceAccepted(referenceId);
	closeWindow();
}

void ReferenceWindow::onKeyPress(const KeyPressEvent& event)
{
	if (event.m_key == MgeKeys::MgeKey::Enter && m_isItemVariant && getIsVisible()) //hidden == a message is shown
		onAccept();
}

void ReferenceWindow::onWindowClosed(const CloseMgeWindowEvent& event)
{
	if (event.m_widgetId == m_ownerWindowId)
	{
		closeWindow();
		return;
	}

	if (m_messageWindowId == 0 || event.m_widgetId != m_messageWindowId)
		return;

	m_messageWindowId = 0;
	setIsVisible(true);
	if (m_referenceField)
		m_referenceField->requestFocus();
}

void ReferenceWindow::showMessage(const std::wstring& header, const std::wstring& text, const std::wstring& secondLine)
{
	auto parent = std::dynamic_pointer_cast<MgeWidget>(getParent());
	_ASSERT(parent);
	if (!parent || m_messageWindowId != 0)
		return;

	auto messageWindow = filomena::createInfoMessage(header, { text, secondLine });
	m_messageWindowId = messageWindow->getId();
	parent->addWidget(std::move(messageWindow)); //sibling: windows are removed only as children of the screen
	setIsVisible(false);
}

void ReferenceWindow::setReferenceFieldText(const std::string& text_utf8)
{
	if (!m_referenceField)
		return;
	m_referenceField->clear();
	if (!text_utf8.empty())
		m_referenceField->addTextLine(text_utf8, ReferenceWindowConstants::ID_TEXT_SIZE_PXLS, MgeColor());
	m_referenceField->setTextsAlign(GuiAlign::MiddleCenter);
}

std::string ReferenceWindow::getReferenceFieldText() const
{
	if (!m_referenceField)
		return {};

	std::string text;
	for (const auto& textLine : m_referenceField->getTextLines())
		text += textLine.getText();
	return text;
}
