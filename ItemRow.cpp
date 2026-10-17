#include "ItemRow.h"
#include "ListData.h"

void ItemRow::add(std::string item)
{
	auto listDataPtr = Filomena::getSafeListData();
	if (auto category = listDataPtr->getActiveCategory())
	{
		category->editElements().push_back(
			std::make_shared<BudgetElement>(std::move(item), BudgetElement::ElemendType::Item));
	}
}
