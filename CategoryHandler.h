#pragma once

#include <vector>
#include <memory>
#include <string>

#include "MgeActor.h"

class MgeButton;
class MgeSizer;

class CategoryHandler : public MgeActor
{
public:
	CategoryHandler();

	CategoryHandler(CategoryHandler&) = delete;
	CategoryHandler(CategoryHandler&&) = delete;
	CategoryHandler& operator=(CategoryHandler&) = delete;
	CategoryHandler& operator=(CategoryHandler&&) = delete;
	~CategoryHandler() = default;

	void addCategoryButton();
	void addLeftCategoryBar(std::shared_ptr<MgeSizer> contentPanelSizer);

private:

	void onResize();

	std::weak_ptr<MgeSizer> m_parentSizer;
	std::shared_ptr<MgeSizer> m_categorySizer;
	std::shared_ptr<MgeSizer> m_leftBar;
};

