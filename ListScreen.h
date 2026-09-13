#pragma once

#include "MgeScreen.h"

#include <vector>
#include <memory>

#include "SectionHandler.h"
#include "CategoryHandler.h"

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

	std::shared_ptr<MgeSizer> itemsAndSumSizer;
};

