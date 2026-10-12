#pragma once

#include <vector>
#include <memory>
#include <string>

#include "MgeActor.h"

class BudgetElement;
class MgeButton;
class MgeSizer;
class MgeFrame;
class AddCategoryWindow;

class CategoryHandler : public MgeActor
{
public:
	CategoryHandler();

	CategoryHandler(CategoryHandler&) = delete;
	CategoryHandler(CategoryHandler&&) = delete;
	CategoryHandler& operator=(CategoryHandler&) = delete;
	CategoryHandler& operator=(CategoryHandler&&) = delete;
	~CategoryHandler();

	void addLeftCategoryBar(std::shared_ptr<MgeSizer> contentPanelSizer);

private:

	void onResize();
	void updateAllCategoryButtons();
	void makeLayout();

	[[nodiscard]] ISize getMaxCategorySize() const;
	[[nodiscard]] size_t getMaxCategoryCount() const;

	void createNewCategory(const std::string& name);
	void createCategoryButton(const std::string& name);
	void displayArrowButtons(bool visible);
	void createCategoryWindow();
	void onAcceptCreateCategoryEvent(const std::string& newSectionName);

	void onUpArrowClick();
	void onDownArrowClick();

	size_t m_firstVisibleCategoryIndex = 0;

	struct CategoryElement
	{
		std::weak_ptr<MgeButton> button;
		std::weak_ptr<MgeFrame> buttonParentBorder;
	};

	std::vector<std::unique_ptr<BudgetElement>> m_categories;

	std::vector<CategoryElement> m_categoryGuiElements;

	std::weak_ptr<AddCategoryWindow> m_categoryAddWindow;

	std::weak_ptr<MgeSizer> m_parentSizer;
	std::shared_ptr<MgeSizer> m_categorySizer;
	std::shared_ptr<MgeSizer> m_leftBar;

	std::shared_ptr<MgeButton> m_arrowUpBut;
	std::shared_ptr<MgeButton> m_arrowDownBut;
};

