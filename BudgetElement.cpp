#include "BudgetElement.h"

#include <utility>

#include "ListData.h"

BudgetElement::BudgetElement(std::string name, BudgetElement::ElementType type, const std::string& iconName)
	: m_value(std::move(name)), m_type(type), m_iconName(iconName)
{
	_ASSERT(m_type != ElementType::Unknow);
}

BudgetElement& BudgetElement::operator=(BudgetElement&& other) noexcept
{
	if (this == &other)
		return *this;

	this->m_value = std::move(other.m_value);
	this->m_iconName = std::move(other.m_iconName);
	this->m_description = std::move(other.m_description);
	this->m_unit = std::move(other.m_unit);
	this->m_type = other.m_type;
	this->m_activeElement = std::exchange(other.m_activeElement, std::nullopt);
	this->m_elements = std::move(other.m_elements);
	_ASSERT(m_type != ElementType::Unknow);
	return *this;
}

BudgetElement::BudgetElement(BudgetElement&& other) noexcept
	: m_value(std::move(other.m_value)), m_iconName(std::move(other.m_iconName))
	, m_description(std::move(other.m_description)), m_unit(std::move(other.m_unit)), m_type(other.m_type)
	, m_activeElement(std::exchange(other.m_activeElement, std::nullopt))
	, m_elements(std::move(other.m_elements))
{
	_ASSERT(m_type != ElementType::Unknow);
}

void BudgetElement::setDescription(const std::string& description)
{
	_ASSERT(m_type == ElementType::Item || description.empty()); //only items have a description
	m_description = description;
}

void BudgetElement::setUnit(const std::string& unit)
{
	_ASSERT(m_type == ElementType::Item || unit.empty()); //only items have a unit
	m_unit = unit;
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