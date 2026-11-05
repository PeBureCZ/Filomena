#include <memory>
#include <optional>
#include <string>

#include <gtest/gtest.h>

#include "BudgetElement.h"
#include "ListData.h"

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
	EXPECT_EQ(listData.getElements()[0]->getValue(), "Home");
	EXPECT_EQ(listData.getElements()[0]->getIconName(), "section_button");
	EXPECT_EQ(listData.getElements()[0]->getType(), BudgetElement::ElementType::Section);
	EXPECT_EQ(listData.getElements()[1]->getValue(), "Car");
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
	EXPECT_EQ(listData.getActiveSection()->getValue(), "Car");
	ASSERT_NE(listData.getActiveCategory(), nullptr);
	EXPECT_EQ(listData.getActiveCategory()->getValue(), "Service");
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
	EXPECT_EQ(listData.getElements()[0]->getElements()[0]->getValue(), "Energy");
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
