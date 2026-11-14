#pragma once
#include <vector>
#include <memory>
#include <string>

#include "MgeActor.h"
#include "ItemRow.h"
#include "SharedForHandlers.h"
#include "ListData.h"

class BudgetElement;
class AddItemWindow;
class MgeButton;
class MgeSizer;
class MgeTextFrame;
struct AcceptItemNameEvent;

class ItemHandler : public MgeActor
{
public: 
	ItemHandler();

	ItemHandler(ItemHandler&) = delete;
	ItemHandler(ItemHandler&&) = delete;
	ItemHandler& operator=(ItemHandler&) = delete;
	ItemHandler& operator=(ItemHandler&&) = delete;
	~ItemHandler();

	void addItemBar(std::shared_ptr<MgeSizer> contentPanelSizer);
	void updateAllRows();

private:

	void onResize();
	void makeLayout();

	void createNewItem(const std::string& value, const std::string& iconName, const std::string& description, const std::string& unit);
	void clearAllItems();
	void displayArrowButtons(bool visible);
	void createAddItemWindow();
	void onAcceptCreateItemEvent(const AcceptItemNameEvent& event);
	void onItemButtonRmbClick(uintptr_t buttonId);
	void setItemValues(const std::shared_ptr<BudgetElement>& category);
	/**empty row, or a row with one (empty) item button; the button content is set by setItemValues()*/
	std::shared_ptr<ItemRow> createNewRow(bool withItemButton);

	void recalculateItemsValue();

	[[nodiscard]] size_t getMaxItemsInRow() const;
	[[nodiscard]] size_t getMaxRow() const;
	/**height for item rows: the item sizer without the panel's top and bottom border*/
	[[nodiscard]] int getItemAreaHeight() const;
	[[nodiscard]] ISize getMaxItemSize() const;

	void onUpArrowClick();
	void onDownArrowClick();

	size_t m_firstVisibleItemRowIndex = 0;

	std::vector<std::shared_ptr<ItemRow>> m_itemRows;

	std::weak_ptr<AddItemWindow> m_itemAddWindow;
	std::weak_ptr<MgeSizer> m_parentSizer;
	std::weak_ptr<MgeTextFrame> m_sumText;

	std::shared_ptr<MgeSizer> m_itemsAndSumSizer;
	std::shared_ptr<MgeSizer> m_itemSizer;
	std::shared_ptr<MgeSizer> m_leftBar;
	std::shared_ptr<MgeButton> m_arrowUpBut;
	std::shared_ptr<MgeButton> m_arrowDownBut;

};

