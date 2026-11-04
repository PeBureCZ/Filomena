#pragma once

#include "MgeScreen.h"

#include <vector>
#include <memory>

#include "SectionHandler.h"
#include "CategoryHandler.h"
#include "ItemHandler.h"

class MgeFrame;
class MgeSizer;
class EditWindow;
struct OpenEditWindowEvent;
struct EditElementEvent;
struct DeleteElementEvent;

class ListScreen : public MgeScreen
{
public:
	ListScreen();

	virtual void initialize() noexcept;

private:

	void onOpenEditWindow(const OpenEditWindowEvent& event);
	void onEditElement(const EditElementEvent& event);
	void onDeleteElement(const DeleteElementEvent& event);
	void updateAllHandlers();

	SectionHandler m_sections;
	CategoryHandler m_categories;
	ItemHandler m_items;

	std::weak_ptr<EditWindow> m_editWindow;
};

