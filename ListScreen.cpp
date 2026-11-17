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
#include "AddWindow.h"
#include "ListData.h"
#include "ListName.h"
#include "Settings.h"
#include "InfoMessage.h"

namespace
{
	//UI label text from UTF-8 data
	[[nodiscard]] std::wstring toWide(const std::string& text_utf8)
	{
		return std::filesystem::path(std::u8string(text_utf8.begin(), text_utf8.end())).wstring();
	}
}

ListScreen::ListScreen(ListToOpen listToOpen)
	: m_listToOpen(listToOpen)
{
	bindEvent<OpenEditWindowEvent>([this](const OpenEditWindowEvent& event) { onOpenEditWindow(event); });
	bindEvent<EditElementEvent>([this](const EditElementEvent& event) { onEditElement(event); });
	bindEvent<DeleteElementEvent>([this](const DeleteElementEvent& event) { onDeleteElement(event); });
	bindEvent<SaveListRequestEvent>([this](const SaveListRequestEvent&) { onSaveRequest(); });
	bindEvent<OpenRenameListWindowEvent>([this](const OpenRenameListWindowEvent&) { onOpenRenameListWindow(); });
	bindEvent<RenameListEvent>([this](const RenameListEvent& event) { onRenameList(event); });
	bindEvent<LeaveListRequestEvent>([this](const LeaveListRequestEvent&) { onLeaveListRequest(); });
	bindEvent<ShowInfoMessageEvent>([this](const ShowInfoMessageEvent& event) { showInfoMessage(event.m_header, event.m_text, event.m_secondLine); });
	bindEvent<SetItemReferenceEvent>([this](const SetItemReferenceEvent& event) { onSetItemReference(event); });

	//new elements are added by the handlers, here they only mark the list as changed
	//(without the active parent the handler adds nothing and shows a message)
	bindEvent<AcceptSectionNameEvent>([this](const AcceptSectionNameEvent&) { m_hasUnsavedChanges = true; });
	bindEvent<AcceptCategoryNameEvent>([this](const AcceptCategoryNameEvent&)
		{
			if (Filomena::getSafeListData()->getActiveSection())
				m_hasUnsavedChanges = true;
		});
	bindEvent<AcceptItemNameEvent>([this](const AcceptItemNameEvent&)
		{
			if (Filomena::getSafeListData()->getActiveCategory())
				m_hasUnsavedChanges = true;
		});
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
	//replaces a list left from the previous visit
	ListData::loadList(m_listToOpen == ListToOpen::New ? createNewList() : loadLastList());
	m_sections.updateListName();
	showBrokenReferences(); //found while loading
	if (!m_hasSaveFile)
		return;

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

	if (!element->hasReference()) //a referenced value is not edited (the edit window sends it empty)
		element->setValue(event.m_value);
	element->setIconName(event.m_iconName);
	element->setDescription(event.m_description);
	element->setUnit(event.m_unit);
	recalculateValues();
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
	recalculateValues();
	m_hasUnsavedChanges = true;
	updateAllHandlers();
}

std::shared_ptr<ListData> ListScreen::loadLastList()
{
	const std::string& listName = Filomena::Settings::getLastListName();

	if (!listName.empty())
	{
		if (auto loadedList = DataManager::loadData(filomena::getListFilePath(DataManager::getSaveFolder(), listName)))
		{
			m_hasSaveFile = true;
			return loadedList;
		}
	}

	return createNewList();
}

std::shared_ptr<ListData> ListScreen::createNewList()
{
	auto newList = std::make_shared<ListData>();
	newList->setName(filomena::getDefaultListName(DataManager::getSaveFolder()));
	newList->recalculateValues();
	return newList;
}

void ListScreen::rememberLastList(const std::string& listName_utf8)
{
	Filomena::Settings::setLastListName(listName_utf8);
	bool isSaved = Filomena::Settings::save(Filomena::Settings::getConfigFilePath());
	_ASSERT(isSaved); //only "Otevřít poslední list" opens a new list next time
}

void ListScreen::onSaveRequest()
{
	const std::string listName = Filomena::getSafeListData()->getName();
	const auto path = filomena::getListFilePath(DataManager::getSaveFolder(), listName);

	std::error_code errorCode;
	if (!m_hasSaveFile && std::filesystem::exists(path, errorCode))
	{
		showInfoMessage(L"Uložení selhalo", L"Seznam „" + toWide(listName) + L"“ už existuje, seznam nejdřív přejmenujte.");
		return;
	}

	if (!DataManager::saveData(path))
	{
		showInfoMessage(L"Uložení selhalo", L"Data se nepodařilo uložit.");
		return;
	}

	m_hasSaveFile = true;
	m_hasUnsavedChanges = false;
	rememberLastList(listName);
}

void ListScreen::onOpenRenameListWindow()
{
	if (auto previousWindow = m_renameListWindow.lock())
		previousWindow->closeWindow(); //only one rename window at a time

	auto renameWindow = std::make_shared<RenameListWindow>(Filomena::getSafeListData()->getName());
	m_renameListWindow = renameWindow;
	addWidget(std::move(renameWindow));
}

void ListScreen::onRenameList(const RenameListEvent& event)
{
	auto listData = Filomena::getSafeListData();
	const std::string& newName = event.m_name;
	if (!filomena::isValidListName(newName))
	{
		showInfoMessage(L"Neplatný název", L"Název „" + toWide(newName) + L"“ nelze použít jako název souboru.");
		return;
	}

	auto closeRenameWindow = [this]()
		{
			if (auto renameWindow = m_renameListWindow.lock())
				renameWindow->closeWindow();
		};

	if (newName == listData->getName())
	{
		closeRenameWindow();
		return;
	}

	const auto saveFolder = DataManager::getSaveFolder();
	const std::wstring existsText = L"Seznam „" + toWide(newName) + L"“ už existuje.";
	bool isRenamedOnDisk = false;
	if (m_hasSaveFile)
	{
		switch (DataManager::renameListFile(saveFolder, listData->getName(), newName))
		{
		case DataManager::RenameResult::Renamed:
			isRenamedOnDisk = true;
			break;
		case DataManager::RenameResult::NoFile:
			m_hasSaveFile = false; //removed outside the app -> the next save creates it again
			break;
		case DataManager::RenameResult::AlreadyExists:
			showInfoMessage(L"Přejmenování selhalo", existsText);
			return;
		case DataManager::RenameResult::Failed:
			showInfoMessage(L"Přejmenování selhalo", L"Soubor seznamu se nepodařilo přejmenovat.");
			return;
		}
	}

	if (!isRenamedOnDisk)
	{
		//not saved yet: only the name changes, the save button creates the file
		std::error_code errorCode;
		if (std::filesystem::exists(filomena::getListFilePath(saveFolder, newName), errorCode))
		{
			showInfoMessage(L"Přejmenování selhalo", existsText);
			return;
		}
		m_hasUnsavedChanges = true;
	}

	listData->setName(newName);
	if (isRenamedOnDisk)
		rememberLastList(newName);
	m_sections.updateListName();
	closeRenameWindow();
}

void ListScreen::showInfoMessage(const std::wstring& header, const std::wstring& text, const std::wstring& secondLine)
{
	showMessageWindow(filomena::createInfoMessage(header, { text, secondLine }));
}

void ListScreen::onSetItemReference(const SetItemReferenceEvent& event)
{
	auto item = event.m_item.lock();
	if (!item)
		return; //deleted meanwhile

	auto listData = Filomena::getSafeListData();
	const bool hadReference = item->hasReference();
	switch (listData->setItemReference(item, event.m_referenceId))
	{
	case ListData::ReferenceResult::Set:
		break;
	case ListData::ReferenceResult::Cleared:
		if (!hadReference)
			return; //nothing changed
		break;
	case ListData::ReferenceResult::NotFound:
	case ListData::ReferenceResult::Cyclic:
		_ASSERT(false); //checked by the reference window; the list changed meanwhile
		showInfoMessage(L"Neplatný odkaz", L"Odkaz „" + toWide(event.m_referenceId) + L"“ nelze použít.");
		return;
	}

	recalculateValues();
	m_hasUnsavedChanges = true;
	updateAllHandlers();
}

void ListScreen::recalculateValues()
{
	Filomena::getSafeListData()->recalculateValues();
	showBrokenReferences();
}

void ListScreen::showBrokenReferences()
{
	auto listData = Filomena::getSafeListData();
	const auto brokenReferences = listData->takeBrokenReferences();
	if (brokenReferences.empty())
		return;

	const auto& first = brokenReferences.front();
	std::wstring place = L"List „" + toWide(listData->getName()) + L"“, sekce „" + toWide(first.m_sectionName)
		+ L"“, kategorie „" + toWide(first.m_categoryName) + L"“, položka č. " + std::to_wstring(first.m_itemNumber) + L".";
	if (brokenReferences.size() > 1)
		place += L" Další neplatné odkazy: " + std::to_wstring(brokenReferences.size() - 1) + L".";

	showInfoMessage(L"Neplatný odkaz",
		L"Odkazovaný prvek „" + toWide(first.m_referenceId) + L"“ už neexistuje, odkaz byl zrušen a hodnota položky je 0.", place);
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

