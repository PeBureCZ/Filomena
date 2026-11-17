#include "BudgetElement.h"

#include <algorithm>
#include <utility>

#include "GlobalFunctions.h"

#include "ListData.h"
#include "Settings.h"

std::string filomena::formatTotalValue(double total)
{
	return mgeCore::formatNumber(total, mgeCore::DecimalSeparator::Comma, Filomena::Settings::getValueMaxDecimals());
}

std::string filomena::formatItemValue(double value)
{
	const auto separator = (Filomena::Settings::getItemValueSeparator() == mgeCore::DecimalSeparator::Dot)
		? mgeCore::DecimalSeparator::Dot
		: mgeCore::DecimalSeparator::Comma;
	return mgeCore::formatNumber(value, separator, Filomena::Settings::getValueMaxDecimals());
}

BudgetElement::BudgetElement(std::string text, BudgetElement::ElementType type, const std::string& iconName)
	: m_iconName(iconName), m_type(type)
{
	_ASSERT(m_type != ElementType::Unknow);
	if (m_type == ElementType::Item)
		m_value = std::move(text);
	else
		m_description = std::move(text); //section / category name
}

BudgetElement& BudgetElement::operator=(BudgetElement&& other) noexcept
{
	if (this == &other)
		return *this;

	this->m_value = std::move(other.m_value);
	this->m_id = std::move(other.m_id);
	this->m_iconName = std::move(other.m_iconName);
	this->m_description = std::move(other.m_description);
	this->m_unit = std::move(other.m_unit);
	this->m_type = other.m_type;
	this->m_activeElement = std::exchange(other.m_activeElement, std::nullopt);
	this->m_referenceId = std::move(other.m_referenceId);
	this->m_referenceTarget = std::move(other.m_referenceTarget);
	this->m_referencingItems = std::move(other.m_referencingItems);
	this->m_number = other.m_number;
	this->m_elements = std::move(other.m_elements);
	_ASSERT(m_type != ElementType::Unknow);
	return *this;
}

BudgetElement::BudgetElement(BudgetElement&& other) noexcept
	: m_value(std::move(other.m_value)), m_id(std::move(other.m_id)), m_iconName(std::move(other.m_iconName))
	, m_description(std::move(other.m_description)), m_unit(std::move(other.m_unit)), m_type(other.m_type)
	, m_activeElement(std::exchange(other.m_activeElement, std::nullopt))
	, m_referenceId(std::move(other.m_referenceId)), m_referenceTarget(std::move(other.m_referenceTarget))
	, m_referencingItems(std::move(other.m_referencingItems)), m_number(other.m_number)
	, m_elements(std::move(other.m_elements))
{
	_ASSERT(m_type != ElementType::Unknow);
}

void BudgetElement::setDescription(const std::string& description)
{
	m_description = description;
}

void BudgetElement::setUnit(const std::string& unit)
{
	_ASSERT(m_type == ElementType::Item || unit.empty()); //only items have a unit
	m_unit = unit;
}

std::vector<std::shared_ptr<BudgetElement>> BudgetElement::getReferencingItems() const
{
	std::vector<std::shared_ptr<BudgetElement>> items;
	for (const auto& weakItem : m_referencingItems)
	{
		if (auto item = weakItem.lock())
			items.push_back(std::move(item));
	}
	return items;
}

void BudgetElement::setUnresolvedReferenceId(const std::string& id)
{
	_ASSERT(m_type == ElementType::Item && m_referenceTarget.expired()); //only items, only before resolveReferences()
	m_referenceId = id;
}

double BudgetElement::recalculateValue()
{
	return calculate(startCalculationPass());
}

uint64_t BudgetElement::startCalculationPass() noexcept
{
	static uint64_t lastPass = 0;
	return ++lastPass;
}

double BudgetElement::calculate(uint64_t pass)
{
	if (m_calculationPass == pass)
	{
		_ASSERT(!m_isCalculating); //reference cycle: ListData never links one
		return (m_isCalculating) ? 0.0 : m_number;
	}

	m_calculationPass = pass;
	m_isCalculating = true;
	double number = 0.0;
	if (m_type == ElementType::Item)
	{
		auto target = m_referenceTarget.lock();
		if (hasReference() && target)
		{
			number = target->calculate(pass);
			m_value = target->m_value;
		}
		else
			number = mgeCore::fromStringToDouble(m_value, Filomena::Settings::getItemValueSeparator());
	}
	else
	{
		for (const auto& element : m_elements)
		{
			_ASSERT(element);
			if (element)
				number += element->calculate(pass);
		}
		m_value = filomena::formatTotalValue(number);
	}
	m_number = number;
	m_isCalculating = false;
	return number;
}

void BudgetElement::linkReference(const std::shared_ptr<BudgetElement>& item, const std::string& id, const std::shared_ptr<BudgetElement>& target)
{
	_ASSERT(item && item->m_type == ElementType::Item);
	if (!item || item->m_type != ElementType::Item)
		return;

	if (auto oldTarget = item->m_referenceTarget.lock())
	{
		std::erase_if(oldTarget->m_referencingItems, [&item](const std::weak_ptr<BudgetElement>& weakItem)
			{
				auto referencingItem = weakItem.lock();
				return !referencingItem || referencingItem == item;
			});
	}

	item->m_referenceTarget.reset();
	if (id.empty())
	{
		item->m_referenceId.clear();
		return;
	}

	item->m_referenceId = id;
	if (target)
	{
		item->m_referenceTarget = target;
		target->m_referencingItems.push_back(item);
	}
}

size_t BudgetElement::size()
{
	return m_elements.size();
}

std::vector<std::shared_ptr<BudgetElement>>& BudgetElement::editElements()
{
	return m_elements;
}

const std::vector<std::shared_ptr<BudgetElement>>& BudgetElement::getElements() const
{
	return m_elements;
}

std::shared_ptr<BudgetElement> BudgetElement::getActiveElement() const noexcept
{
	if (m_activeElement.has_value() && m_activeElement.value() < m_elements.size())
	{
		_ASSERT(m_elements[m_activeElement.value()]); //should have been always valid
		return m_elements[m_activeElement.value()];
	}
	return nullptr;
}

std::optional<size_t> BudgetElement::getActiveElementIndex() const noexcept
{
	return m_activeElement;
}

void BudgetElement::setActiveElement(size_t index)
{
	if (index < m_elements.size())
		m_activeElement = index;
	else if (m_activeElement && m_activeElement.value() >= m_elements.size())
		m_activeElement = std::nullopt; //reset to nullopt
}

bool BudgetElement::removeElement(const std::shared_ptr<BudgetElement>& element, bool allowRecursive)
{
	_ASSERT(element);
	if (!element)
		return false;

	for (size_t index = 0; index < m_elements.size(); ++index)
	{
		if (m_elements[index] == element)
			return removeElement(index);

		if (allowRecursive && m_elements[index] && m_elements[index]->removeElement(element, allowRecursive))
			return true;
	}
	return false;
}

bool BudgetElement::removeElement(size_t index)
{
	_ASSERT(index < m_elements.size());
	if (index < m_elements.size())
	{
		m_elements.erase(m_elements.begin() + index);
		if (m_activeElement.has_value())
		{
			if (m_activeElement.value() == index)
				m_activeElement = std::nullopt;
			else if (m_activeElement.value() > index)
				--m_activeElement.value();
		}
		return true;
	}
	return false;
}