#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>

#include <gtest/gtest.h>

#include "ListName.h"

using namespace filomena;

TEST(ListNameTest, ForbiddenCharacters)
{
	for (char32_t character : U"\\/:*?\"<>|")
	{
		if (character != 0)
			EXPECT_TRUE(isForbiddenListNameChar(character)) << static_cast<uint32_t>(character);
	}
	EXPECT_TRUE(isForbiddenListNameChar(U'\t'));
	EXPECT_TRUE(isForbiddenListNameChar(U'\n'));
	EXPECT_FALSE(isForbiddenListNameChar(U'a'));
	EXPECT_FALSE(isForbiddenListNameChar(U' '));
	EXPECT_FALSE(isForbiddenListNameChar(U'.'));
	EXPECT_FALSE(isForbiddenListNameChar(U'ř'));
}

TEST(ListNameTest, TrimRemovesOuterSpacesOnly)
{
	EXPECT_EQ(trimListName("  Rozpočet 2026  "), "Rozpočet 2026");
	EXPECT_EQ(trimListName("   "), "");
	EXPECT_EQ(trimListName(""), "");
	EXPECT_EQ(trimListName("a"), "a");
}

TEST(ListNameTest, ValidNames)
{
	EXPECT_TRUE(isValidListName("2026"));
	EXPECT_TRUE(isValidListName("Rozpočet domácnosti"));
	EXPECT_TRUE(isValidListName("a.b"));
	EXPECT_TRUE(isValidListName("CONTO")); //only exact device names are reserved
	EXPECT_TRUE(isValidListName(std::string(LIST_NAME_MAX_LENGTH, 'x')));
	EXPECT_TRUE(isValidListName("ěščřžýáíéůúěščř")); //multi-byte characters count as one
}

TEST(ListNameTest, InvalidNames)
{
	EXPECT_FALSE(isValidListName(""));
	EXPECT_FALSE(isValidListName(" 2026"));
	EXPECT_FALSE(isValidListName("2026 "));
	EXPECT_FALSE(isValidListName("a/b"));
	EXPECT_FALSE(isValidListName("a:b"));
	EXPECT_FALSE(isValidListName(std::string(LIST_NAME_MAX_LENGTH + 1, 'x')));
}

TEST(ListNameTest, LengthCountsWideChars)
{
	static_assert(LIST_NAME_MAX_LENGTH == 20);
	EXPECT_TRUE(isValidListName("ěščřžýáíéůěščřžýáíéů")); //20 two-byte characters == 20 wchar_t
	EXPECT_FALSE(isValidListName("ěščřžýáíéůěščřžýáíéůú")); //21
	EXPECT_TRUE(isValidListName("😀😀😀😀😀😀😀😀😀😀")); //outside the BMP: 2 wchar_t each == 20
	EXPECT_FALSE(isValidListName("😀😀😀😀😀😀😀😀😀😀a")); //21
}

TEST(ListNameTest, ReservedDeviceNamesAreInvalid)
{
	EXPECT_FALSE(isValidListName("CON"));
	EXPECT_FALSE(isValidListName("nul"));
	EXPECT_FALSE(isValidListName("Com1"));
	EXPECT_FALSE(isValidListName("lpt9.abc"));
}

TEST(ListNameTest, DateNameFormat)
{
	using namespace std::chrono;
	EXPECT_EQ(getDateListName(year_month_day(year(2026), month(11), day(16))), "2026_11_16");
	EXPECT_EQ(getDateListName(year_month_day(year(2027), month(1), day(5))), "2027_01_05");
}

TEST(ListNameTest, FirstFreeNameAddsSuffix)
{
	const auto folder = std::filesystem::temp_directory_path() / "Filomena_tests" / "FirstFreeNameAddsSuffix";
	std::error_code errorCode;
	std::filesystem::remove_all(folder, errorCode);

	//missing folder: nothing exists yet
	EXPECT_EQ(getFirstFreeListName(folder, "2026_11_16"), "2026_11_16");

	std::filesystem::create_directories(folder);
	auto touch = [&folder](const std::string& name) { std::ofstream(getListFilePath(folder, name)) << "{}"; };
	touch("2026_11_16");
	EXPECT_EQ(getFirstFreeListName(folder, "2026_11_16"), "2026_11_16 (1)");
	touch("2026_11_16 (1)");
	touch("2026_11_16 (3)");
	EXPECT_EQ(getFirstFreeListName(folder, "2026_11_16"), "2026_11_16 (2)");

	std::filesystem::remove_all(folder, errorCode);
}

TEST(ListNameTest, DefaultNameIsValidDate)
{
	const auto folder = std::filesystem::temp_directory_path() / "Filomena_tests" / "DefaultNameIsValidDate_missing";
	const std::string name = getDefaultListName(folder);
	EXPECT_TRUE(isValidListName(name));
	ASSERT_EQ(name.size(), 10u); //YYYY_MM_DD
	EXPECT_EQ(name[4], '_');
	EXPECT_EQ(name[7], '_');
	EXPECT_TRUE(isValidListName(name + " (999)")); //suffixes still fit LIST_NAME_MAX_LENGTH
}

TEST(ListNameTest, FilePathRoundTripKeepsUtf8)
{
	//not temp_directory_path() alone: it ends with '\', parent_path() does not
	const std::filesystem::path folder = std::filesystem::temp_directory_path() / "Filomena_tests";
	const std::string name = "Účty ř.2";
	const auto path = getListFilePath(folder, name);
	//compared as strings: gtest 1.8.1 prints a failed std::filesystem::path by endless recursion (stack overflow)
	EXPECT_EQ(path.parent_path().wstring(), folder.wstring());
	EXPECT_EQ(path.extension().wstring(), L".json");
	EXPECT_EQ(getListNameFromPath(path), name);
}

TEST(ListNameTest, CheckListFileToOpen)
{
	const auto saveFolder = std::filesystem::temp_directory_path() / "Filomena_tests" / "CheckListFileToOpen" / "Saves";
	const auto otherFolder = saveFolder.parent_path() / "Other";
	std::error_code errorCode;
	std::filesystem::remove_all(saveFolder.parent_path(), errorCode);
	std::filesystem::create_directories(saveFolder);
	std::filesystem::create_directories(otherFolder);

	EXPECT_EQ(checkListFileToOpen(saveFolder / L"Účty.json", saveFolder), ListFileCheck::Valid);
	EXPECT_EQ(checkListFileToOpen(saveFolder / L"2026.JSON", saveFolder), ListFileCheck::Valid);
	//the same folder, other spelling
	EXPECT_EQ(checkListFileToOpen(saveFolder / L".." / L"Saves" / L"2026.json", saveFolder), ListFileCheck::Valid);
	EXPECT_EQ(checkListFileToOpen(saveFolder.parent_path() / L"SAVES" / L"2026.json", saveFolder), ListFileCheck::Valid);

	EXPECT_EQ(checkListFileToOpen(otherFolder / L"2026.json", saveFolder), ListFileCheck::OutsideSaveFolder);
	EXPECT_EQ(checkListFileToOpen(saveFolder / L"Sub" / L"2026.json", saveFolder), ListFileCheck::OutsideSaveFolder); //missing subfolder
	EXPECT_EQ(checkListFileToOpen(saveFolder / L"2026.json", saveFolder / L"Missing"), ListFileCheck::OutsideSaveFolder);

	EXPECT_EQ(checkListFileToOpen(saveFolder / L"2026.txt", saveFolder), ListFileCheck::NotJsonFile);
	EXPECT_EQ(checkListFileToOpen(saveFolder / L"2026", saveFolder), ListFileCheck::NotJsonFile);
	EXPECT_EQ(checkListFileToOpen(saveFolder / L"2026.json.tmp", saveFolder), ListFileCheck::NotJsonFile);

	EXPECT_EQ(checkListFileToOpen(saveFolder / L"Název delší než dvacet znaků.json", saveFolder), ListFileCheck::InvalidName);
	EXPECT_EQ(checkListFileToOpen(saveFolder / L"CON.json", saveFolder), ListFileCheck::InvalidName);
	EXPECT_EQ(checkListFileToOpen(saveFolder / L" 2026.json", saveFolder), ListFileCheck::InvalidName);

	std::filesystem::remove_all(saveFolder.parent_path(), errorCode);
}
