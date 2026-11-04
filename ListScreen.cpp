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

ListScreen::ListScreen()
{
	bindEvent<OpenEditWindowEvent>([this](const OpenEditWindowEvent& event) { onOpenEditWindow(event); });
	bindEvent<EditElementEvent>([this](const EditElementEvent& event) { onEditElement(event); });
	bindEvent<DeleteElementEvent>([this](const DeleteElementEvent& event) { onDeleteElement(event); });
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
		return; //no save yet -> keep the empty list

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
	updateAllHandlers();
}

void ListScreen::updateAllHandlers()
{
	m_sections.updateAllSectionButtons();
	m_categories.updateAllCategoryButtons();
	m_items.updateAllRows();
}

