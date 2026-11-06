#pragma once

#include "GlobalEvents.h"

#include <string>
#include <memory>

class BudgetElement;

enum CustomEventType
{
    SectionEvent = MgeEventType::lastMgeReserved + 1,
    AcceptSectionName,
    AcceptCategoryName,
    AcceptItemName,
    UpdateCategories,
    UpdateItems,
    CategoryClick,
    ItemClick,
    ItemRmbClick,
    OpenEditWindow,
    EditElement,
    DeleteElement,
    DataSaved,
};

struct SectionButtonClickEvent
{
    SectionButtonClickEvent(uintptr_t id)
        : buttonId(id)
    {}
    MGE_EVENT_TYPE = SectionEvent;
	uintptr_t buttonId = 0;
};

struct CategoryButtonClickEvent
{
    CategoryButtonClickEvent(uintptr_t id)
        : buttonId(id)
    {
    }
    MGE_EVENT_TYPE = CategoryClick;
    uintptr_t buttonId = 0;
};

struct ItemButtonClickEvent
{
    ItemButtonClickEvent(uintptr_t id)
        : buttonId(id)
    {
    }
    MGE_EVENT_TYPE = ItemClick;
    uintptr_t buttonId = 0;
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
    EditElementEvent(std::weak_ptr<BudgetElement> element, const std::string& value_utf8, const std::string& iconName, const std::string& description_utf8)
        : m_element(std::move(element)), m_value(value_utf8), m_iconName(iconName), m_description(description_utf8)
    {
    }
    MGE_EVENT_TYPE = EditElement;
    std::weak_ptr<BudgetElement> m_element;
    std::string m_value; //utf8
    std::string m_iconName;
    std::string m_description; //utf8, empty for sections and categories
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

//result of the save button
struct DataSavedEvent
{
    explicit DataSavedEvent(bool isSaved)
        : m_isSaved(isSaved)
    {
    }
    MGE_EVENT_TYPE = DataSaved;
    bool m_isSaved = false;
};

struct AcceptSectionNameEvent
{
    AcceptSectionNameEvent(const std::string& sectionName_utf8, const std::string& iconName)
        : m_sectionName(sectionName_utf8), m_iconName(iconName)
    {}
    MGE_EVENT_TYPE = AcceptSectionName;
    std::string m_sectionName; //utf8
    std::string m_iconName;
};

struct AcceptCategoryNameEvent
{
    AcceptCategoryNameEvent(const std::string& categoryName_utf8, const std::string& iconName)
        : m_categoryName(categoryName_utf8), m_iconName(iconName)
    {
    }
    MGE_EVENT_TYPE = AcceptCategoryName;
    std::string m_categoryName; //utf8
    std::string m_iconName;
};

struct AcceptItemNameEvent
{
    AcceptItemNameEvent(const std::string& itemName_utf8, const std::string& iconName, const std::string& description_utf8)
        : m_itemName(itemName_utf8), m_iconName(iconName), m_description(description_utf8)
    {
    }
    MGE_EVENT_TYPE = AcceptItemName;
    std::string m_itemName; //utf8
    std::string m_iconName;
    std::string m_description; //utf8, may be empty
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