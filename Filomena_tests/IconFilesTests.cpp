#include <array>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "IconFiles.h"

namespace
{
	//PNG signature + IHDR chunk start (length 13, "IHDR", width, height big-endian); enough for readPngSize()
	[[nodiscard]] std::vector<unsigned char> makePngHeader(uint32_t width, uint32_t height)
	{
		std::vector<unsigned char> bytes{ 0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n', 0, 0, 0, 13, 'I', 'H', 'D', 'R' };
		for (uint32_t value : { width, height })
			for (int shift = 24; shift >= 0; shift -= 8)
				bytes.push_back(static_cast<unsigned char>(value >> shift));
		bytes.insert(bytes.end(), { 8, 6, 0, 0, 0 }); //bit depth, color type, compression, filter, interlace
		return bytes;
	}
}

//TEST_F with a fixture - own temp folder per test
class IconFilesTest : public ::testing::Test
{
protected:
	void SetUp() override
	{
		const auto* testInfo = ::testing::UnitTest::GetInstance()->current_test_info();
		m_testFolder = std::filesystem::temp_directory_path() / "Filomena_tests" / testInfo->name();
		std::error_code errorCode;
		std::filesystem::remove_all(m_testFolder, errorCode);
		std::filesystem::create_directories(m_testFolder);
	}

	void TearDown() override
	{
		std::error_code errorCode;
		std::filesystem::remove_all(m_testFolder, errorCode);
	}

	void writeFile(const std::filesystem::path& name, const std::vector<unsigned char>& bytes) const
	{
		std::ofstream file(m_testFolder / name, std::ios::binary);
		file.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
	}

	std::filesystem::path m_testFolder;
};

TEST_F(IconFilesTest, ReadPngSizeReadsWidthAndHeight)
{
	writeFile("icon.png", makePngHeader(60, 45));
	const auto size_opt = filomena::readPngSize(m_testFolder / "icon.png");
	ASSERT_TRUE(size_opt.has_value());
	EXPECT_EQ(size_opt->width, 60);
	EXPECT_EQ(size_opt->height, 45);
}

TEST_F(IconFilesTest, ReadPngSizeRejectsNonPng)
{
	std::vector<unsigned char> notPng = makePngHeader(60, 60);
	notPng[1] = 'X'; //broken signature
	writeFile("broken.png", notPng);
	writeFile("short.png", { 0x89, 'P', 'N', 'G' });

	EXPECT_FALSE(filomena::readPngSize(m_testFolder / "broken.png").has_value());
	EXPECT_FALSE(filomena::readPngSize(m_testFolder / "short.png").has_value());
	EXPECT_FALSE(filomena::readPngSize(m_testFolder / "missing.png").has_value());
}

TEST_F(IconFilesTest, ReadPngSizeRejectsZeroSize)
{
	writeFile("empty.png", makePngHeader(0, 60));
	EXPECT_FALSE(filomena::readPngSize(m_testFolder / "empty.png").has_value());
}

TEST_F(IconFilesTest, FindIconNamesKeepsOnlyPngsOfTheSizeSorted)
{
	writeFile("icon_food.png", makePngHeader(60, 60));
	writeFile("icon_bank.PNG", makePngHeader(60, 60)); //extension case does not matter
	writeFile("icon_big.png", makePngHeader(64, 64)); //wrong size
	writeFile("icon_text.png", { 'n', 'o', 't', ' ', 'p', 'n', 'g' }); //not a PNG
	writeFile("icon_jpg.jpg", makePngHeader(60, 60)); //wrong extension
	std::filesystem::create_directories(m_testFolder / "sub.png"); //folder, not a file

	const std::vector<std::string> names = filomena::findIconNames(m_testFolder, ISize(60, 60));
	EXPECT_EQ(names, (std::vector<std::string>{ "icon_bank", "icon_food" }));
}

TEST_F(IconFilesTest, FindIconNamesReturnsUtf8Names)
{
	writeFile(std::filesystem::path(u8"ikona_květina.png"), makePngHeader(60, 60));
	const std::vector<std::string> names = filomena::findIconNames(m_testFolder, ISize(60, 60));
	ASSERT_EQ(names.size(), 1u);
	EXPECT_EQ(names[0], "ikona_květina");
}

TEST_F(IconFilesTest, FindIconNamesOfMissingFolderIsEmpty)
{
	EXPECT_TRUE(filomena::findIconNames(m_testFolder / "missing", ISize(60, 60)).empty());
}
