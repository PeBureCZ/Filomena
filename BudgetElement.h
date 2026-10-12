#pragma once

#include <string>


class BudgetElement
{
public:
	BudgetElement(std::string name);
	BudgetElement(BudgetElement&) = delete;
	BudgetElement(BudgetElement&&) = delete;
	BudgetElement& operator=(BudgetElement&) = delete;
	BudgetElement& operator=(BudgetElement&&) = delete;
	~BudgetElement() = default;

	[[nodiscard]] const std::string& getName() const { return m_name; }
	void setName(const std::string& name) { m_name = name; }

private:
	std::string m_name;
};

