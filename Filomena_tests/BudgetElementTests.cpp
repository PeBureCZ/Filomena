#include <initializer_list>
#include <memory>
#include <optional>
#include <utility>

#include <gtest/gtest.h>

#include "BudgetElement.h"
#include "Settings.h"

namespace
{
	void addItems(BudgetElement& category, std::initializer_list<const char*> values)
	{
		for (const char* value : values)
			category.editElements().push_back(std::make_shared<BudgetElement>(value, BudgetElement::ElementType::Item));
	}
}

//construction and getters / setters

TEST(BudgetElement, ConstructorStoresSectionNameAsDescription)
{
	const BudgetElement section("Home", BudgetElement::ElementType::Section, "section_button");

	EXPECT_EQ(section.getDescription(), "Home");
	EXPECT_TRUE(section.getValue().empty());
	EXPECT_EQ(section.getType(), BudgetElement::ElementType::Section);
	EXPECT_EQ(section.getIconName(), "section_button");
}

TEST(BudgetElement, ConstructorStoresCategoryNameAsDescription)
{
	const BudgetElement category("Food", BudgetElement::ElementType::Category);

	EXPECT_EQ(category.getDescription(), "Food");
	EXPECT_TRUE(category.getValue().empty());
}

TEST(BudgetElement, ConstructorStoresItemValue)
{
	const BudgetElement item("12.5", BudgetElement::ElementType::Item);

	EXPECT_EQ(item.getValue(), "12.5");
	EXPECT_TRUE(item.getDescription().empty());
}

TEST(BudgetElement, EmptyIconNameMeansDefaultIcon)
{
	const BudgetElement category("Food", BudgetElement::ElementType::Category);

	EXPECT_TRUE(category.getIconName().empty());
}

TEST(BudgetElement, ItemDescriptionIsStored)
{
	BudgetElement item("12.5", BudgetElement::ElementType::Item);
	item.setDescription("bread");

	EXPECT_EQ(item.getDescription(), "bread");
}

TEST(BudgetElement, NewItemHasNoUnit)
{
	const BudgetElement item("12.5", BudgetElement::ElementType::Item);

	EXPECT_TRUE(item.getUnit().empty());
}

TEST(BudgetElement, MoveKeepsUnitAndDescription)
{
	BudgetElement item("12.5", BudgetElement::ElementType::Item);
	item.setDescription("bread");
	item.setUnit("Kč");

	BudgetElement movedItem(std::move(item));
	EXPECT_EQ(movedItem.getUnit(), "Kč");
	EXPECT_EQ(movedItem.getDescription(), "bread");

	BudgetElement assignedItem("0", BudgetElement::ElementType::Item);
	assignedItem = std::move(movedItem);
	EXPECT_EQ(assignedItem.getUnit(), "Kč");
	EXPECT_EQ(assignedItem.getDescription(), "bread");
}

TEST(BudgetElement, NewElementHasNoChildrenAndNoActiveElement)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);

	EXPECT_EQ(category.size(), 0);
	EXPECT_EQ(category.getActiveElement(), nullptr);
	EXPECT_EQ(category.getActiveElementIndex(), std::nullopt);
}

TEST(BudgetElement, SetActiveElementInRangeSetsIndex)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "20", "30" });

	category.setActiveElement(1);

	EXPECT_EQ(category.getActiveElementIndex(), std::optional<size_t>(1));
	EXPECT_EQ(category.getActiveElement(), category.getElements()[1]);
}

TEST(BudgetElement, SetActiveElementOutOfRangeKeepsValidIndex)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "20", "30" });
	category.setActiveElement(1);

	category.setActiveElement(5);

	EXPECT_EQ(category.getActiveElementIndex(), std::optional<size_t>(1));
}

TEST(BudgetElement, SetActiveElementOutOfRangeResetsInvalidIndex)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "20", "30" });
	category.setActiveElement(2);
	category.editElements().resize(1); //active index 2 is no longer valid

	category.setActiveElement(5);

	EXPECT_EQ(category.getActiveElementIndex(), std::nullopt);
}

TEST(BudgetElement, GetActiveElementReturnsNullWhenIndexIsStale)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "20", "30" });
	category.setActiveElement(2);

	category.editElements().clear();

	EXPECT_EQ(category.getActiveElement(), nullptr);
}
TEST(BudgetElement, RemoveElementKeepsActiveIndexOnSameElement)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	for (const char* value : { "10", "20", "30" })
		category.editElements().push_back(std::make_shared<BudgetElement>(value, BudgetElement::ElementType::Item));

	category.setActiveElement(2);
	const auto activeItem = category.getActiveElement();

	ASSERT_NE(activeItem, nullptr);
	ASSERT_TRUE(category.removeElement(0));
	EXPECT_EQ(category.getElements().size(), 2);
	EXPECT_EQ(category.getActiveElementIndex(), std::optional<size_t>(1));
	EXPECT_EQ(category.getActiveElement(), activeItem);
}

TEST(BudgetElement, RemoveElementAfterActiveKeepsIndex)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "20", "30" });
	category.setActiveElement(0);
	const auto activeItem = category.getActiveElement();

	ASSERT_NE(activeItem, nullptr);
	ASSERT_TRUE(category.removeElement(2));
	EXPECT_EQ(category.getElements().size(), 2);
	EXPECT_EQ(category.getActiveElementIndex(), std::optional<size_t>(0));
	EXPECT_EQ(category.getActiveElement(), activeItem);
}

TEST(BudgetElement, RemoveActiveElementClearsIndex)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "20", "30" });
	category.setActiveElement(1);

	ASSERT_TRUE(category.removeElement(1));
	EXPECT_EQ(category.getElements().size(), 2);
	EXPECT_EQ(category.getActiveElementIndex(), std::nullopt);
	EXPECT_EQ(category.getActiveElement(), nullptr);
}

TEST(BudgetElement, RemoveElementOutOfRangeReturnsFalse)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "20" });

	EXPECT_FALSE(category.removeElement(5)); //Debug: _ASSERT hit (printed to stderr)
	EXPECT_EQ(category.getElements().size(), 2);
}

TEST(BudgetElement, RemoveDirectChildByPointer)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "20", "30" });
	const auto removedItem = category.getElements()[1];

	ASSERT_TRUE(category.removeElement(removedItem));
	ASSERT_EQ(category.getElements().size(), 2);
	EXPECT_EQ(category.getElements()[0]->getValue(), "10");
	EXPECT_EQ(category.getElements()[1]->getValue(), "30");
}

TEST(BudgetElement, RemoveNestedElementRecursively)
{
	BudgetElement section("Home", BudgetElement::ElementType::Section);
	auto category = std::make_shared<BudgetElement>("Food", BudgetElement::ElementType::Category);
	addItems(*category, { "10", "20" });
	section.editElements().push_back(category);
	const auto removedItem = category->getElements()[0];

	ASSERT_TRUE(section.removeElement(removedItem));
	EXPECT_EQ(section.getElements().size(), 1);
	ASSERT_EQ(category->getElements().size(), 1);
	EXPECT_EQ(category->getElements()[0]->getValue(), "20");
}

TEST(BudgetElement, RemoveNestedElementWithoutRecursionFails)
{
	BudgetElement section("Home", BudgetElement::ElementType::Section);
	auto category = std::make_shared<BudgetElement>("Food", BudgetElement::ElementType::Category);
	addItems(*category, { "10", "20" });
	section.editElements().push_back(category);
	const auto nestedItem = category->getElements()[0];

	EXPECT_FALSE(section.removeElement(nestedItem, false /*allowRecursive*/));
	EXPECT_EQ(category->getElements().size(), 2);
}

TEST(BudgetElement, RemoveUnknownElementReturnsFalse)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "20" });
	const auto unknownItem = std::make_shared<BudgetElement>("99", BudgetElement::ElementType::Item);

	EXPECT_FALSE(category.removeElement(unknownItem));
	EXPECT_EQ(category.getElements().size(), 2);
}
TEST(BudgetElement, MoveConstructorKeepsChildrenAndActiveIndex)
{
	BudgetElement original("Food", BudgetElement::ElementType::Category, "category_button");
	addItems(original, { "10", "20" });
	original.setActiveElement(1);

	BudgetElement moved(std::move(original));

	EXPECT_EQ(moved.getDescription(), "Food");
	EXPECT_EQ(moved.getIconName(), "category_button");
	EXPECT_EQ(moved.getElements().size(), 2);
	EXPECT_EQ(moved.getActiveElementIndex(), std::optional<size_t>(1));
}

TEST(BudgetElement, MoveAssignmentKeepsChildrenAndActiveIndex)
{
	BudgetElement original("Food", BudgetElement::ElementType::Category, "category_button");
	addItems(original, { "10", "20" });
	original.setActiveElement(1);
	BudgetElement target("Other", BudgetElement::ElementType::Category);

	target = std::move(original);

	EXPECT_EQ(target.getDescription(), "Food");
	EXPECT_EQ(target.getIconName(), "category_button");
	EXPECT_EQ(target.getElements().size(), 2);
	EXPECT_EQ(target.getActiveElementIndex(), std::optional<size_t>(1));
}

//totals (default settings: dot and comma, 2 decimals)

class BudgetElementTotalTest : public ::testing::Test
{
protected:
	void SetUp() override { Filomena::Settings::resetToDefaults(); }
	void TearDown() override { Filomena::Settings::resetToDefaults(); }
};

TEST_F(BudgetElementTotalTest, CategoryValueIsSumOfItems)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "2,5", "0.25" });

	EXPECT_DOUBLE_EQ(category.recalculateValue(), 12.75);
	EXPECT_EQ(category.getValue(), "12,75");
}

TEST_F(BudgetElementTotalTest, EmptyCategoryValueIsZero)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);

	EXPECT_DOUBLE_EQ(category.recalculateValue(), 0.0);
	EXPECT_EQ(category.getValue(), "0");
}

TEST_F(BudgetElementTotalTest, NegativeAndEmptyItemValuesAreSummed)
{
	BudgetElement category("Food", BudgetElement::ElementType::Category);
	addItems(category, { "10", "-15", "" });

	EXPECT_DOUBLE_EQ(category.recalculateValue(), -5.0);
	EXPECT_EQ(category.getValue(), "-5");
}

TEST_F(BudgetElementTotalTest, SectionValueIsSumOfCategories)
{
	BudgetElement section("Home", BudgetElement::ElementType::Section);
	auto rent = std::make_shared<BudgetElement>("Rent", BudgetElement::ElementType::Category);
	auto energy = std::make_shared<BudgetElement>("Energy", BudgetElement::ElementType::Category);
	addItems(*rent, { "100" });
	addItems(*energy, { "0,1", "0,2" });
	section.editElements().push_back(rent);
	section.editElements().push_back(energy);

	EXPECT_DOUBLE_EQ(section.recalculateValue(), 100.3);
	EXPECT_EQ(section.getValue(), "100,3");
	EXPECT_EQ(rent->getValue(), "100");
	EXPECT_EQ(energy->getValue(), "0,3"); //no floating point noise
}

TEST_F(BudgetElementTotalTest, ItemValueIsNotChangedByRecalculation)
{
	BudgetElement item("12,50", BudgetElement::ElementType::Item);

	EXPECT_DOUBLE_EQ(item.recalculateValue(), 12.5);
	EXPECT_EQ(item.getValue(), "12,50"); //typed text stays
}

TEST_F(BudgetElementTotalTest, TotalUsesMaxDecimalsSetting)
{
	EXPECT_EQ(filomena::formatTotalValue(1.0 / 3.0), "0,33");
	EXPECT_EQ(filomena::formatTotalValue(2.0), "2");
}
