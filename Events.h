#pragma once

#include "GlobalEvents.h"

#include <string>
#include <memory>

class BudgetElement;

enum CustomEventType
{
    AcceptSectionName = MgeEventType::lastMgeReserved + 1,
    AcceptCategoryName,
    AcceptItemName,
    UpdateCategories,
    UpdateItems,
    ItemRmbClick,
    OpenEditWindow,
    EditElement,
    DeleteElement,
    SaveListRequest,
    OpenListScreen,
    LeaveListRequest,
    OpenMainScreen,
    OpenRenameListWindow,
    RenameList,
    ShowInfoMessage,
    SetItemReference,
};

//a handler asks ListScreen to show a "Rozumím" message (ListScreen keeps one message window at a time)
struct ShowInfoMessageEvent
{
    ShowInfoMessageEvent(const std::wstring& header, const std::wstring& text, const std::wstring& secondLine = std::wstring())
        : m_header(header), m_text(text), m_secondLine(secondLine)
    {
    }
    MGE_EVENT_TYPE = ShowInfoMessage;
    std::wstring m_header;
    std::wstring m_text;
    std::wstring m_secondLine; //empty == one line
};

//accepted in the item ReferenceWindow (already checked by ListData::checkItemReference()): ListScreen sets / removes the reference
struct SetItemReferenceEvent
{
    SetItemReferenceEvent(std::weak_ptr<BudgetElement> item, const std::string& referenceId)
        : m_item(std::move(item)), m_referenceId(referenceId)
    {
    }
    MGE_EVENT_TYPE = SetItemReference;
    std::weak_ptr<BudgetElement> m_item;
    std::string m_referenceId; //empty == remove the reference
};

struct ItemButtonRmbClickEvent
{
    ItemButtonRmbClickEvent(uintptr_t id)
        : buttonId(id)
    {
    }
    MGE_EVENT_TYPE = ItemRmbClick;
    uintptr_t buttonId = 0;
};

struct OpenEditWindowEvent
{
    OpenEditWindowEvent(std::weak_ptr<BudgetElement> element)
        : m_element(std::move(element))
    {
    }
    MGE_EVENT_TYPE = OpenEditWindow;
    std::weak_ptr<BudgetElement> m_element; //section, category or item
};

struct EditElementEvent
{
    EditElementEvent(std::weak_ptr<BudgetElement> element, const std::string& value_utf8, const std::string& iconName, const std::string& description_utf8,
        const std::string& unit_utf8)
        : m_element(std::move(element)), m_value(value_utf8), m_iconName(iconName), m_description(description_utf8), m_unit(unit_utf8)
    {
    }
    MGE_EVENT_TYPE = EditElement;
    std::weak_ptr<BudgetElement> m_element;
    std::string m_value; //utf8, empty for sections and categories
    std::string m_iconName;
    std::string m_description; //utf8, the name of a section / category
    std::string m_unit; //utf8, empty == no unit (always for sections and categories)
};

struct DeleteElementEvent
{
    DeleteElementEvent(std::weak_ptr<BudgetElement> element)
        : m_element(std::move(element))
    {
    }
    MGE_EVENT_TYPE = DeleteElement;
    std::weak_ptr<BudgetElement> m_element;
};

//save button: ListScreen saves the list
struct SaveListRequestEvent
{
    SaveListRequestEvent() = default;
    MGE_EVENT_TYPE = SaveListRequest;
};

//click on the list name in the top bar
struct OpenRenameListWindowEvent
{
    OpenRenameListWindowEvent() = default;
    MGE_EVENT_TYPE = OpenRenameListWindow;
};

//accepted in RenameListWindow, the name is trimmed but not checked yet (ListScreen checks it and the file)
struct RenameListEvent
{
    explicit RenameListEvent(const std::string& name_utf8)
        : m_name(name_utf8)
    {
    }
    MGE_EVENT_TYPE = RenameList;
    std::string m_name; //utf8
};

//add windows: m_id = the id the add window created (ListData::createUniqueId()), it may have been copied already

struct AcceptSectionNameEvent
{
    AcceptSectionNameEvent(const std::string& sectionName_utf8, const std::string& iconName, const std::string& id)
        : m_sectionName(sectionName_utf8), m_iconName(iconName), m_id(id)
    {}
    MGE_EVENT_TYPE = AcceptSectionName;
    std::string m_sectionName; //utf8
    std::string m_iconName;
    std::string m_id;
};

struct AcceptCategoryNameEvent
{
    AcceptCategoryNameEvent(const std::string& categoryName_utf8, const std::string& iconName, const std::string& id)
        : m_categoryName(categoryName_utf8), m_iconName(iconName), m_id(id)
    {
    }
    MGE_EVENT_TYPE = AcceptCategoryName;
    std::string m_categoryName; //utf8
    std::string m_iconName;
    std::string m_id;
};

struct AcceptItemNameEvent
{
    AcceptItemNameEvent(const std::string& itemName_utf8, const std::string& iconName, const std::string& description_utf8, const std::string& unit_utf8,
        const std::string& id, const std::string& referenceId)
        : m_itemName(itemName_utf8), m_iconName(iconName), m_description(description_utf8), m_unit(unit_utf8), m_id(id), m_referenceId(referenceId)
    {
    }
    MGE_EVENT_TYPE = AcceptItemName;
    std::string m_itemName; //utf8 value, empty with a reference
    std::string m_iconName;
    std::string m_description; //utf8, may be empty
    std::string m_unit; //utf8, empty == no unit
    std::string m_id;
    std::string m_referenceId; //empty == no reference (checked by ListData::checkNewItemReference())
};

struct UpdateCategoriesEvent
{
    UpdateCategoriesEvent() = default;
    MGE_EVENT_TYPE = UpdateCategories;
};

struct UpdateItemsEvent
{
    UpdateItemsEvent() = default;
    MGE_EVENT_TYPE = UpdateItems;
};

//which list the ListScreen opens
enum class ListToOpen
{
    Last, //Settings::getLastListName(), a new list when it has no save
    New, //always a new empty list (no file until the save button)
};

//main screen buttons "Otevřít poslední list" / "Otevřít nový list"
struct OpenListScreenEvent
{
    explicit OpenListScreenEvent(ListToOpen listToOpen)
        : m_listToOpen(listToOpen)
    {
    }
    MGE_EVENT_TYPE = OpenListScreen;
    ListToOpen m_listToOpen;
};

struct LeaveListRequestEvent
{
    LeaveListRequestEvent() = default;
    MGE_EVENT_TYPE = LeaveListRequest;
};

struct OpenMainScreenEvent
{
    OpenMainScreenEvent() = default;
    MGE_EVENT_TYPE = OpenMainScreen;
};