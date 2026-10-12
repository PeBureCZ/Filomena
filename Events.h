#pragma once

#include "GlobalEvents.h"

#include <string>

enum CustomEventType
{
    SectionEvent = MgeEventType::lastMgeReserved + 1,
    AcceptSectionName,
    AcceptCategoryName,
};

struct SectionButtonClickEvent
{
    SectionButtonClickEvent(uintptr_t id)
        : buttonId(id)
    {}
    MGE_EVENT_TYPE = SectionEvent;
	uintptr_t buttonId = 0;
};

struct AcceptSectionNameEvent
{
    AcceptSectionNameEvent(const std::string& sectionName_utf8)
        : m_sectionName(sectionName_utf8)
    {}
    MGE_EVENT_TYPE = AcceptSectionName;
    std::string m_sectionName; //utf8
};

struct AcceptCategoryNameEvent
{
    AcceptCategoryNameEvent(const std::string& categoryName_utf8)
        : m_categoryName(categoryName_utf8)
    {
    }
    MGE_EVENT_TYPE = AcceptCategoryName;
    std::string m_categoryName; //utf8
};