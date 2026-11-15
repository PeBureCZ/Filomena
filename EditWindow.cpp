#include "EditWindow.h"

#include "MgeButton.h"
#include "Events.h"

EditWindow::EditWindow(const std::shared_ptr<BudgetElement>& element)
	: AddWindow(getWindowSize(element))
	, m_element(element)
	, m_type(element ? element->getType() : BudgetElement::ElementType::Unknow)
{
	_ASSERT(element);
	if (element)
	{
		setInitialValues(element->getValue(), element->getIconName(), element->getDescription());
		if (m_type == BudgetElement::ElementType::Item)
			setSelectedUnit(element->getUnit());
	}
}

void EditWindow::initialize() noexcept
{
	AddWindow::initialize();

	if (m_type == BudgetElement::ElementType::Item)
		setValueNumberValidator();

	//placed on the opposite side of the accept button
	auto deleteButton = createImageButton("delete", FPoint(5.f, -5.f), GuiAlign::BottomLeft);
	if (!deleteButton)
		return;
	deleteButton->setOnLMBClick([this]() { onDeleteClick(); });

	layout();
}

void EditWindow::onAccept(const std::string& text, const std::string& iconName, const std::string& description)
{
	sendEvent(EditElementEvent{ m_element, text, iconName, description, getSelectedUnit() });
	closeWindow();
}

void EditWindow::onDeleteClick()
{
	//todo: confirm the deletion in a message window
	sendEvent(DeleteElementEvent{ m_element });
	closeWindow();
}

std::wstring EditWindow::getHeaderText() const
{
	switch (m_type)
	{
	case BudgetElement::ElementType::Section: return L"Upravit sekci";
	case BudgetElement::ElementType::Category: return L"Upravit kategorii";
	case BudgetElement::ElementType::Item: return L"Upravit položku";
	default:
		_ASSERT(false);
		return L"Upravit";
	}
}

std::wstring EditWindow::getNameLabelText() const
{
	if (m_type == BudgetElement::ElementType::Item)
		return L"Hodnota";
	return AddWindow::getNameLabelText();
}

bool EditWindow::hasDescription() const noexcept
{
	return m_type == BudgetElement::ElementType::Item;
}

bool EditWindow::hasUnit() const noexcept
{
	return m_type == BudgetElement::ElementType::Item;
}

bool EditWindow::canChangeIcon() const noexcept
{
	return m_type == BudgetElement::ElementType::Item; //sections / categories: not supported yet
}

ISize EditWindow::getWindowSize(const std::shared_ptr<BudgetElement>& element) noexcept
{
	using namespace AddWindowConstants;
	const bool isItem = element && element->getType() == BudgetElement::ElementType::Item;
	return ISize((isItem) ? ADD_ITEM_WIN_WIDTH_PXLS : WIN_WIDTH_PXLS, WIN_HEIGHT_PXLS);
}
