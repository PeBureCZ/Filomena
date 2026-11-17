#include <set>
#include <string>

#include <gtest/gtest.h>

#include "ReferenceId.h"

TEST(ReferenceId, ValidIdHasSixAlphanumericCharacters)
{
	EXPECT_TRUE(filomena::isValidReferenceId("ahd8dA"));
	EXPECT_TRUE(filomena::isValidReferenceId("ZZZ999"));

	EXPECT_FALSE(filomena::isValidReferenceId(""));
	EXPECT_FALSE(filomena::isValidReferenceId("ahd8d")); //too short
	EXPECT_FALSE(filomena::isValidReferenceId("ahd8dAx")); //too long
	EXPECT_FALSE(filomena::isValidReferenceId("ahd_dA"));
	EXPECT_FALSE(filomena::isValidReferenceId("ahd dA"));
	EXPECT_FALSE(filomena::isValidReferenceId("ahdědA")); //UTF-8 bytes
}

TEST(ReferenceId, IdCharacters)
{
	EXPECT_TRUE(filomena::isReferenceIdChar(L'a'));
	EXPECT_TRUE(filomena::isReferenceIdChar(L'Z'));
	EXPECT_TRUE(filomena::isReferenceIdChar(L'0'));
	EXPECT_FALSE(filomena::isReferenceIdChar(L'-'));
	EXPECT_FALSE(filomena::isReferenceIdChar(L'ě'));
	EXPECT_FALSE(filomena::isReferenceIdChar(L'|'));
}

TEST(ReferenceId, GeneratedIdsAreValidAndVary)
{
	std::set<std::string> ids;
	for (int i = 0; i < 100; ++i)
	{
		const auto id = filomena::generateReferenceId();
		EXPECT_TRUE(filomena::isValidReferenceId(id)) << id;
		ids.insert(id);
	}
	EXPECT_GT(ids.size(), 95u); //62^6 combinations: a repeat in 100 is practically impossible
}

TEST(ReferenceId, CopiedIdIsKept)
{
	filomena::copyReferenceId("abc123");
	EXPECT_EQ(filomena::getCopiedReferenceId(), "abc123");

	filomena::copyReferenceId("");
	EXPECT_TRUE(filomena::getCopiedReferenceId().empty());
}
