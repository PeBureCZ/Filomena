#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "InfoMessage.h"

TEST(InfoMessage, ShortTextIsOneLine)
{
	const auto lines = filomena::wrapMessageText(L"Krátký text.", 42);

	ASSERT_EQ(lines.size(), 1u);
	EXPECT_EQ(lines[0], L"Krátký text.");
}

TEST(InfoMessage, LongTextIsSplitAtSpaces)
{
	const auto lines = filomena::wrapMessageText(L"Hodnota položky se přebírá z odkazovaného prvku a nelze ji upravit.", 42);

	ASSERT_EQ(lines.size(), 2u);
	EXPECT_EQ(lines[0], L"Hodnota položky se přebírá z odkazovaného");
	EXPECT_EQ(lines[1], L"prvku a nelze ji upravit.");
}

TEST(InfoMessage, NoLineIsLongerThanTheLimit)
{
	const std::wstring text = L"aa bbb cccc ddddd eeeeee fffffff gggggggg hhhhhhhhh";
	for (const auto& line : filomena::wrapMessageText(text, 10))
	{
		EXPECT_LE(line.size(), 10u) << line;
		EXPECT_FALSE(line.empty());
		EXPECT_NE(line.front(), L' ');
		EXPECT_NE(line.back(), L' ');
	}
}

TEST(InfoMessage, LongWordIsSplit)
{
	const auto lines = filomena::wrapMessageText(L"ab abcdefghij", 4);

	ASSERT_EQ(lines.size(), 4u);
	EXPECT_EQ(lines[0], L"ab");
	EXPECT_EQ(lines[1], L"abcd");
	EXPECT_EQ(lines[2], L"efgh");
	EXPECT_EQ(lines[3], L"ij");
}

TEST(InfoMessage, EmptyAndSpacesGiveNoLines)
{
	EXPECT_TRUE(filomena::wrapMessageText(L"", 42).empty());
	EXPECT_TRUE(filomena::wrapMessageText(L"   ", 42).empty());
}

TEST(InfoMessage, RepeatedSpacesAreCollapsed)
{
	const auto lines = filomena::wrapMessageText(L"  a   b  ", 42);

	ASSERT_EQ(lines.size(), 1u);
	EXPECT_EQ(lines[0], L"a b");
}
