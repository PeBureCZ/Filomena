#include "ListData.h"

#include "BudgetElement.h"

namespace
{
    std::shared_ptr<ListData> listData;
}

std::shared_ptr<ListData> Filomena::getSafeListData()
{
    if (!listData)
        listData = std::make_shared<ListData>();
    return listData;
}

const BudgetElements& ListData::getElements() const noexcept
{
    return m_sections;
}

void ListData::loadList(std::shared_ptr<ListData> newListData)
{
    listData = newListData;
}

const std::string& ListData::getName() const noexcept
{
    return m_name;
}

void ListData::setName(const std::string& newName_utf8)
{
    m_name = newName_utf8;
}

BudgetElements& ListData::editElements() noexcept
{
    return m_sections;
}

std::optional<size_t> ListData::getActiveSectionIndex()
{
    return activeSectionIndex;
}

std::optional<size_t> ListData::getActiveCategoryIndex()
{
    if (auto activeSection = getActiveSection())
        return activeSection->getActiveElementIndex();
    return std::nullopt;
}

PtrBudgetElement ListData::getActiveSection()
{
    if (!activeSectionIndex.has_value() || activeSectionIndex.value() >= m_sections.size())
        return nullptr;
    _ASSERT(m_sections[activeSectionIndex.value()]); // ptr should have been valid
    return m_sections[activeSectionIndex.value()];
}

PtrBudgetElement ListData::getActiveCategory()
{
    if (!activeSectionIndex.has_value() || activeSectionIndex.value() >= m_sections.size())
        return nullptr;

    if (!activeSectionIndex.has_value() || activeSectionIndex.value() >= m_sections.size())
        return nullptr;

    auto& section = m_sections[activeSectionIndex.value()];
    _ASSERT(section); // ptr should have been valid

    if (!section)
        return nullptr;

    return section->getActiveElement();
}

void ListData::addSection(const std::string& name, const std::string& iconName)
{
    auto section = std::make_shared<BudgetElement>(name, BudgetElement::ElementType::Section, iconName);
    m_sections.push_back(std::move(section));
}

bool ListData::removeElement(const PtrBudgetElement& element, bool allowRecursive)
{
    _ASSERT(element);
    if (!element)
        return false;

    for (size_t sectionIndex = 0; sectionIndex < m_sections.size(); ++sectionIndex)
    {
        if (m_sections[sectionIndex] == element)
            return removeElement(sectionIndex);

        if (allowRecursive && m_sections[sectionIndex] && m_sections[sectionIndex]->removeElement(element))
            return true;
    }
    return false;
}

bool ListData::removeElement(size_t index)
{
    _ASSERT(index < m_sections.size());
    if (index < m_sections.size())
    {
        m_sections.erase(m_sections.begin() + index);
        if (activeSectionIndex.has_value())
        {
            if (activeSectionIndex.value() == index)
                activeSectionIndex = std::nullopt;
            else if (activeSectionIndex.value() > index)
                --activeSectionIndex.value();
        }
        return true;
    }
	return false;
}

void ListData::setActiveSection(size_t sectionIndex)
{
    _ASSERT(sectionIndex < m_sections.size());
    if (sectionIndex < m_sections.size())
    {
        activeSectionIndex = sectionIndex;
    }
    else if (activeSectionIndex.has_value())
        activeSectionIndex = std::nullopt;
}

void ListData::setActiveCategory(size_t categoryIndex)
{
    _ASSERT(activeSectionIndex.has_value() && activeSectionIndex.value() < m_sections.size());
    if (activeSectionIndex.has_value() && activeSectionIndex.value() < m_sections.size())
    {
        if (m_sections[activeSectionIndex.value()])
            m_sections[activeSectionIndex.value()]->setActiveElement(categoryIndex);
    }
    else if (activeSectionIndex.has_value())
        activeSectionIndex = std::nullopt;
}

