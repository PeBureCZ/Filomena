#include <filesystem>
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

TEST(ListNameTest, ReservedDeviceNamesAreInvalid)
{
	EXPECT_FALSE(isValidListName("CON"));
	EXPECT_FALSE(isValidListName("nul"));
	EXPECT_FALSE(isValidListName("Com1"));
	EXPECT_FALSE(isValidListName("lpt9.abc"));
}

TEST(ListNameTest, DefaultNameIsValidYear)
{
	const std::string name = getDefaultListName();
	EXPECT_TRUE(isValidListName(name));
	EXPECT_EQ(name.size(), 4u);
}

TEST(ListNameTest, FilePathRoundTripKeepsUtf8)
{
	const std::filesystem::path folder = std::filesystem::temp_directory_path();
	const std::string name = "Účty ř.2";
	const auto path = getListFilePath(folder, name);
	EXPECT_EQ(path.parent_path(), folder);
	EXPECT_EQ(path.extension(), L".json");
	EXPECT_EQ(getListNameFromPath(path), name);
}
