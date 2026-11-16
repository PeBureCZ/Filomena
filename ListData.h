#pragma once
#include "MgeObject.h"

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

};

namespace Filomena
{
	using FList = std::shared_ptr<ListData>;
	std::shared_ptr<ListData> getSafeListData();
}

