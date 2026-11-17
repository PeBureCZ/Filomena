#include "ListData.h"

#include <algorithm>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>

#include "BudgetElement.h"
#include "ReferenceId.h"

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

const std::string& ListData::getValue() const noexcept
{
    return m_value;
}

template <typename Function>
bool ListData::forEachElement(Function&& function) const
{
    //a function returning bool stops the walk by returning false, a void one always visits everything
    auto visit = [&function](const PtrBudgetElement& element)
        {
            if constexpr (std::is_same_v<std::invoke_result_t<Function&, const PtrBudgetElement&>, bool>)
                return function(element);
            else
            {
                function(element);
                return true;
            }
        };

    for (const auto& section : m_sections)
    {
        if (!section)
            continue;
        if (!visit(section))
            return false;
        for (const auto& category : section->getElements())
        {
            if (!category)
                continue;
            if (!visit(category))
                return false;
            for (const auto& item : category->getElements())
            {
                if (item && !visit(item))
                    return false;
            }
        }
    }
    return true;
}

void ListData::recalculateValues()
{
    ensureUniqueIds();

    const uint64_t pass = BudgetElement::startCalculationPass();
    forEachElement([pass](const PtrBudgetElement& element) { element->m_inListPass = pass; });
    breakInvalidReferences(pass);

    double total = 0;
    for (const auto& section : m_sections)
    {
        _ASSERT(section);
        if (section)
            total += section->calculate(pass);
    }
    m_value = filomena::formatTotalValue(total);
}

void ListData::breakInvalidReferences(uint64_t pass)
{
    for (const auto& section : m_sections)
    {
        if (!section)
            continue;
        for (const auto& category : section->getElements())
        {
            if (!category)
                continue;
            const auto& items = category->getElements();
            for (size_t index = 0; index < items.size(); ++index)
            {
                const auto& item = items[index];
                if (!item || !item->hasReference())
                    continue;

                auto target = item->getReferenceTarget();
                if (target && target->m_inListPass == pass)
                    continue; //valid

                m_brokenReferences.push_back(BrokenReference{ section->getDescription(), category->getDescription(), index + 1,
                    item->getReferenceId() });
                BudgetElement::linkReference(item, std::string(), nullptr);
                item->setValue("0");
            }
        }
    }
}

const std::string& ListData::getListId() const noexcept
{
    return m_id;
}

void ListData::setListId(const std::string& id)
{
    m_id = id;
}

void ListData::ensureUniqueIds()
{
    std::unordered_set<std::string> usedIds;
    auto makeUnique = [&usedIds](std::string& id)
        {
            if (filomena::isValidReferenceId(id) && usedIds.insert(id).second)
                return;
            do
            {
                id = filomena::generateReferenceId();
            } while (!usedIds.insert(id).second);
        };

    makeUnique(m_id);
    forEachElement([&makeUnique](const PtrBudgetElement& element) { makeUnique(element->m_id); });
}

PtrBudgetElement ListData::findElementById(const std::string& id) const
{
    PtrBudgetElement found;
    if (id.empty())
        return found;
    forEachElement([&found, &id](const PtrBudgetElement& element)
        {
            if (element->getId() != id)
                return true; //continue
            found = element;
            return false; //stop at the first match
        });
    return found;
}

bool ListData::dependsOn(const BudgetElement& target, const BudgetElement& item)
{
    if (&target == &item)
        return true;

    if (target.getType() == BudgetElement::ElementType::Item)
    {
        auto referencedElement = target.getReferenceTarget();
        return referencedElement && dependsOn(*referencedElement, item);
    }

    return std::any_of(target.getElements().begin(), target.getElements().end(),
        [&item](const PtrBudgetElement& child) { return child && dependsOn(*child, item); });
}

ListData::ReferenceResult ListData::setItemReference(const PtrBudgetElement& item, const std::string& id)
{
    _ASSERT(item && item->getType() == BudgetElement::ElementType::Item);
    if (!item || item->getType() != BudgetElement::ElementType::Item)
        return ReferenceResult::NotFound;

    if (id.empty())
    {
        if (item->hasReference())
        {
            //the item keeps the last referenced value as its own (in the separator its value field accepts)
            item->setValue(filomena::formatItemValue(item->m_number));
            BudgetElement::linkReference(item, std::string(), nullptr);
        }
        return ReferenceResult::Cleared;
    }

    const auto result = checkItemReference(item, id);
    if (result != ReferenceResult::Set)
        return result;

    BudgetElement::linkReference(item, id, findElementById(id));
    return ReferenceResult::Set;
}

ListData::ReferenceResult ListData::checkNewItemReference(const std::string& id)
{
    if (id.empty())
        return ReferenceResult::Cleared;

    if (id == m_id)
        return ReferenceResult::Cyclic;

    auto target = findElementById(id);
    if (!target)
        return ReferenceResult::NotFound;

    //nothing depends on an item that does not exist yet, except the parents it will get
    if (target == getActiveCategory() || target == getActiveSection())
        return ReferenceResult::Cyclic;
    return ReferenceResult::Set;
}

std::string ListData::createUniqueId() const
{
    //a random id collides with odds ~ elements / 62^6: checking the candidate is cheaper than collecting all ids
    std::string id;
    do
    {
        id = filomena::generateReferenceId();
    } while (id == m_id || findElementById(id)); //practically always a single pass
    return id;
}

ListData::ReferenceResult ListData::checkItemReference(const PtrBudgetElement& item, const std::string& id) const
{
    _ASSERT(item && item->getType() == BudgetElement::ElementType::Item);
    if (!item || item->getType() != BudgetElement::ElementType::Item)
        return ReferenceResult::NotFound;

    if (id.empty())
        return ReferenceResult::Cleared;

    if (id == m_id)
        return ReferenceResult::Cyclic; //the list total contains every item

    auto target = findElementById(id);
    if (!target)
        return ReferenceResult::NotFound;

    return dependsOn(*target, *item) ? ReferenceResult::Cyclic : ReferenceResult::Set;
}

void ListData::resolveReferences()
{
    std::unordered_map<std::string, PtrBudgetElement> elementsById;
    forEachElement([&elementsById](const PtrBudgetElement& element) { elementsById.emplace(element->getId(), element); });

    forEachElement([&elementsById](const PtrBudgetElement& element)
        {
            if (!element->hasReference() || element->getReferenceTarget())
                return;

            auto target_it = elementsById.find(element->getReferenceId());
            if (target_it == elementsById.end() || dependsOn(*target_it->second, *element))
                return; //stays unresolved -> broken by recalculateValues()

            BudgetElement::linkReference(element, element->getReferenceId(), target_it->second);
        });
}

std::vector<ListData::BrokenReference> ListData::takeBrokenReferences()
{
    return std::exchange(m_brokenReferences, {});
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

