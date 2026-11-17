#pragma once
#include "MgeObject.h"

#include <cstdint>
#include <vector>
#include <memory>
#include <optional>
#include <string>

#include "EventSystem.h"

class BudgetElement;

using PtrBudgetElement = std::shared_ptr<BudgetElement>;
using BudgetElements = std::vector<PtrBudgetElement>;

class ListData : MgeObject
{
public:
	ListData() = default;

	static void loadList(std::shared_ptr<ListData> newListData);

	/**name of the list == file name of its save (without the extension), UTF-8*/
	[[nodiscard]] const std::string& getName() const noexcept;
	void setName(const std::string& newName_utf8);

	/**total of all sections as text (formatTotalValue()), set by recalculateValues(); not shown anywhere yet*/
	[[nodiscard]] const std::string& getValue() const noexcept;
	/**assigns missing ids (ensureUniqueIds()), breaks references whose target is no longer in the list (value "0", reported by
	takeBrokenReferences()), then recalculates the totals of all categories, sections and the list; call after every value / structure change*/
	void recalculateValues();

	/**unique id of the list (offered for references from other lists in the future), empty until ensureUniqueIds()*/
	[[nodiscard]] const std::string& getListId() const noexcept;
	void setListId(const std::string& id);
	/**gives a new unique id to the list and every element without a valid one, or with an id already used in the list*/
	void ensureUniqueIds();
	/**element (section / category / item) with the id, nullptr when none*/
	[[nodiscard]] PtrBudgetElement findElementById(const std::string& id) const;

	enum class ReferenceResult
	{
		Set,
		Cleared, //empty id
		NotFound, //no element with the id (also an invalid id)
		Cyclic, //the target contains / references the item (also the item itself and the list)
	};
	/**sets (empty id: removes) the reference of an item; on Set / Cleared call recalculateValues();
	a removed reference keeps the last referenced value as the item's own value*/
	[[nodiscard]] ReferenceResult setItemReference(const PtrBudgetElement& item, const std::string& id);
	/**what setItemReference() would return, changes nothing*/
	[[nodiscard]] ReferenceResult checkItemReference(const PtrBudgetElement& item, const std::string& id) const;
	/**checkItemReference() for an item not added yet, which will be added into the active category*/
	[[nodiscard]] ReferenceResult checkNewItemReference(const std::string& id);
	/**valid id not used by the list or any element (for an element still in its add window)*/
	[[nodiscard]] std::string createUniqueId() const;
	/**links the loaded references (ids only) to their targets; an unknown / cyclic one stays unresolved -> broken by recalculateValues()*/
	void resolveReferences();

	/**item whose referenced element is gone; its reference was removed and its value set to "0"*/
	struct BrokenReference
	{
		std::string m_sectionName;
		std::string m_categoryName;
		size_t m_itemNumber = 0; //1-based position in its category
		std::string m_referenceId;
	};
	/**broken references found by recalculateValues() since the last call*/
	[[nodiscard]] std::vector<BrokenReference> takeBrokenReferences();

	[[nodiscard]] BudgetElements& editElements() noexcept;
	[[nodiscard]] const BudgetElements& getElements() const noexcept;

	[[nodiscard]] PtrBudgetElement getActiveSection();
	[[nodiscard]] PtrBudgetElement getActiveCategory();

	[[nodiscard]] std::optional<size_t> getActiveSectionIndex();
	[[nodiscard]] std::optional<size_t> getActiveCategoryIndex();


	void addSection(const std::string& name, const std::string& iconName);
	/**removes a section, or also a category / item when allowRecursive (with all its children),
	the active section index is kept on the same section, false when not found*/
	[[nodiscard]] bool removeElement(const PtrBudgetElement& element, bool allowRecursive = true);
	/**removes the section at the index (with all its categories and items), the active section index is kept on the same section,
	false when out of range*/
	[[nodiscard]] bool removeElement(size_t index);

	void setActiveSection(size_t sectionIndex);
	void setActiveCategory(size_t categoryIndex);

private:

	template <typename Event>
	void sendEvent(Event&& ev)
	{
		getEventSystem().pushEvent(std::move(ev));
	}

	template <typename Event, typename Function>
	void bindEvent(Function&& fce)
	{
		eventsLifeTimeObserver.addToken<Event>(std::forward<Function>(fce));
	}

	ObserverTokens eventsLifeTimeObserver;
	std::optional<size_t> activeSectionIndex = std::nullopt;
	BudgetElements m_sections;
	std::string m_name;
	std::string m_value; //total of all sections
	std::string m_id;
	std::vector<BrokenReference> m_brokenReferences;

	/**calls function for every section, category and item (parents before children);
	a function returning bool stops the walk by returning false (then returns false), a void one visits everything*/
	template <typename Function>
	bool forEachElement(Function&& function) const;
	/**true when the value of target depends on item (target is the item, contains it or references it, also indirectly)*/
	[[nodiscard]] static bool dependsOn(const BudgetElement& target, const BudgetElement& item);
	void breakInvalidReferences(uint64_t pass);
};

namespace Filomena
{
	using FList = std::shared_ptr<ListData>;
	std::shared_ptr<ListData> getSafeListData();
}

