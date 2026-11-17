#pragma once

#include "MgeScreen.h"

#include <functional>
#include <vector>
#include <memory>
#include <string>

#include "SectionHandler.h"
#include "CategoryHandler.h"
#include "ItemHandler.h"
#include "Events.h"

class MgeFrame;
class MgeSizer;
class EditWindow;
class MgeMessageWindow;
struct OpenEditWindowEvent;
struct EditElementEvent;
struct DeleteElementEvent;
struct RenameListEvent;
class RenameListWindow;
class ListData;

class ListScreen : public MgeScreen
{
public:
	explicit ListScreen(ListToOpen listToOpen);

	virtual void initialize() noexcept;

	/**true after any add / edit / delete since the last successful save (or load)*/
	[[nodiscard]] bool hasUnsavedChanges() const noexcept;
	/**asks the user whether to close the app without saving; onConfirmClose is called on "Ano"*/
	void openCloseConfirmation(std::function<void()> onConfirmClose);

private:

	void onOpenEditWindow(const OpenEditWindowEvent& event);
	void onEditElement(const EditElementEvent& event);
	void onDeleteElement(const DeleteElementEvent& event);
	/**save button: writes "<Saves>\<list name>.json", refuses to overwrite another list's file*/
	void onSaveRequest();
	/**click on the list name: one RenameListWindow at a time*/
	void onOpenRenameListWindow();
	/**renames the list and its file (when it exists); a clash / error shows a message and keeps the window open*/
	void onRenameList(const RenameListEvent& event);
	/**list from Settings::getLastListName() (when it exists), otherwise createNewList()*/
	[[nodiscard]] std::shared_ptr<ListData> loadLastList();
	/**empty list named filomena::getDefaultListName(); no file until the save button*/
	[[nodiscard]] static std::shared_ptr<ListData> createNewList();
	/**stores the name as the last list and writes config.json*/
	static void rememberLastList(const std::string& listName_utf8);
	void showInfoMessage(const std::wstring& header, const std::wstring& text, const std::wstring& secondLine = std::wstring());
	void onSetItemReference(const SetItemReferenceEvent& event);
	void recalculateValues();
	void showBrokenReferences();
	/**exit button: back to the main screen, asks first when there are unsaved changes*/
	void onLeaveListRequest();
	/**Ano calls onConfirm, Ne keeps the list*/
	void openUnsavedChangesConfirmation(const std::wstring& question, std::function<void()> onConfirm);
	void updateAllHandlers();
	/**only one message window at a time: closes the previous one*/
	void showMessageWindow(std::shared_ptr<MgeMessageWindow>&& messageWindow);

	SectionHandler m_sections;
	CategoryHandler m_categories;
	ItemHandler m_items;

	std::weak_ptr<EditWindow> m_editWindow;
	std::weak_ptr<MgeMessageWindow> m_messageWindow;
	std::weak_ptr<RenameListWindow> m_renameListWindow;
	ListToOpen m_listToOpen;
	bool m_hasUnsavedChanges = false;
	bool m_hasSaveFile = false; //the list was loaded from / saved to "<Saves>\<list name>.json"
};

