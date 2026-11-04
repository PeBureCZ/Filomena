#pragma once

#include <vector>
#include <memory>
#include <string>

#include "MgeActor.h"
#include "SharedForHandlers.h"

class BudgetElement;
class MgeButton;
class MgeSizer;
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
	void updateAllCategoryButtons();

private:

	void onResize();
	void makeLayout();

	[[nodiscard]] ISize getMaxCategorySize() const;
	[[nodiscard]] size_t getMaxCategoryCount() const;

	void createNewCategory(const std::string& name, const std::string& iconName);
	void createCategoryButton(const std::string& name);
	void displayArrowButtons(bool visible);
	void createCategoryWindow();
	void onAcceptCreateCategoryEvent(const std::string& newCategoryName, const std::string& iconName);

	void onCategoryButtonLmbClick(uintptr_t buttonId);
	void onCategoryButtonRmbClick(uintptr_t buttonId);
	void onUpArrowClick();
	void onDownArrowClick();
	void resetActiveButton();

	size_t m_firstVisibleCategoryIndex = 0;

	std::vector<BudgetGuiElement> m_categoryGuiElements;

	std::weak_ptr<AddCategoryWindow> m_categoryAddWindow;

	std::weak_ptr<MgeButton> m_activeCategoryButton;
	std::weak_ptr<MgeSizer> m_parentSizer;
	std::shared_ptr<MgeSizer> m_categorySizer;
	std::shared_ptr<MgeSizer> m_leftBar;

	std::shared_ptr<MgeButton> m_arrowUpBut;
	std::shared_ptr<MgeButton> m_arrowDownBut;
};

