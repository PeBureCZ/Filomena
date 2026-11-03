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

	BudgetElement(std::string name, BudgetElement::ElemendType type = BudgetElement::ElemendType::Unknow, const std::string& iconName = "");
	BudgetElement(BudgetElement&) = delete;
	BudgetElement(BudgetElement&& other) noexcept;
	BudgetElement& operator=(BudgetElement&) = delete;
	BudgetElement& operator=(BudgetElement&& other) noexcept;
	~BudgetElement() = default;

	[[nodiscard]] const std::string& getValue() const { return m_value; }
	void setValue(const std::string& name) { m_value = name; }

	/**image name without extension (in the default image folder), empty == default icon*/
	[[nodiscard]] const std::string& getIconName() const { return m_iconName; }
	void setIconName(const std::string& iconName) { m_iconName = iconName; }

	[[nodiscard]] const std::string& getDescription() const { return m_description; }
	void setDescription(const std::string& description);

	[[nodiscard]] size_t size();
	[[nodiscard]] std::vector<std::shared_ptr<BudgetElement>>& editElements();
	[[nodiscard]] const std::vector<std::shared_ptr<BudgetElement>>& getElements() const;
	[[nodiscard]] std::shared_ptr<BudgetElement> getActiveElement() const noexcept;
	[[nodiscard]] std::optional<size_t> getActiveElementIndex() const noexcept;
	void setActiveElement(size_t index);

private:
	std::string m_value;
	std::string m_iconName; //empty == default icon
	std::string m_description;
	ElemendType m_type = ElemendType::Unknow;
	std::optional<size_t> m_activeElement = std::nullopt;

	std::vector<std::shared_ptr<BudgetElement>> m_elements;
};

