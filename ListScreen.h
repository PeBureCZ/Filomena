#pragma once

#include "MgeScreen.h"

#include <vector>
#include <memory>

#include "SectionHandler.h"
#include "CategoryHandler.h"
#include "ItemHandler.h"

class MgeFrame;
class MgeSizer;

class ListScreen : public MgeScreen
{
public:
	ListScreen() = default;

	virtual void initialize() noexcept;

private:

	SectionHandler m_sections;
	CategoryHandler m_categories;
	ItemHandler m_items;

};

