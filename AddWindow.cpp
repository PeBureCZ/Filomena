#include "AddWindow.h"

#include <vector>
#include <utility>

#include "StyledButton.h"
#include "Definitions.h"
#include "MgeTextFrame.h"
#include "Events.h"
#include "MgeTextInputRules.h"
#include "MgeRollMenu.h"
#include "Settings.h"
#include "SelectIconWindow.h"
#include "GlobalEvents.h"
#include "ListName.h"

constexpr MgeColor LABEL_COLOR = MgeColor(120, 120, 120);

constexpr int HEADER_HEIGHT_PXLS = 30;
constexpr int LABEL_HEIGHT_PXLS = 20;

namespace
{
	/**finishes a number typed with mge::inputRules::number(): removes a trailing separator and a lone minus ("12," -> "12", "-" -> "")*/
	[[nodiscard]] std::string completeNumber(const std::string& text)
	{
		std::string completedText = text;

		if (!completedText.empty() && (completedText.back() == '.' || completedText.back() == ','))
			completedText.pop_back();

		if (completedText == "-")
			completedText.clear();

		return completedText;
	}

	/**text of a unit in the unit menu: empty unit -> "-"*/
	[[nodiscard]] std::string toUnitMenuText(const std::string& unit)
	{
		return unit.empty() ? std::string(NO_UNIT_TEXT) : unit;
	}
}

AddWindow::AddWindow(const ISize& size)
	: MgeWindow(FPoint(200, 200), size)
{
	bindEvent<KeyPressEvent>([this](const KeyPressEvent& event) { onKeyClick(event); });
	bindEvent<CloseMgeWindowEvent>([this](const CloseMgeWindowEvent& event) { onWindowClosed(event); });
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

	auto closeButton = createImageButton("close", FPoint(-5.f, 5.f), GuiAlign::TopRight);
	setCloseButton(closeButton);

	auto acceptButton = createImageButton("accept", FPoint(-5.f, -5.f), GuiAlign::BottomRight);
	acceptButton->setOnLMBClick([this]() { onAcceptClick(); });

	const float labelY = static_cast<float>(HEADER_HEIGHT_PXLS + MARGIN_PXLS);
	const float fieldY = labelY + LABEL_HEIGHT_PXLS;
	const int fieldsX = (hasIcon()) ? MARGIN_PXLS + ICON_SIZE_PXLS + MARGIN_PXLS : MARGIN_PXLS;
	const int unitX = size.width - MARGIN_PXLS - UNIT_MENU_WIDTH_PXLS;
	const int nameRight = (hasUnit()) ? unitX - MARGIN_PXLS : size.width - MARGIN_PXLS;
	const int nameWidth = (hasDescription()) ? ITEM_VALUE_WIDTH_PXLS : nameRight - fieldsX;
	const int nameX = nameRight - nameWidth;

	if (hasIcon())
	{
		createLabel(FPoint(static_cast<float>(MARGIN_PXLS), labelY), L"Ikona");
		m_iconButtonPosition = FPoint(static_cast<float>(MARGIN_PXLS), fieldY);
		createIconButton();
	}

	if (hasDescription())
	{
		createLabel(FPoint(static_cast<float>(fieldsX), labelY), L"Popis");
		m_descriptionFrame = createInputField(FPoint(static_cast<float>(fieldsX), fieldY),
			ISize(nameX - MARGIN_PXLS - fieldsX, ICON_SIZE_PXLS), DESCRIPTION_TEXT_SIZE_PXLS, GuiAlign::MiddleLeft, m_initialDescription);
		m_descriptionFrame->setPadding(5);
		m_descriptionFrame->addInputRule(mge::inputRules::maxLength(DESCRIPTION_MAX_LENGTH));
	}

	createLabel(FPoint(static_cast<float>(nameX), labelY), getNameLabelText());
	m_textFrame = createInputField(FPoint(static_cast<float>(nameX), fieldY), ISize(nameWidth, ICON_SIZE_PXLS),
		INPUT_TEXT_SIZE_PXLS, GuiAlign::BottomCenter, m_initialText);
	m_textFrame->addInputRule(mge::inputRules::maxLength(NAME_MAX_LENGTH)); //item windows replace it by setValueNumberRule()

	if (hasUnit())
	{
		createLabel(FPoint(static_cast<float>(unitX), labelY), L"Jednotka");
		createUnitMenu(FPoint(static_cast<float>(unitX), fieldY));
	}

	m_textFrame->requestFocus(); //user can type immediately (no extra click needed)

	layout();
}

std::wstring AddWindow::getNameLabelText() const
{
	return L"Název";
}

void AddWindow::createLabel(const FPoint& position, const std::wstring& text)
{
	auto label = mge::createTextFrame(position, ISize(1, 1), text, AddWindowConstants::LABEL_TEXT_SIZE_PXLS,
		GraphicItemLayer::WINDOW_LAYER, LABEL_COLOR);
	m_windowBackground->addWidget(label);
}

void AddWindow::createIconButton()
{
	static_assert(AddWindowConstants::ICON_SIZE_PXLS == ICON_IMAGE_SIZE.width && AddWindowConstants::ICON_SIZE_PXLS == ICON_IMAGE_SIZE.height);
	m_iconButton = filomena::createIconButton(m_iconName, GraphicItemLayer::WINDOW_LAYER, m_iconButtonPosition);
	m_iconButton->setOnLMBClick([this]() { openSelectIconWindow(); });
	m_windowBackground->addWidget(m_iconButton);
	if (!getIsVisible()) //re-created while the picker hides this window
		m_iconButton->setIsVisible(false);
}

void AddWindow::setIcon(const std::string& iconName)
{
	_ASSERT(m_windowBackground && m_iconButton);
	if (!m_windowBackground || !m_iconButton)
		return;

	//the button keeps its textures for every state: a new icon == a new button
	m_windowBackground->removeChildFromWidget(std::move(m_iconButton));
	m_iconButton.reset();
	m_iconName = iconName;
	createIconButton();
	layout();
}

void AddWindow::openSelectIconWindow()
{
	if (!m_selectIconWindow.expired())
		return;

	auto parent = std::dynamic_pointer_cast<MgeWidget>(getParent());
	_ASSERT(parent);
	if (!parent)
		return;

	SelectIconWindow::IconSelectedCallback onIconSelected;
	if (canChangeIcon())
	{
		std::weak_ptr<AddWindow> self = std::dynamic_pointer_cast<AddWindow>(getSelfPtr());
		onIconSelected = [self](const std::string& iconName)
			{
				if (auto window = self.lock())
					window->setIcon(iconName);
			};
	}

	//sibling of this window: windows are closed (removed) only as children of the screen
	auto selectIconWindow = std::make_shared<SelectIconWindow>(getId(), std::move(onIconSelected));
	m_selectIconWindow = selectIconWindow;
	m_selectIconWindowId = selectIconWindow->getId();
	parent->addWidget(std::move(selectIconWindow));
	setIsVisible(false);
}

void AddWindow::onWindowClosed(const CloseMgeWindowEvent& event)
{
	if (m_selectIconWindowId == 0 || event.m_widgetId != m_selectIconWindowId)
		return;

	m_selectIconWindowId = 0;
	setIsVisible(true);
	if (m_textFrame)
		m_textFrame->requestFocus();
}

void AddWindow::createUnitMenu(const FPoint& position)
{
	using namespace AddWindowConstants;

	const auto& units = Filomena::Settings::getAvailableUnits();
	_ASSERT(!units.empty()); //Settings never keep an empty list
	if (units.empty())
		return;

	//first row "-" = no unit (empty), then the units from Settings
	std::vector<std::string> choices{ std::string() };
	choices.insert(choices.end(), units.begin(), units.end());

	//edited item: its own unit (set by setSelectedUnit(), may be empty), new item: the default unit
	if (!m_selectedUnit_opt)
		m_selectedUnit_opt = Filomena::Settings::getDefaultUnit();
	const std::string selectedUnitText = toUnitMenuText(m_selectedUnit_opt.value());

	m_unitMenu = std::make_shared<MgeRollMenu>(position, ISize(UNIT_MENU_WIDTH_PXLS, ICON_SIZE_PXLS), selectedUnitText);
	m_unitMenu->setAutoClose(true);
	m_windowBackground->addWidget(m_unitMenu); //the menu needs its self pointer before it creates its buttons

	std::vector<std::pair<mge::Button, std::string>> buttons{ { m_unitMenu->getMainButton(), selectedUnitText } };
	for (size_t i = 0; i < choices.size(); ++i)
	{
		const std::string text = toUnitMenuText(choices[i]);
		auto rollButton = m_unitMenu->addRollButton(text, [this, unit = choices[i]]() { onUnitSelected(unit); });
		//MgeRollMenu makes every row as high as the menu -> lower rows
		rollButton->setSize(ISize(UNIT_MENU_WIDTH_PXLS, UNIT_ROW_HEIGHT_PXLS));
		rollButton->setRelativePosition(FPoint(0.f, static_cast<float>(ICON_SIZE_PXLS + UNIT_ROW_HEIGHT_PXLS * static_cast<int>(i))));
		buttons.emplace_back(std::move(rollButton), text);
	}

	//MgeRollMenu creates all its parts in the GUI layer, which is drawn under the window
	m_unitMenu->setLayerToAll(GraphicItemLayer::WINDOW_LAYER);
	for (const auto& [button, unit] : buttons)
	{
		_ASSERT(button);
		if (!button)
			continue;
		//opened rows overlap the accept button: draw (and hit-test) them above it, still under their own text
		if (auto graphic = button->getGraphicComponent())
			graphic->setZPosition(mgeCore::getDefaultZPosition() + UNIT_MENU_Z_OFFSET, GraphicType::BASIC_GRAPHIC_INDEX);
		//button text is not a frame (setLayerToAll skips it): re-created in the button's current layer
		button->setButtonText(unit, UNIT_TEXT_SIZE_PXLS, GuiAlign::MiddleCenter);
		button->setButtonColors(INPUT_COLOR, INPUT_UNDER_EDIT_COLOR, INPUT_COLOR, INPUT_UNDER_EDIT_COLOR, INPUT_UNDER_EDIT_COLOR);
	}
}

void AddWindow::onUnitSelected(const std::string& unit)
{
	_ASSERT(m_unitMenu);
	if (!m_unitMenu)
		return;

	setSelectedUnit(unit);
	m_unitMenu->close();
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

void AddWindow::setSelectedUnit(const std::string& unit_utf8)
{
	m_selectedUnit_opt = unit_utf8;
	if (m_unitMenu) //already shown -> keep the menu text in sync
		m_unitMenu->setMainButtonText(toUnitMenuText(unit_utf8));
}

mge::Button AddWindow::createImageButton(const std::string& imageName, const FPoint& position, GuiAlign alignment)
{
	_ASSERT(m_windowBackground);
	if (!m_windowBackground)
		return nullptr;

	auto button = filomena::createStyledButton(imageName, GraphicItemLayer::WINDOW_LAYER, position);
	button->setAlignment(alignment);
	m_windowBackground->addWidget(button);
	return button;
}

void AddWindow::setValueNumberRule()
{
	_ASSERT(m_textFrame);
	if (m_textFrame)
	{
		NumberRuleSettings numberSettings;
		numberSettings.m_separator = Filomena::Settings::getItemValueSeparator();
		numberSettings.m_maxIntegerDigits = Filomena::Settings::getValueMaxIntegerDigits();
		numberSettings.m_maxDecimals = Filomena::Settings::getValueMaxDecimals();
		numberSettings.m_allowNegative = true;
		m_textFrame->clearInputRules(); //the number rule limits the length too
		m_textFrame->addInputRule(mge::inputRules::number(numberSettings));
		m_isNumberField = true;
	}
}

void AddWindow::setNameInputRules(std::vector<TextInputRule> rules)
{
	_ASSERT(m_textFrame);
	if (!m_textFrame)
		return;
	m_textFrame->clearInputRules();
	for (auto& rule : rules)
		m_textFrame->addInputRule(std::move(rule));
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
	const std::string text = m_isNumberField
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
	if (event.m_key == MgeKeys::MgeKey::Enter && getIsVisible()) //hidden == the icon picker is open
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
	return L"Přidat sekci";
}

void AddCategoryWindow::onAccept(const std::string& text, const std::string& iconName, const std::string& /*description - not yet*/)
{
	sendEvent(AcceptCategoryNameEvent{ text, iconName });
}

std::wstring AddCategoryWindow::getHeaderText() const
{
	return L"Přidat kategorii";
}

AddItemWindow::AddItemWindow(const ISize& size)
	: AddWindow(size)
{
}

void AddItemWindow::initialize() noexcept
{
	AddWindow::initialize();
	setValueNumberRule();
}

void AddItemWindow::onAccept(const std::string& text, const std::string& iconName, const std::string& description)
{
	sendEvent(AcceptItemNameEvent{ text, iconName, description, getSelectedUnit() });
	clearFieldTexts(); //window stays open for the next item
}

std::wstring AddItemWindow::getHeaderText() const
{
	return L"Přidat položku";
}

std::wstring AddItemWindow::getNameLabelText() const
{
	return L"Hodnota";
}

RenameListWindow::RenameListWindow(const std::string& listName_utf8)
	: AddWindow(ISize(AddWindowConstants::RENAME_LIST_WIN_WIDTH_PXLS, AddWindowConstants::WIN_HEIGHT_PXLS))
{
	setInitialValues(listName_utf8, std::string(), std::string());
}

void RenameListWindow::initialize() noexcept
{
	AddWindow::initialize();

	//list name == file name: no character Windows refuses in a file name, at most LIST_NAME_MAX_LENGTH characters
	setNameInputRules({
		[](wchar_t newChar, std::wstring_view) { return !filomena::isForbiddenListNameChar(static_cast<char32_t>(newChar)); },
		mge::inputRules::maxLength(filomena::LIST_NAME_MAX_LENGTH) });
}

void RenameListWindow::onAccept(const std::string& text, const std::string& /*iconName*/, const std::string& /*description*/)
{
	const std::string name = filomena::trimListName(text);
	if (name.empty())
		return; //only spaces
	sendEvent(RenameListEvent{ name });
}

std::wstring RenameListWindow::getHeaderText() const
{
	return L"Přejmenovat list";
}
