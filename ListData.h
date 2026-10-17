#pragma once
#include "MgeObject.h"

#include <vector>
#include <memory>
#include <optional>

#include "EventSystem.h"

class BudgetElement;

using PtrBudgetElement = std::shared_ptr<BudgetElement>;
using BudgetElements = std::vector<PtrBudgetElement>;

class ListData : MgeObject
{
public:
	ListData() = default;

	[[nodiscard]] BudgetElements& editElements() noexcept;
	[[nodiscard]] const BudgetElements& getElements() const noexcept;

	[[nodiscard]] std::optional<size_t> getActiveSectionIndex();
	[[nodiscard]] PtrBudgetElement getActiveSection();
	[[nodiscard]] PtrBudgetElement getActiveCategory();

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

};

namespace Filomena
{
	using FList = std::shared_ptr<ListData>;
	std::shared_ptr<ListData> getSafeListData();
}

