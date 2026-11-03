#include "BudgetElement.h"
#include "ListData.h"

BudgetElement::BudgetElement(std::string name, BudgetElement::ElemendType type, const std::string& iconName)
	: m_value(std::move(name)), m_type(type), m_iconName(iconName)
{
	_ASSERT(m_type != ElemendType::Unknow);
}

BudgetElement& BudgetElement::operator=(BudgetElement&& other) noexcept
{
	this->m_value = std::move(other.m_value);
	this->m_iconName = std::move(other.m_iconName);
	this->m_description = std::move(other.m_description);
	this->m_type = other.m_type;
	_ASSERT(m_type != ElemendType::Unknow);
	return *this;
}

BudgetElement::BudgetElement(BudgetElement&& other) noexcept
	: m_value(std::move(other.m_value)), m_iconName(std::move(other.m_iconName))
	, m_description(std::move(other.m_description)), m_type(other.m_type)
{
	_ASSERT(m_type != ElemendType::Unknow);
}

void BudgetElement::setDescription(const std::string& description)
{
	_ASSERT(m_type == ElemendType::Item || description.empty()); //only items have a description
	m_description = description;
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
