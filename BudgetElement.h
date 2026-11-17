#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <optional>

class ListData;

class BudgetElement
{
public:

	enum class ElementType : int
	{
		Unknow = -1,
		Section,
		Category,
		Item
	};

	BudgetElement(std::string text, BudgetElement::ElementType type = BudgetElement::ElementType::Unknow, const std::string& iconName = "");
	BudgetElement(BudgetElement&) = delete;
	BudgetElement(BudgetElement&& other) noexcept;
	BudgetElement& operator=(BudgetElement&) = delete;
	BudgetElement& operator=(BudgetElement&& other) noexcept;
	~BudgetElement() = default;

	[[nodiscard]] const std::string& getValue() const { return m_value; }
	void setValue(const std::string& value) { m_value = value; }
	double recalculateValue();

	/**unique id in the list (filomena::isValidReferenceId()), assigned by ListData::ensureUniqueIds(); empty == not assigned yet*/
	[[nodiscard]] const std::string& getId() const noexcept { return m_id; }
	void setId(const std::string& id) { m_id = id; }

	//references: only an item can reference another element (ListData::setItemReference()), any element can be referenced
	/**id of the referenced element, empty == no reference (items only)*/
	[[nodiscard]] const std::string& getReferenceId() const noexcept { return m_referenceId; }
	[[nodiscard]] bool hasReference() const noexcept { return !m_referenceId.empty(); }
	/**loading only: the reference id without its target, linked later by ListData::resolveReferences() (otherwise use ListData::setItemReference())*/
	void setUnresolvedReferenceId(const std::string& id);
	/**referenced element, nullptr == no reference / not resolved / deleted*/
	[[nodiscard]] std::shared_ptr<BudgetElement> getReferenceTarget() const noexcept { return m_referenceTarget.lock(); }
	/**items that reference this element (still alive)*/
	[[nodiscard]] std::vector<std::shared_ptr<BudgetElement>> getReferencingItems() const;

	/**icon image name without extension (in <exe>\Icons), empty == default icon*/
	[[nodiscard]] const std::string& getIconName() const { return m_iconName; }
	void setIconName(const std::string& iconName) { m_iconName = iconName; }

	[[nodiscard]] const std::string& getDescription() const { return m_description; }
	void setDescription(const std::string& description);

	/**unit shown after an item value ("Kč"), empty == no unit; only items have a unit*/
	[[nodiscard]] const std::string& getUnit() const { return m_unit; }
	void setUnit(const std::string& unit);

	[[nodiscard]] ElementType getType() const noexcept { return m_type; }

	[[nodiscard]] size_t size();
	[[nodiscard]] std::vector<std::shared_ptr<BudgetElement>>& editElements();
	[[nodiscard]] const std::vector<std::shared_ptr<BudgetElement>>& getElements() const;
	[[nodiscard]] std::shared_ptr<BudgetElement> getActiveElement() const noexcept;
	[[nodiscard]] std::optional<size_t> getActiveElementIndex() const noexcept;
	void setActiveElement(size_t index);
	/**removes the element (with all its children) from the direct children, or from any nesting level when allowRecursive,
	the active index is kept on the same element, false when not found*/
	[[nodiscard]] bool removeElement(const std::shared_ptr<BudgetElement>& element, bool allowRecursive = true);
	/**removes the direct child at the index (with all its children), the active index is kept on the same element, false when out of range*/
	[[nodiscard]] bool removeElement(size_t index);

private:
	friend class ListData; //links references, runs the calculation passes

	std::string m_value; //item: typed (or referenced), section / category: total
	std::string m_id;
	std::string m_iconName; //empty == default icon
	std::string m_description;
	std::string m_unit; //empty == no unit
	ElementType m_type = ElementType::Unknow;
	std::optional<size_t> m_activeElement = std::nullopt;

	std::string m_referenceId; // use item only, empty == no reference
	std::weak_ptr<BudgetElement> m_referenceTarget; //resolved m_referenceId
	std::vector<std::weak_ptr<BudgetElement>> m_referencingItems; //reverse direction of m_referenceTarget

	//one calculation pass (calculate()): every element is calculated once, a reference reuses the result
	double m_number = 0.0; //m_value as a number after the last calculation
	uint64_t m_calculationPass = 0;
	uint64_t m_inListPass = 0; //ListData::recalculateValues() marks the elements still in the list
	bool m_isCalculating = false; //cycle guard

	std::vector<std::shared_ptr<BudgetElement>> m_elements;

	[[nodiscard]] static uint64_t startCalculationPass() noexcept;
	double calculate(uint64_t pass);
	/**sets the reference and the reverse link in the target; an empty id / nullptr target only removes the reference*/
	static void linkReference(const std::shared_ptr<BudgetElement>& item, const std::string& id, const std::shared_ptr<BudgetElement>& target);
};

namespace filomena
{
	/**value text of a total (section / category / list): decimal comma, at most Settings::getValueMaxDecimals() decimals, no trailing zeros*/
	[[nodiscard]] std::string formatTotalValue(double total);
	/**value text an item can keep as typed: the Settings separator (comma when both are allowed), at most Settings::getValueMaxDecimals() decimals*/
	[[nodiscard]] std::string formatItemValue(double value);
}
