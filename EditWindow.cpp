#include "EditWindow.h"

#include "GlobalFunctions.h"
#include "MgeButton.h"
#include "Events.h"
#include "ReferenceWindow.h"

EditWindow::EditWindow(const std::shared_ptr<BudgetElement>& element)
	: AddWindow(getWindowSize(element))
	, m_element(element)
	, m_type(element ? element->getType() : BudgetElement::ElementType::Unknow)
{
	_ASSERT(element);
	if (element)
	{
		if (m_type == BudgetElement::ElementType::Item)
		{
			//a referenced value is not the item's own: the field stays empty (locked in initialize())
			const std::string value = element->hasReference() ? std::string() : element->getValue();
			setInitialValues(value, element->getIconName(), element->getDescription());
			setSelectedUnit(element->getUnit());
		}
		else
		{ //section / category
			setInitialValues(element->getDescription(), element->getIconName(), ""); //the name field holds the name (= description)
		}
	}
}

void EditWindow::initialize() noexcept
{
	AddWindow::initialize();

	if (m_type == BudgetElement::ElementType::Item)
	{
		setValueNumberRule();
		if (auto element = m_element.lock(); element && element->hasReference())
			setValueLocked(true, element->getValue()); //the referenced value
	}

	//placed on the opposite side of the accept button
	auto deleteButton = createImageButton("delete", FPoint(5.f, -5.f), GuiAlign::BottomLeft);
	if (!deleteButton)
		return;
	deleteButton->setOnLMBClick([this]() { onDeleteClick(); });

	layout();
}

void EditWindow::openReferenceWindow()
{
	auto element = m_element.lock();
	if (!element)
		return; //deleted meanwhile

	switch (m_type)
	{
	case BudgetElement::ElementType::Item:
	{
		std::weak_ptr<EditWindow> self = std::dynamic_pointer_cast<EditWindow>(getSelfPtr());
		std::weak_ptr<BudgetElement> weakItem = element;
		auto checkReference = [weakItem](const std::string& referenceId)
			{
				auto item = weakItem.lock();
				return item ? Filomena::getSafeListData()->checkItemReference(item, referenceId) : ListData::ReferenceResult::NotFound;
			};
		auto onAccepted = [self](const std::string& referenceId)
			{
				if (auto window = self.lock())
					window->onReferenceAccepted(referenceId);
			};
		openCoveringWindow(std::make_shared<ReferenceWindow>(getId(), element->getId(), element->getReferenceId(),
			element->getReferencingItems().size(), std::move(checkReference), std::move(onAccepted)));
		break;
	}
	case BudgetElement::ElementType::Section:
		openCoveringWindow(std::make_shared<ReferenceWindow>(getId(), L"Odkaz na sekci", element->getId(), element->getReferencingItems().size()));
		break;
	case BudgetElement::ElementType::Category:
		openCoveringWindow(std::make_shared<ReferenceWindow>(getId(), L"Odkaz na kategorii", element->getId(), element->getReferencingItems().size()));
		break;
	default:
		_ASSERT(false);
		break;
	}
}

void EditWindow::onReferenceAccepted(const std::string& referenceId)
{
	auto item = m_element.lock();
	if (!item)
		return; //deleted meanwhile

	const bool hasReference = !referenceId.empty();
	//a removed reference: the last referenced value becomes the item's own (ListData::setItemReference() does the same)
	if (!hasReference && item->hasReference())
	{
		setValueLocked(false);
		const double value = mgeCore::fromStringToDouble(item->getValue(), mgeCore::DecimalSeparator::DotAndComma);
		setNameFieldText(filomena::formatItemValue(value));
	}
	else
		setValueLocked(hasReference, filomena::getReferencedValue(referenceId));

	if (referenceId != item->getReferenceId())
		sendEvent(SetItemReferenceEvent{ item, referenceId });
}

void EditWindow::onAccept(const std::string& text, const std::string& iconName, const std::string& description)
{
	if (m_type == BudgetElement::ElementType::Item)
		sendEvent(EditElementEvent{ m_element, text, iconName, description, getSelectedUnit() });
	else
		sendEvent(EditElementEvent{ m_element, "", iconName, text, "" }); //the name field holds the name (= description)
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
