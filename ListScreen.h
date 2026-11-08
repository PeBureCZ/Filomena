#pragma once

#include "MgeScreen.h"

#include <functional>
#include <vector>
#include <memory>
#include <string>

#include "SectionHandler.h"
#include "CategoryHandler.h"
#include "ItemHandler.h"

class MgeFrame;
class MgeSizer;
class EditWindow;
class MgeMessageWindow;
struct OpenEditWindowEvent;
struct EditElementEvent;
struct DeleteElementEvent;
struct DataSavedEvent;

class ListScreen : public MgeScreen
{
public:
	ListScreen();

	virtual void initialize() noexcept;

	/**true after any add / edit / delete since the last successful save (or load)*/
	[[nodiscard]] bool hasUnsavedChanges() const noexcept;
	/**asks the user whether to close the app without saving; onConfirmClose is called on "Ano"*/
	void openCloseConfirmation(std::function<void()> onConfirmClose);

private:

	void onOpenEditWindow(const OpenEditWindowEvent& event);
	void onEditElement(const EditElementEvent& event);
	void onDeleteElement(const DeleteElementEvent& event);
	void onDataSaved(const DataSavedEvent& event);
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
	bool m_hasUnsavedChanges = false;
};

