#pragma once

#include "GlobalEvents.h"

enum CustomEventType
{
    SectionEvent = MgeEventType::lastMgeReserved + 1
};

struct SectionButtonClickEvent
{
    SectionButtonClickEvent(uintptr_t id)
        : buttonId(id)
    {}
    MGE_EVENT_TYPE = SectionEvent;
	uintptr_t buttonId = 0;
};