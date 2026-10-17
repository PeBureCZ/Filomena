#pragma once
#include "MgeSizer.h"

#include <vector>
#include <utility>

#include "BudgetElement.h"
#include "SharedForHandlers.h"

class BudgetElement;

class ItemRow : public MgeSizer
{
public:
	template<typename... Args> 
	explicit ItemRow(Args&&... args)
		: MgeSizer(SizerType::HORIZONTAL)
	{
		(add(std::forward<Args>(args)), ...);
	}

private:

	void add(std::string item);

	std::vector<BudgetGuiElement> m_itemGuiElements;
};

