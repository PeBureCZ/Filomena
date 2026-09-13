#pragma once

#include "MgeScreen.h"

#include <vector>
#include <memory>

#include "SectionHandler.h"

class MgeFrame;
class MgeSizer;

class ListScreen : public MgeScreen
{
public:
	ListScreen() = default;

	virtual void initialize() noexcept;

private:

	void addCategoryButton(const std::string& textOnBut);

	SectionHandler m_sections;

	std::shared_ptr<MgeSizer> itemsAndSumSizer;
	std::shared_ptr<MgeSizer> categorySizer;
};

