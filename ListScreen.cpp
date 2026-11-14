#include "ListScreen.h"

#include "MgeButton.h"
#include "GlobalEvents.h"
#include "MgeSizer.h"
#include "MgeImage.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "version.h"
#include "DataManager.h"
#include "EditWindow.h"
#include "BudgetElement.h"
#include "Events.h"
#include "MgeMessageWindow.h"

ListScreen::ListScreen()
{
	bindEvent<OpenEditWindowEvent>([this](const OpenEditWindowEvent& event) { onOpenEditWindow(event); });
	bindEvent<EditElementEvent>([this](const EditElementEvent& event) { onEditElement(event); });
	bindEvent<DeleteElementEvent>([this](const DeleteElementEvent& event) { onDeleteElement(event); });
	bindEvent<DataSavedEvent>([this](const DataSavedEvent& event) { onDataSaved(event); });
	bindEvent<LeaveListRequestEvent>([this](const LeaveListRequestEvent&) { onLeaveListRequest(); });

	//new elements are added by the handlers, here they only mark the list as changed
	bindEvent<AcceptSectionNameEvent>([this](const AcceptSectionNameEvent&) { m_hasUnsavedChanges = true; });
	bindEvent<AcceptCategoryNameEvent>([this](const AcceptCategoryNameEvent&) { m_hasUnsavedChanges = true; });
	bindEvent<AcceptItemNameEvent>([this](const AcceptItemNameEvent&) { m_hasUnsavedChanges = true; });
}

void ListScreen::initialize() noexcept
{
	auto mainScreenSizer = mge::createSizer(SizerType::VERTICAL);
	addWidget(mainScreenSizer);

	m_sections.addTopBar(mainScreenSizer);

	auto contentPanelSizer = mge::createSizer(SizerType::HORIZONTAL);
	mainScreenSizer->addWidget(contentPanelSizer);
	m_categories.addLeftCategoryBar(contentPanelSizer);

	
	m_items.addItemBar(contentPanelSizer);

	layout();
	
	//load need layout due to correct size of all layers
	auto loadedList = DataManager::loadData(DataManager::getSaveFilePath());
	if (!loadedList)
	{
		ListData::loadList(std::make_shared<ListData>()); //no save yet -> empty list (drops a list left from the previous visit)
		return;
	}

	ListData::loadList(loadedList);
	m_sections.updateAllSectionButtons();
	m_categories.updateAllCategoryButtons();
	m_items.updateAllRows();
}

void ListScreen::onOpenEditWindow(const OpenEditWindowEvent& event)
{
	auto element = event.m_element.lock();
	_ASSERT(element);
	if (!element)
		return;

	if (auto previousWindow = m_editWindow.lock())
		previousWindow->closeWindow(); //only one edit window at a time

	auto editWindow = std::make_shared<EditWindow>(element);
	m_editWindow = editWindow;
	addWidget(std::move(editWindow));
}

void ListScreen::onEditElement(const EditElementEvent& event)
{
	auto element = event.m_element.lock();
	if (!element)
		return; //removed meanwhile

	element->setValue(event.m_value);
	element->setIconName(event.m_iconName);
	element->setDescription(event.m_description);
	element->setUnit(event.m_unit);
	m_hasUnsavedChanges = true;
	updateAllHandlers();
}

void ListScreen::onDeleteElement(const DeleteElementEvent& event)
{
	auto element = event.m_element.lock();
	if (!element)
		return; //removed meanwhile
	
	auto listDataPtr = Filomena::getSafeListData();
	bool removed = false;

	//try to compare the pointer in the active areas first
	switch (element->getType())
	{
	case BudgetElement::ElementType::Section:
		removed = listDataPtr->removeElement(element, false /*allowRecursive*/);
		break;
	case BudgetElement::ElementType::Category:
		if (auto activeSection = listDataPtr->getActiveSection())
			removed = activeSection->removeElement(element, false /*allowRecursive*/);
		break;
	case BudgetElement::ElementType::Item:
		if (auto activeCategory = listDataPtr->getActiveCategory())
			removed = activeCategory->removeElement(element, false /*allowRecursive*/);
		break;
	default:
		_ASSERT(false); //unknown element type
		break;
	}

	//todo: should have been removed, if not, try to remove it by recursive search
	// (element can be switched by user now -> need to lock switching during editing)
	if (!removed && !listDataPtr->removeElement(element))
	{
		_ASSERT(false); //element is not in the list
		return;
	}
	m_hasUnsavedChanges = true;
	updateAllHandlers();
}

void ListScreen::onDataSaved(const DataSavedEvent& event)
{
	if (event.m_isSaved)
	{
		m_hasUnsavedChanges = false;
		return;
	}

	auto messageWindow = mge::createMessageWindow(L"Uložení selhalo",
		MgeMessageLabel{ L"Data se nepodařilo uložit." },
		MgeMessageButton{ L"Rozumím", nullptr });
	showMessageWindow(std::move(messageWindow));
}

bool ListScreen::hasUnsavedChanges() const noexcept
{
	return m_hasUnsavedChanges;
}

void ListScreen::openCloseConfirmation(std::function<void()> onConfirmClose)
{
	openUnsavedChangesConfirmation(L"Opravdu chcete aplikaci zavřít bez uložení?", std::move(onConfirmClose));
}

void ListScreen::onLeaveListRequest()
{
	auto openMainScreen = [this]() { sendEvent(OpenMainScreenEvent()); };
	if (!m_hasUnsavedChanges)
	{
		openMainScreen();
		return;
	}
	openUnsavedChangesConfirmation(L"Opravdu chcete seznam opustit bez uložení?", std::move(openMainScreen));
}

void ListScreen::openUnsavedChangesConfirmation(const std::wstring& question, std::function<void()> onConfirm)
{
	auto messageWindow = mge::createMessageWindow
		(L"Neuložené změny",
			MgeMessageLabel{ L"V seznamu jsou neuložené změny." },
			MgeMessageLabel{ question },
			MgeMessageButton{ L"Ano", std::move(onConfirm) },
			MgeMessageButton{ L"Ne", nullptr }
		);
	showMessageWindow(std::move(messageWindow));
}

void ListScreen::updateAllHandlers()
{
	m_sections.updateAllSectionButtons();
	m_categories.updateAllCategoryButtons();
	m_items.updateAllRows();
}

void ListScreen::showMessageWindow(std::shared_ptr<MgeMessageWindow>&& messageWindow)
{
	if (auto previousWindow = m_messageWindow.lock())
		previousWindow->closeWindow();

	m_messageWindow = messageWindow;
	addWidget(std::move(messageWindow));
}

