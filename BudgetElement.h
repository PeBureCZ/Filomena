#pragma once

#include <string>
#include <vector>
#include <memory>
#include <optional>

class BudgetElement
{
public:

	enum class ElemendType : int
	{
		Unknow = -1,
		Section,
		Category,
		Item
	};

	BudgetElement(std::string name, BudgetElement::ElemendType type = BudgetElement::ElemendType::Unknow);
	BudgetElement(BudgetElement&) = delete;
	BudgetElement(BudgetElement&& other);
	BudgetElement& operator=(BudgetElement&) = delete;
	BudgetElement& operator=(BudgetElement&& other);
	~BudgetElement() = default;

	[[nodiscard]] const std::string& getName() const { return m_name; }
	void setName(const std::string& name) { m_name = name; }

	[[nodiscard]] size_t size();
	[[nodiscard]] std::vector<std::shared_ptr<BudgetElement>>& editElements();
	[[nodiscard]] const std::vector<std::shared_ptr<BudgetElement>>& getElements() const;
	[[nodiscard]] std::shared_ptr<BudgetElement> getActiveElement() const noexcept;
	[[nodiscard]] std::optional<size_t> getActiveElementIndex() const noexcept;
	void setActiveElement(size_t index);

private:
	std::string m_name;
	ElemendType m_type = ElemendType::Unknow;
	std::optional<size_t> m_activeElement = std::nullopt;

	std::vector<std::shared_ptr<BudgetElement>> m_elements;
};

