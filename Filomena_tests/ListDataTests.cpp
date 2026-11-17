#include <memory>
#include <optional>
#include <set>
#include <string>

#include <gtest/gtest.h>

#include "BudgetElement.h"
#include "ListData.h"
#include "Settings.h"
#include "ReferenceId.h"

namespace
{
	void addCategory(BudgetElement& section, const std::string& name)
	{
		section.editElements().push_back(std::make_shared<BudgetElement>(name, BudgetElement::ElementType::Category));
	}
}

//sections

TEST(ListData, AddSectionAppendsSectionInOrder)
{
	ListData listData;
	listData.addSection("Home", "section_button");
	listData.addSection("Car", "");

	ASSERT_EQ(listData.getElements().size(), 2);
	EXPECT_EQ(listData.getElements()[0]->getDescription(), "Home");
	EXPECT_EQ(listData.getElements()[0]->getIconName(), "section_button");
	EXPECT_EQ(listData.getElements()[0]->getType(), BudgetElement::ElementType::Section);
	EXPECT_EQ(listData.getElements()[1]->getDescription(), "Car");
	EXPECT_TRUE(listData.getElements()[1]->getIconName().empty());
}

TEST(ListData, NewListHasNoActiveSection)
{
	ListData listData;

	EXPECT_EQ(listData.getActiveSection(), nullptr);
	EXPECT_EQ(listData.getActiveCategory(), nullptr);
	EXPECT_EQ(listData.getActiveSectionIndex(), std::nullopt);
	EXPECT_EQ(listData.getActiveCategoryIndex(), std::nullopt);
}

//active section / category

TEST(ListData, ActiveCategoryBelongsToActiveSection)
{
	ListData listData;
	listData.addSection("Home", "");
	listData.addSection("Car", "");
	addCategory(*listData.editElements()[0], "Rent");
	addCategory(*listData.editElements()[1], "Fuel");
	addCategory(*listData.editElements()[1], "Service");

	listData.setActiveSection(1);
	listData.setActiveCategory(1);

	ASSERT_NE(listData.getActiveSection(), nullptr);
	EXPECT_EQ(listData.getActiveSection()->getDescription(), "Car");
	ASSERT_NE(listData.getActiveCategory(), nullptr);
	EXPECT_EQ(listData.getActiveCategory()->getDescription(), "Service");
	EXPECT_EQ(listData.getActiveCategoryIndex(), std::optional<size_t>(1));
}

TEST(ListData, SetActiveSectionOutOfRangeResetsIndex)
{
	ListData listData;
	listData.addSection("Home", "");
	listData.setActiveSection(0);

	listData.setActiveSection(5); //Debug: _ASSERT hit (printed to stderr)

	EXPECT_EQ(listData.getActiveSectionIndex(), std::nullopt);
	EXPECT_EQ(listData.getActiveSection(), nullptr);
}

TEST(ListData, ActiveCategoryIsKeptPerSection)
{
	ListData listData;
	listData.addSection("Home", "");
	listData.addSection("Car", "");
	addCategory(*listData.editElements()[0], "Rent");
	addCategory(*listData.editElements()[0], "Energy");
	addCategory(*listData.editElements()[1], "Fuel");
	addCategory(*listData.editElements()[1], "Service");

	listData.setActiveSection(0);
	listData.setActiveCategory(1);
	listData.setActiveSection(1);
	listData.setActiveCategory(0);
	listData.setActiveSection(0);

	EXPECT_EQ(listData.getActiveCategoryIndex(), std::optional<size_t>(1));
	listData.setActiveSection(1);
	EXPECT_EQ(listData.getActiveCategoryIndex(), std::optional<size_t>(0));
}

//removeElement

TEST(ListData, RemoveSectionBeforeActiveShiftsIndex)
{
	ListData listData;
	listData.addSection("Home", "");
	listData.addSection("Car", "");
	listData.addSection("Holiday", "");
	listData.setActiveSection(2);
	const auto activeSection = listData.getActiveSection();

	ASSERT_NE(activeSection, nullptr);
	ASSERT_TRUE(listData.removeElement(0));
	EXPECT_EQ(listData.getElements().size(), 2);
	EXPECT_EQ(listData.getActiveSectionIndex(), std::optional<size_t>(1));
	EXPECT_EQ(listData.getActiveSection(), activeSection);
}

TEST(ListData, RemoveActiveSectionClearsIndex)
{
	ListData listData;
	listData.addSection("Home", "");
	listData.addSection("Car", "");
	listData.setActiveSection(1);

	ASSERT_TRUE(listData.removeElement(listData.getElements()[1]));
	EXPECT_EQ(listData.getElements().size(), 1);
	EXPECT_EQ(listData.getActiveSectionIndex(), std::nullopt);
	EXPECT_EQ(listData.getActiveSection(), nullptr);
}

TEST(ListData, RemoveCategoryThroughListData)
{
	ListData listData;
	listData.addSection("Home", "");
	addCategory(*listData.editElements()[0], "Rent");
	addCategory(*listData.editElements()[0], "Energy");
	const auto removedCategory = listData.getElements()[0]->getElements()[0];

	ASSERT_TRUE(listData.removeElement(removedCategory));
	EXPECT_EQ(listData.getElements().size(), 1);
	ASSERT_EQ(listData.getElements()[0]->getElements().size(), 1);
	EXPECT_EQ(listData.getElements()[0]->getElements()[0]->getDescription(), "Energy");
}

TEST(ListData, RemoveItemThroughListData)
{
	ListData listData;
	listData.addSection("Home", "");
	addCategory(*listData.editElements()[0], "Rent");
	const auto category = listData.getElements()[0]->getElements()[0];
	auto item = std::make_shared<BudgetElement>("100", BudgetElement::ElementType::Item);
	category->editElements().push_back(item);

	ASSERT_TRUE(listData.removeElement(item));
	EXPECT_TRUE(category->getElements().empty());
	EXPECT_EQ(listData.getElements()[0]->getElements().size(), 1);
}

//global list (each test leaves an empty global list behind)

TEST(ListData, GetSafeListDataCreatesListWhenEmpty)
{
	ListData::loadList(nullptr);

	const auto listData = Filomena::getSafeListData();

	ASSERT_NE(listData, nullptr);
	EXPECT_TRUE(listData->getElements().empty());
	EXPECT_EQ(Filomena::getSafeListData(), listData); //created once, then kept
	ListData::loadList(nullptr);
}

TEST(ListData, LoadListReplacesGlobalList)
{
	auto newListData = std::make_shared<ListData>();
	newListData->addSection("Home", "");

	ListData::loadList(newListData);

	EXPECT_EQ(Filomena::getSafeListData(), newListData);
	ListData::loadList(nullptr);
}

//totals

TEST(ListData, RecalculateValuesSetsCategorySectionAndListTotals)
{
	Filomena::Settings::resetToDefaults();
	ListData listData;
	listData.addSection("Home", "");
	listData.addSection("Car", "");
	addCategory(*listData.editElements()[0], "Rent");
	addCategory(*listData.editElements()[1], "Fuel");
	addCategory(*listData.editElements()[1], "Service");
	auto& rent = listData.editElements()[0]->editElements()[0];
	auto& fuel = listData.editElements()[1]->editElements()[0];
	rent->editElements().push_back(std::make_shared<BudgetElement>("1000", BudgetElement::ElementType::Item));
	fuel->editElements().push_back(std::make_shared<BudgetElement>("50,5", BudgetElement::ElementType::Item));
	fuel->editElements().push_back(std::make_shared<BudgetElement>("20", BudgetElement::ElementType::Item));

	listData.recalculateValues();

	EXPECT_EQ(rent->getValue(), "1000");
	EXPECT_EQ(fuel->getValue(), "70,5");
	EXPECT_EQ(listData.getElements()[1]->getElements()[1]->getValue(), "0"); //empty category
	EXPECT_EQ(listData.getElements()[0]->getValue(), "1000");
	EXPECT_EQ(listData.getElements()[1]->getValue(), "70,5");
	EXPECT_EQ(listData.getValue(), "1070,5");
}

TEST(ListData, RecalculateValuesFollowsChanges)
{
	Filomena::Settings::resetToDefaults();
	ListData listData;
	listData.addSection("Home", "");
	addCategory(*listData.editElements()[0], "Rent");
	auto& rent = listData.editElements()[0]->editElements()[0];
	rent->editElements().push_back(std::make_shared<BudgetElement>("10", BudgetElement::ElementType::Item));
	listData.recalculateValues();
	ASSERT_EQ(listData.getValue(), "10");

	rent->editElements()[0]->setValue("25");
	listData.recalculateValues();
	EXPECT_EQ(rent->getValue(), "25");
	EXPECT_EQ(listData.getValue(), "25");

	ASSERT_TRUE(rent->removeElement(size_t{ 0 }));
	listData.recalculateValues();
	EXPECT_EQ(rent->getValue(), "0");
	EXPECT_EQ(listData.getValue(), "0");
}

TEST(ListData, EmptyListValueIsZeroAfterRecalculation)
{
	ListData listData;
	EXPECT_TRUE(listData.getValue().empty()); //not calculated yet

	listData.recalculateValues();
	EXPECT_EQ(listData.getValue(), "0");
}

//ids and references

namespace
{
	//list: Home [Rent: 100, 20], Car [Fuel: 50]; ids assigned, totals calculated
	struct ReferenceList
	{
		ListData list;
		PtrBudgetElement home, car, rent, fuel, rentA, rentB, fuelA;

		ReferenceList()
		{
			Filomena::Settings::resetToDefaults();
			list.addSection("Home", "");
			list.addSection("Car", "");
			home = list.getElements()[0];
			car = list.getElements()[1];
			rent = std::make_shared<BudgetElement>("Rent", BudgetElement::ElementType::Category);
			fuel = std::make_shared<BudgetElement>("Fuel", BudgetElement::ElementType::Category);
			home->editElements().push_back(rent);
			car->editElements().push_back(fuel);
			rentA = std::make_shared<BudgetElement>("100", BudgetElement::ElementType::Item);
			rentB = std::make_shared<BudgetElement>("20", BudgetElement::ElementType::Item);
			fuelA = std::make_shared<BudgetElement>("50", BudgetElement::ElementType::Item);
			rent->editElements().push_back(rentA);
			rent->editElements().push_back(rentB);
			fuel->editElements().push_back(fuelA);
			list.recalculateValues();
		}
	};
}

TEST(ListData, RecalculateValuesAssignsUniqueValidIds)
{
	ReferenceList data;

	std::set<std::string> ids{ data.list.getListId() };
	for (const auto& element : { data.home, data.car, data.rent, data.fuel, data.rentA, data.rentB, data.fuelA })
	{
		EXPECT_TRUE(filomena::isValidReferenceId(element->getId())) << element->getId();
		ids.insert(element->getId());
	}
	EXPECT_EQ(ids.size(), 8u);
	EXPECT_TRUE(filomena::isValidReferenceId(data.list.getListId()));
}

TEST(ListData, EnsureUniqueIdsKeepsValidIdsAndReplacesDuplicates)
{
	ReferenceList data;
	const std::string homeId = data.home->getId();
	data.car->setId(homeId); //duplicate
	data.rent->setId("bad"); //invalid

	data.list.ensureUniqueIds();

	EXPECT_EQ(data.home->getId(), homeId); //the first one keeps it
	EXPECT_NE(data.car->getId(), homeId);
	EXPECT_TRUE(filomena::isValidReferenceId(data.car->getId()));
	EXPECT_TRUE(filomena::isValidReferenceId(data.rent->getId()));
}

TEST(ListData, FindElementById)
{
	ReferenceList data;

	EXPECT_EQ(data.list.findElementById(data.fuel->getId()), data.fuel);
	EXPECT_EQ(data.list.findElementById(data.rentB->getId()), data.rentB);
	EXPECT_EQ(data.list.findElementById("zzzzzz"), nullptr);
	EXPECT_EQ(data.list.findElementById(""), nullptr);
}

TEST(ListData, ItemReferencingCategoryTakesItsTotal)
{
	ReferenceList data;

	ASSERT_EQ(data.list.setItemReference(data.fuelA, data.rent->getId()), ListData::ReferenceResult::Set);
	data.list.recalculateValues();

	EXPECT_EQ(data.fuelA->getReferenceId(), data.rent->getId());
	EXPECT_EQ(data.fuelA->getReferenceTarget(), data.rent);
	EXPECT_EQ(data.fuelA->getValue(), "120");
	EXPECT_EQ(data.fuel->getValue(), "120");
	EXPECT_EQ(data.list.getValue(), "240");
}

TEST(ListData, ReferenceKeepsReverseLink)
{
	ReferenceList data;

	ASSERT_EQ(data.list.setItemReference(data.fuelA, data.rentB->getId()), ListData::ReferenceResult::Set);

	const auto referencingItems = data.rentB->getReferencingItems();
	ASSERT_EQ(referencingItems.size(), 1u);
	EXPECT_EQ(referencingItems[0], data.fuelA);

	ASSERT_EQ(data.list.setItemReference(data.fuelA, data.home->getId()), ListData::ReferenceResult::Set); //moved to another target
	EXPECT_TRUE(data.rentB->getReferencingItems().empty());
	EXPECT_EQ(data.home->getReferencingItems().size(), 1u);
}

TEST(ListData, ReferencedValueFollowsTheTarget)
{
	ReferenceList data;
	ASSERT_EQ(data.list.setItemReference(data.fuelA, data.rentB->getId()), ListData::ReferenceResult::Set);
	data.list.recalculateValues();
	ASSERT_EQ(data.fuelA->getValue(), "20");

	data.rentB->setValue("35,5");
	data.list.recalculateValues();

	EXPECT_EQ(data.fuelA->getValue(), "35,5");
	EXPECT_EQ(data.fuel->getValue(), "35,5");
}

TEST(ListData, ChainedReferences)
{
	ReferenceList data;
	auto extra = std::make_shared<BudgetElement>("1", BudgetElement::ElementType::Item);
	data.fuel->editElements().push_back(extra);
	data.list.recalculateValues();

	ASSERT_EQ(data.list.setItemReference(extra, data.fuelA->getId()), ListData::ReferenceResult::Set);
	ASSERT_EQ(data.list.setItemReference(data.fuelA, data.rent->getId()), ListData::ReferenceResult::Set);
	data.list.recalculateValues();

	EXPECT_EQ(extra->getValue(), "120");
	EXPECT_EQ(data.fuel->getValue(), "240");
}

TEST(ListData, CyclicReferencesAreRefused)
{
	ReferenceList data;

	EXPECT_EQ(data.list.setItemReference(data.rentA, data.rentA->getId()), ListData::ReferenceResult::Cyclic); //itself
	EXPECT_EQ(data.list.setItemReference(data.rentA, data.rent->getId()), ListData::ReferenceResult::Cyclic); //its category
	EXPECT_EQ(data.list.setItemReference(data.rentA, data.home->getId()), ListData::ReferenceResult::Cyclic); //its section
	EXPECT_EQ(data.list.setItemReference(data.rentA, data.list.getListId()), ListData::ReferenceResult::Cyclic); //the list

	ASSERT_EQ(data.list.setItemReference(data.fuelA, data.rentA->getId()), ListData::ReferenceResult::Set);
	EXPECT_EQ(data.list.setItemReference(data.rentA, data.fuelA->getId()), ListData::ReferenceResult::Cyclic); //back
	EXPECT_EQ(data.list.setItemReference(data.rentA, data.car->getId()), ListData::ReferenceResult::Cyclic); //section with the back reference
	EXPECT_FALSE(data.rentA->hasReference());
}

TEST(ListData, UnknownReferenceIsNotFound)
{
	ReferenceList data;

	EXPECT_EQ(data.list.checkItemReference(data.fuelA, "zzzzzz"), ListData::ReferenceResult::NotFound);
	EXPECT_EQ(data.list.setItemReference(data.fuelA, "zzzzzz"), ListData::ReferenceResult::NotFound);
	EXPECT_FALSE(data.fuelA->hasReference());
}

TEST(ListData, CheckItemReferenceChangesNothing)
{
	ReferenceList data;

	EXPECT_EQ(data.list.checkItemReference(data.fuelA, data.rent->getId()), ListData::ReferenceResult::Set);
	EXPECT_FALSE(data.fuelA->hasReference());
	EXPECT_TRUE(data.rent->getReferencingItems().empty());
}

TEST(ListData, ClearedReferenceKeepsLastValue)
{
	ReferenceList data;
	ASSERT_EQ(data.list.setItemReference(data.fuelA, data.rent->getId()), ListData::ReferenceResult::Set);
	data.list.recalculateValues();

	EXPECT_EQ(data.list.setItemReference(data.fuelA, ""), ListData::ReferenceResult::Cleared);
	data.list.recalculateValues();

	EXPECT_FALSE(data.fuelA->hasReference());
	EXPECT_TRUE(data.rent->getReferencingItems().empty());
	EXPECT_EQ(data.fuelA->getValue(), "120");

	data.rentA->setValue("0"); //no longer followed
	data.list.recalculateValues();
	EXPECT_EQ(data.fuelA->getValue(), "120");
}

TEST(ListData, DeletedTargetBreaksReference)
{
	ReferenceList data;
	ASSERT_EQ(data.list.setItemReference(data.fuelA, data.rent->getId()), ListData::ReferenceResult::Set);
	data.list.recalculateValues();
	ASSERT_TRUE(data.list.takeBrokenReferences().empty());
	const std::string rentId = data.rent->getId();

	ASSERT_TRUE(data.home->removeElement(data.rent)); //data.rent still alive here: detected by "not in the list"
	data.list.recalculateValues();

	EXPECT_FALSE(data.fuelA->hasReference());
	EXPECT_EQ(data.fuelA->getValue(), "0");
	EXPECT_EQ(data.list.getValue(), "0");

	const auto broken = data.list.takeBrokenReferences();
	ASSERT_EQ(broken.size(), 1u);
	EXPECT_EQ(broken[0].m_sectionName, "Car");
	EXPECT_EQ(broken[0].m_categoryName, "Fuel");
	EXPECT_EQ(broken[0].m_itemNumber, 1u);
	EXPECT_EQ(broken[0].m_referenceId, rentId);
	EXPECT_TRUE(data.list.takeBrokenReferences().empty()); //taken
}

TEST(ListData, DeletedReferencingItemLeavesNoReverseLink)
{
	ReferenceList data;
	ASSERT_EQ(data.list.setItemReference(data.fuelA, data.rent->getId()), ListData::ReferenceResult::Set);

	ASSERT_TRUE(data.fuel->removeElement(data.fuelA));
	data.fuelA.reset();
	data.list.recalculateValues();

	EXPECT_TRUE(data.rent->getReferencingItems().empty());
	EXPECT_TRUE(data.list.takeBrokenReferences().empty());
}

TEST(ListData, ResolveReferencesLinksLoadedIds)
{
	ReferenceList data;
	data.fuelA->setUnresolvedReferenceId(data.rentB->getId());
	EXPECT_EQ(data.fuelA->getReferenceTarget(), nullptr);

	data.list.resolveReferences();
	data.list.recalculateValues();

	EXPECT_EQ(data.fuelA->getReferenceTarget(), data.rentB);
	EXPECT_EQ(data.fuelA->getValue(), "20");
	EXPECT_TRUE(data.list.takeBrokenReferences().empty());
}

TEST(ListData, UnresolvableLoadedReferenceIsBroken)
{
	ReferenceList data;
	data.fuelA->setUnresolvedReferenceId("zzzzzz");

	data.list.resolveReferences();
	data.list.recalculateValues();

	EXPECT_FALSE(data.fuelA->hasReference());
	EXPECT_EQ(data.fuelA->getValue(), "0");
	EXPECT_EQ(data.list.takeBrokenReferences().size(), 1u);
}

TEST(ListData, LoadedCycleIsBrokenOnce)
{
	ReferenceList data;
	data.fuelA->setUnresolvedReferenceId(data.rentA->getId());
	data.rentA->setUnresolvedReferenceId(data.fuelA->getId());

	data.list.resolveReferences();
	data.list.recalculateValues();

	EXPECT_EQ(data.list.takeBrokenReferences().size(), 1u); //the one closing the cycle
	EXPECT_NE(data.fuelA->hasReference(), data.rentA->hasReference());
}

TEST(ListData, CreateUniqueIdIsUnused)
{
	ReferenceList data;

	for (int i = 0; i < 50; ++i)
	{
		const auto id = data.list.createUniqueId();
		EXPECT_TRUE(filomena::isValidReferenceId(id));
		EXPECT_EQ(data.list.findElementById(id), nullptr);
		EXPECT_NE(id, data.list.getListId());
	}
}

TEST(ListData, CheckNewItemReferenceRefusesItsFutureParents)
{
	ReferenceList data;
	data.list.setActiveSection(1); //Car
	data.list.setActiveCategory(0); //Fuel: the new item goes there

	EXPECT_EQ(data.list.checkNewItemReference(""), ListData::ReferenceResult::Cleared);
	EXPECT_EQ(data.list.checkNewItemReference("zzzzzz"), ListData::ReferenceResult::NotFound);
	EXPECT_EQ(data.list.checkNewItemReference(data.list.getListId()), ListData::ReferenceResult::Cyclic);
	EXPECT_EQ(data.list.checkNewItemReference(data.car->getId()), ListData::ReferenceResult::Cyclic);
	EXPECT_EQ(data.list.checkNewItemReference(data.fuel->getId()), ListData::ReferenceResult::Cyclic);
	EXPECT_EQ(data.list.checkNewItemReference(data.fuelA->getId()), ListData::ReferenceResult::Set); //a sibling
	EXPECT_EQ(data.list.checkNewItemReference(data.rent->getId()), ListData::ReferenceResult::Set);
	EXPECT_EQ(data.list.checkNewItemReference(data.home->getId()), ListData::ReferenceResult::Set);
}
