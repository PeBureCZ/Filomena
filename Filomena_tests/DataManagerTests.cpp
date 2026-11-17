#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include <gtest/gtest.h>

#include "BudgetElement.h"
#include "DataManager.h"
#include "ListData.h"
#include "ListName.h"
#include "ReferenceId.h"

namespace
{
	PtrBudgetElement addCategory(BudgetElement& section, const std::string& name, const std::string& iconName = "")
	{
		auto category = std::make_shared<BudgetElement>(name, BudgetElement::ElementType::Category, iconName);
		section.editElements().push_back(category);
		return category;
	}

	PtrBudgetElement addItem(BudgetElement& category, const std::string& value, const std::string& iconName = "", const std::string& description = "")
	{
		auto item = std::make_shared<BudgetElement>(value, BudgetElement::ElementType::Item, iconName);
		item->setDescription(description);
		category.editElements().push_back(item);
		return item;
	}

	size_t countSubstrings(std::string_view text, std::string_view part)
	{
		size_t count = 0;
		for (size_t position = text.find(part); position != std::string_view::npos; position = text.find(part, position + part.size()))
			++count;
		return count;
	}
}

//TEST_F with a fixture - own temp folder per test and a fresh global ListData
class DataManagerTest : public ::testing::Test
{
protected:
	void SetUp() override
	{
		const auto* testInfo = ::testing::UnitTest::GetInstance()->current_test_info();
		m_testFolder = std::filesystem::temp_directory_path() / "Filomena_tests" / testInfo->name();
		std::error_code errorCode;
		std::filesystem::remove_all(m_testFolder, errorCode);

		ListData::loadList(std::make_shared<ListData>()); //saveData() always saves the global list
	}

	void TearDown() override
	{
		std::error_code errorCode;
		std::filesystem::remove_all(m_testFolder, errorCode);
		ListData::loadList(nullptr); //next getSafeListData() creates an empty list
	}

	[[nodiscard]] const std::filesystem::path& getTestFolder() const { return m_testFolder; }
	[[nodiscard]] std::filesystem::path getSavePath() const { return m_testFolder / "save.json"; }

	/**saved file as text, empty when it cannot be read*/
	[[nodiscard]] std::string readSaveFile() const
	{
		std::ifstream file(getSavePath(), std::ios::binary);
		return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
	}

	/**writes a hand-made save file (for load tests)*/
	[[nodiscard]] bool writeSaveFile(std::string_view content) const
	{
		std::error_code errorCode;
		std::filesystem::create_directories(m_testFolder, errorCode);
		std::ofstream file(getSavePath(), std::ios::binary | std::ios::trunc);
		file.write(content.data(), static_cast<std::streamsize>(content.size()));
		file.close();
		return !errorCode && !file.fail();
	}

private:
	std::filesystem::path m_testFolder;
};

//save + load round trip

TEST_F(DataManagerTest, SaveAndLoadKeepsElementTree)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "section_button");
	auto category = std::make_shared<BudgetElement>("Food", BudgetElement::ElementType::Category);
	auto item = std::make_shared<BudgetElement>("12.5", BudgetElement::ElementType::Item, "plus_button");
	item->setDescription("bread");
	category->editElements().push_back(item);
	listData->editElements()[0]->editElements().push_back(category);

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	ASSERT_EQ(loadedListData->getElements().size(), 1u);
	const auto& loadedSection = loadedListData->getElements()[0];
	EXPECT_EQ(loadedSection->getDescription(), "Home");
	EXPECT_EQ(loadedSection->getIconName(), "section_button");
	ASSERT_EQ(loadedSection->getElements().size(), 1u);
	const auto& loadedCategory = loadedSection->getElements()[0];
	EXPECT_EQ(loadedCategory->getDescription(), "Food");
	ASSERT_EQ(loadedCategory->getElements().size(), 1u);
	const auto& loadedItem = loadedCategory->getElements()[0];
	EXPECT_EQ(loadedItem->getValue(), "12.5");
	EXPECT_EQ(loadedItem->getIconName(), "plus_button");
	EXPECT_EQ(loadedItem->getDescription(), "bread");
}

TEST_F(DataManagerTest, SaveAndLoadKeepsOrder)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	listData->addSection("Car", "");
	auto rent = addCategory(*listData->editElements()[0], "Rent");
	addCategory(*listData->editElements()[0], "Energy");
	addItem(*rent, "1");
	addItem(*rent, "2");
	addItem(*rent, "3");

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	const auto& sections = loadedListData->getElements();
	ASSERT_EQ(sections.size(), 2);
	EXPECT_EQ(sections[0]->getDescription(), "Home");
	EXPECT_EQ(sections[1]->getDescription(), "Car");
	const auto& categories = sections[0]->getElements();
	ASSERT_EQ(categories.size(), 2);
	EXPECT_EQ(categories[0]->getDescription(), "Rent");
	EXPECT_EQ(categories[1]->getDescription(), "Energy");
	const auto& items = categories[0]->getElements();
	ASSERT_EQ(items.size(), 3);
	EXPECT_EQ(items[0]->getValue(), "1");
	EXPECT_EQ(items[1]->getValue(), "2");
	EXPECT_EQ(items[2]->getValue(), "3");
}

TEST_F(DataManagerTest, SaveAndLoadKeepsUtf8Text)
{
	//Czech text with diacritics (sources are UTF-8, compiled with /utf-8)
	const std::string sectionName = "Potraviny ěščřžýáíé";
	const std::string description = "kořen";
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection(sectionName, "");
	auto category = addCategory(*listData->editElements()[0], sectionName);
	addItem(*category, "10", "", description);

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	ASSERT_EQ(loadedListData->getElements().size(), 1);
	const auto& loadedSection = loadedListData->getElements()[0];
	EXPECT_EQ(loadedSection->getDescription(), sectionName);
	ASSERT_EQ(loadedSection->getElements().size(), 1);
	EXPECT_EQ(loadedSection->getElements()[0]->getDescription(), sectionName);
	ASSERT_EQ(loadedSection->getElements()[0]->getElements().size(), 1);
	EXPECT_EQ(loadedSection->getElements()[0]->getElements()[0]->getDescription(), description);
}

TEST_F(DataManagerTest, EmptyListSavesAndLoadsAsEmpty)
{
	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	EXPECT_TRUE(loadedListData->getElements().empty());
	EXPECT_EQ(loadedListData->getActiveSectionIndex(), std::nullopt);
}

TEST_F(DataManagerTest, DefaultIconIsSavedWithoutImgKey)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	auto category = addCategory(*listData->editElements()[0], "Food");
	addItem(*category, "10");

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const auto loadedListData = DataManager::loadData(getSavePath());

	EXPECT_PRED_FORMAT2(::testing::IsNotSubstring, "\"img\"", readSaveFile());
	ASSERT_NE(loadedListData, nullptr);
	ASSERT_EQ(loadedListData->getElements().size(), 1);
	const auto& loadedSection = loadedListData->getElements()[0];
	EXPECT_TRUE(loadedSection->getIconName().empty());
	ASSERT_EQ(loadedSection->getElements().size(), 1);
	EXPECT_TRUE(loadedSection->getElements()[0]->getIconName().empty());
	ASSERT_EQ(loadedSection->getElements()[0]->getElements().size(), 1);
	EXPECT_TRUE(loadedSection->getElements()[0]->getElements()[0]->getIconName().empty());
}

//save format (key names are the file format, see DataManager.cpp)

TEST_F(DataManagerTest, SavedFileUsesFormatKeys)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "section_button");
	auto category = addCategory(*listData->editElements()[0], "Food", "category_button");
	addItem(*category, "10", "plus_button", "bread");
	listData->setActiveSection(0);
	listData->setActiveCategory(0);

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const std::string content = readSaveFile();

	for (const char* key : { "\"val\"", "\"sections\"", "\"categories\"", "\"items\"", "\"img\"", "\"dscr\"", "\"secIndx\"", "\"catIndx\"" })
		EXPECT_PRED_FORMAT2(::testing::IsSubstring, key, content);
}

TEST_F(DataManagerTest, EmptyArraysAreOmitted)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", ""); //no categories
	listData->addSection("Car", "");
	addCategory(*listData->editElements()[1], "Fuel"); //no items

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const std::string content = readSaveFile();
	const auto loadedListData = DataManager::loadData(getSavePath());

	EXPECT_PRED_FORMAT2(::testing::IsNotSubstring, "\"items\"", content);
	EXPECT_PRED_FORMAT2(::testing::IsNotSubstring, "[]", content);
	ASSERT_NE(loadedListData, nullptr);
	ASSERT_EQ(loadedListData->getElements().size(), 2);
	EXPECT_TRUE(loadedListData->getElements()[0]->getElements().empty());
	ASSERT_EQ(loadedListData->getElements()[1]->getElements().size(), 1);
	EXPECT_TRUE(loadedListData->getElements()[1]->getElements()[0]->getElements().empty());
}

TEST_F(DataManagerTest, EmptyItemDescriptionIsOmitted)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	auto category = addCategory(*listData->editElements()[0], "Food");
	addItem(*category, "10");

	ASSERT_TRUE(DataManager::saveData(getSavePath()));

	EXPECT_EQ(countSubstrings(readSaveFile(), "\"dscr\""), 2u); //section + category name only
}

TEST_F(DataManagerTest, SectionAndCategoryNamesAreSavedAsDescription)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	addCategory(*listData->editElements()[0], "Food");

	ASSERT_TRUE(DataManager::saveData(getSavePath()));

	const auto content = readSaveFile();
	EXPECT_PRED_FORMAT2(::testing::IsSubstring, "\"dscr\":\"Home\"", content);
	EXPECT_PRED_FORMAT2(::testing::IsSubstring, "\"dscr\":\"Food\"", content);
	EXPECT_EQ(countSubstrings(content, "\"val\""), 1u); //list name only
}

TEST_F(DataManagerTest, SaveAndLoadKeepsItemUnit)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	auto category = addCategory(*listData->editElements()[0], "Energy");
	addItem(*category, "10")->setUnit("Kč");
	addItem(*category, "3,5")->setUnit("kW");
	addItem(*category, "7"); //no unit

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	EXPECT_PRED_FORMAT2(::testing::IsSubstring, "\"unit\"", readSaveFile());
	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	ASSERT_EQ(loadedListData->getElements().size(), 1);
	ASSERT_EQ(loadedListData->getElements()[0]->getElements().size(), 1);
	const auto& items = loadedListData->getElements()[0]->getElements()[0]->getElements();
	ASSERT_EQ(items.size(), 3);
	EXPECT_EQ(items[0]->getUnit(), "Kč");
	EXPECT_EQ(items[1]->getUnit(), "kW");
	EXPECT_TRUE(items[2]->getUnit().empty());
}

TEST_F(DataManagerTest, EmptyUnitIsOmitted)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	auto category = addCategory(*listData->editElements()[0], "Food");
	addItem(*category, "10");

	ASSERT_TRUE(DataManager::saveData(getSavePath()));

	EXPECT_PRED_FORMAT2(::testing::IsNotSubstring, "\"unit\"", readSaveFile());
}

TEST_F(DataManagerTest, SaveCreatesMissingFolder)
{
	const auto savePath = getTestFolder() / "first" / "second" / "save.json";

	ASSERT_TRUE(DataManager::saveData(savePath));
	EXPECT_TRUE(std::filesystem::exists(savePath));
}

TEST_F(DataManagerTest, SaveLeavesNoTempFile)
{
	auto tempPath = getSavePath();
	tempPath += ".tmp";

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	EXPECT_TRUE(std::filesystem::exists(getSavePath()));
	EXPECT_FALSE(std::filesystem::exists(tempPath));
}

TEST_F(DataManagerTest, SaveOverwritesExistingFile)
{
	auto firstListData = Filomena::getSafeListData();
	ASSERT_NE(firstListData, nullptr);
	firstListData->addSection("First", "");
	ASSERT_TRUE(DataManager::saveData(getSavePath()));

	auto secondListData = std::make_shared<ListData>();
	secondListData->addSection("Second", "");
	ListData::loadList(secondListData);
	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	ASSERT_EQ(loadedListData->getElements().size(), 1);
	EXPECT_EQ(loadedListData->getElements()[0]->getDescription(), "Second");
}

//active indexes

TEST_F(DataManagerTest, ActiveSectionAndCategoryAreRestored)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	listData->addSection("Car", "");
	addCategory(*listData->editElements()[0], "Rent");
	addCategory(*listData->editElements()[0], "Energy");
	addCategory(*listData->editElements()[1], "Fuel");
	listData->setActiveSection(0);
	listData->setActiveCategory(0); //not the last one -> differs from the load default

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	EXPECT_EQ(loadedListData->getActiveSectionIndex(), std::optional<size_t>(0));
	EXPECT_EQ(loadedListData->getActiveCategoryIndex(), std::optional<size_t>(0));
}

TEST_F(DataManagerTest, MissingSectionIndexActivatesLastSection)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"2026","sections":[{"dscr":"Home"},{"dscr":"Car"}]})"));

	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	EXPECT_EQ(loadedListData->getActiveSectionIndex(), std::optional<size_t>(1));
}

TEST_F(DataManagerTest, OutOfRangeSectionIndexActivatesLastSection)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"2026","secIndx":7,"sections":[{"dscr":"Home"},{"dscr":"Car"}]})"));

	const auto loadedListData = DataManager::loadData(getSavePath()); //Debug: _ASSERT hit (printed to stderr)

	ASSERT_NE(loadedListData, nullptr);
	EXPECT_EQ(loadedListData->getActiveSectionIndex(), std::optional<size_t>(1));
}

TEST_F(DataManagerTest, OtherSectionsActivateTheirLastCategory)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	listData->addSection("Car", "");
	addCategory(*listData->editElements()[0], "Rent");
	addCategory(*listData->editElements()[1], "Fuel");
	addCategory(*listData->editElements()[1], "Service");
	addCategory(*listData->editElements()[1], "Insurance");
	listData->editElements()[1]->setActiveElement(0); //not saved: only the active section keeps its category index
	listData->setActiveSection(0);
	listData->setActiveCategory(0);

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	ASSERT_EQ(loadedListData->getElements().size(), 2);
	EXPECT_EQ(loadedListData->getElements()[1]->getActiveElementIndex(), std::optional<size_t>(2));
}

//broken / missing files

TEST_F(DataManagerTest, LoadMissingFileReturnsNull)
{
	EXPECT_EQ(DataManager::loadData(getSavePath()), nullptr);
}

TEST_F(DataManagerTest, LoadInvalidJsonReturnsNull)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"2026","sections":[{"val":)"));

	EXPECT_EQ(DataManager::loadData(getSavePath()), nullptr);
}

TEST_F(DataManagerTest, LoadSkipsSectionWithoutName)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"2026","sections":[{"img":"section_button"},{"dscr":"Car"}]})"));

	const auto loadedListData = DataManager::loadData(getSavePath()); //Debug: _ASSERT hit (printed to stderr)

	ASSERT_NE(loadedListData, nullptr);
	ASSERT_EQ(loadedListData->getElements().size(), 1);
	EXPECT_EQ(loadedListData->getElements()[0]->getDescription(), "Car");
}

//list name == file name

TEST_F(DataManagerTest, LoadTakesListNameFromFileName)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"Old name","sections":[{"dscr":"Home"}]})"));

	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	EXPECT_EQ(loadedListData->getName(), "save"); //getSavePath() == <folder>\save.json, "val" is ignored
}

TEST_F(DataManagerTest, SaveWritesListNameAsVal)
{
	Filomena::getSafeListData()->setName("Bills 2026");

	ASSERT_TRUE(DataManager::saveData(getSavePath()));

	EXPECT_PRED_FORMAT2(::testing::IsSubstring, "\"val\":\"Bills 2026\"", readSaveFile());
}

TEST_F(DataManagerTest, RenameListFileMovesTheFile)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"save"})"));

	EXPECT_EQ(DataManager::renameListFile(getTestFolder(), "save", "Účty"), DataManager::RenameResult::Renamed);

	EXPECT_FALSE(std::filesystem::exists(getSavePath()));
	EXPECT_TRUE(std::filesystem::exists(filomena::getListFilePath(getTestFolder(), "Účty")));
}

TEST_F(DataManagerTest, RenameListFileWithoutFileChangesNothing)
{
	EXPECT_EQ(DataManager::renameListFile(getTestFolder(), "save", "other"), DataManager::RenameResult::NoFile);
	EXPECT_FALSE(std::filesystem::exists(filomena::getListFilePath(getTestFolder(), "other")));
}

TEST_F(DataManagerTest, RenameListFileNeverOverwritesAnotherList)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"save"})"));
	ASSERT_TRUE(DataManager::writeFileAtomically(filomena::getListFilePath(getTestFolder(), "other"), R"({"val":"other"})"));

	EXPECT_EQ(DataManager::renameListFile(getTestFolder(), "save", "other"), DataManager::RenameResult::AlreadyExists);

	EXPECT_TRUE(std::filesystem::exists(getSavePath()));
	EXPECT_NE(DataManager::loadData(filomena::getListFilePath(getTestFolder(), "other")), nullptr);
}

TEST_F(DataManagerTest, RenameListFileChangesLetterCase)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"save"})"));

	EXPECT_EQ(DataManager::renameListFile(getTestFolder(), "save", "SAVE"), DataManager::RenameResult::Renamed);

	bool hasUpperCaseFile = false;
	for (const auto& entry : std::filesystem::directory_iterator(getTestFolder()))
		hasUpperCaseFile |= entry.path().filename() == L"SAVE.json";
	EXPECT_TRUE(hasUpperCaseFile);
}

//totals

TEST_F(DataManagerTest, LoadCalculatesTotals)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"save","sections":[{"dscr":"Home","categories":[{"dscr":"Food","items":[{"val":"10"},{"val":"2,5"}]}]}]})"));

	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	ASSERT_EQ(loadedListData->getElements().size(), 1);
	ASSERT_EQ(loadedListData->getElements()[0]->getElements().size(), 1);
	EXPECT_EQ(loadedListData->getElements()[0]->getElements()[0]->getValue(), "12,5");
	EXPECT_EQ(loadedListData->getElements()[0]->getValue(), "12,5");
	EXPECT_EQ(loadedListData->getValue(), "12,5");
}

TEST_F(DataManagerTest, TotalsAreNotSaved)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	auto category = addCategory(*listData->editElements()[0], "Food");
	addItem(*category, "10");
	listData->recalculateValues();

	ASSERT_TRUE(DataManager::saveData(getSavePath()));

	EXPECT_EQ(countSubstrings(readSaveFile(), "\"val\""), 2u); //list name + item value
}

//ids and references

TEST_F(DataManagerTest, SaveAndLoadKeepsIdsAndReferences)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	auto rent = addCategory(*listData->editElements()[0], "Rent");
	auto fuel = addCategory(*listData->editElements()[0], "Fuel");
	addItem(*rent, "100");
	auto referencingItem = addItem(*fuel, "1");
	listData->recalculateValues();
	ASSERT_EQ(listData->setItemReference(referencingItem, rent->getId()), ListData::ReferenceResult::Set);
	listData->recalculateValues();
	const std::string listId = listData->getListId();
	const std::string sectionId = listData->getElements()[0]->getId();
	const std::string rentId = rent->getId();
	const std::string itemId = referencingItem->getId();

	ASSERT_TRUE(DataManager::saveData(getSavePath()));
	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	EXPECT_EQ(loadedListData->getListId(), listId);
	const auto& loadedSection = loadedListData->getElements()[0];
	EXPECT_EQ(loadedSection->getId(), sectionId);
	ASSERT_EQ(loadedSection->getElements().size(), 2u);
	const auto& loadedRent = loadedSection->getElements()[0];
	const auto& loadedItem = loadedSection->getElements()[1]->getElements()[0];
	EXPECT_EQ(loadedRent->getId(), rentId);
	EXPECT_EQ(loadedItem->getId(), itemId);
	EXPECT_EQ(loadedItem->getReferenceId(), rentId);
	EXPECT_EQ(loadedItem->getReferenceTarget(), loadedRent);
	EXPECT_EQ(loadedItem->getValue(), "100");
	EXPECT_EQ(loadedRent->getReferencingItems().size(), 1u);
	EXPECT_TRUE(loadedListData->takeBrokenReferences().empty());
}

TEST_F(DataManagerTest, LoadAssignsMissingIds)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"save","sections":[{"dscr":"Home","categories":[{"dscr":"Food","items":[{"val":"10"}]}]}]})"));

	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	EXPECT_TRUE(filomena::isValidReferenceId(loadedListData->getListId()));
	const auto& section = loadedListData->getElements()[0];
	EXPECT_TRUE(filomena::isValidReferenceId(section->getId()));
	EXPECT_TRUE(filomena::isValidReferenceId(section->getElements()[0]->getId()));
	EXPECT_TRUE(filomena::isValidReferenceId(section->getElements()[0]->getElements()[0]->getId()));
}

TEST_F(DataManagerTest, LoadBreaksUnknownReference)
{
	ASSERT_TRUE(writeSaveFile(R"({"val":"save","id":"list01","sections":[{"dscr":"Home","id":"sec001","categories":[{"dscr":"Food","id":"cat001","items":[{"val":"10","id":"itm001","ref":"zzzzzz"}]}]}]})"));

	const auto loadedListData = DataManager::loadData(getSavePath());

	ASSERT_NE(loadedListData, nullptr);
	const auto& item = loadedListData->getElements()[0]->getElements()[0]->getElements()[0];
	EXPECT_FALSE(item->hasReference());
	EXPECT_EQ(item->getValue(), "0");
	const auto broken = loadedListData->takeBrokenReferences();
	ASSERT_EQ(broken.size(), 1u);
	EXPECT_EQ(broken[0].m_categoryName, "Food");
	EXPECT_EQ(broken[0].m_referenceId, "zzzzzz");
}

TEST_F(DataManagerTest, NoReferenceKeyWithoutReference)
{
	auto listData = Filomena::getSafeListData();
	ASSERT_NE(listData, nullptr);

	listData->addSection("Home", "");
	auto category = addCategory(*listData->editElements()[0], "Food");
	addItem(*category, "10");
	listData->recalculateValues();

	ASSERT_TRUE(DataManager::saveData(getSavePath()));

	EXPECT_PRED_FORMAT2(::testing::IsNotSubstring, "\"ref\"", readSaveFile());
	EXPECT_EQ(countSubstrings(readSaveFile(), "\"id\""), 4u); //list, section, category, item
}
