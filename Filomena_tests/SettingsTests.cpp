#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>

#include <gtest/gtest.h>

#include "Settings.h"

using Filomena::Settings;

//TEST_F with a fixture - own temp folder per test and default settings
class SettingsTest : public ::testing::Test
{
protected:
	void SetUp() override
	{
		const auto* testInfo = ::testing::UnitTest::GetInstance()->current_test_info();
		m_testFolder = std::filesystem::temp_directory_path() / "Filomena_tests" / testInfo->name();
		std::error_code errorCode;
		std::filesystem::remove_all(m_testFolder, errorCode);
		Settings::resetToDefaults();
	}

	void TearDown() override
	{
		std::error_code errorCode;
		std::filesystem::remove_all(m_testFolder, errorCode);
		Settings::resetToDefaults(); //the singleton outlives the test
	}

	[[nodiscard]] std::filesystem::path getConfigPath() const { return m_testFolder / "config.json"; }

	[[nodiscard]] std::string readConfigFile() const
	{
		std::ifstream file(getConfigPath(), std::ios::binary);
		return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
	}

	[[nodiscard]] bool writeConfigFile(std::string_view content) const
	{
		std::error_code errorCode;
		std::filesystem::create_directories(m_testFolder, errorCode);
		std::ofstream file(getConfigPath(), std::ios::binary | std::ios::trunc);
		file.write(content.data(), static_cast<std::streamsize>(content.size()));
		file.close();
		return !errorCode && !file.fail();
	}

	static void expectDefaults()
	{
		EXPECT_EQ(Settings::getItemValueSeparator(), mgeCore::DecimalSeparator::DotAndComma);
		EXPECT_EQ(Settings::getValueMaxIntegerDigits(), 7u);
		EXPECT_EQ(Settings::getValueMaxDecimals(), 2u);
		EXPECT_EQ(Settings::getAvailableUnits(), (std::vector<std::string>{ "Kč", "kW" }));
		EXPECT_EQ(Settings::getDefaultUnit(), "Kč");
	}

private:
	std::filesystem::path m_testFolder;
};

TEST_F(SettingsTest, DefaultsComeFromSource)
{
	expectDefaults();
}

TEST_F(SettingsTest, SaveAndLoadRoundTrip)
{
	ASSERT_TRUE(Settings::save(getConfigPath()));
	EXPECT_TRUE(Settings::load(getConfigPath()));
	expectDefaults();
}

TEST_F(SettingsTest, LoadReadsAllValues)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"comma","valueMaxIntegerDigits":9,"valueMaxDecimals":3,"defaultUnits":["€","m³","Kč"],"defaultUnit":"m³"})"));
	EXPECT_TRUE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getItemValueSeparator(), mgeCore::DecimalSeparator::Comma);
	EXPECT_EQ(Settings::getValueMaxIntegerDigits(), 9u);
	EXPECT_EQ(Settings::getValueMaxDecimals(), 3u);
	EXPECT_EQ(Settings::getAvailableUnits(), (std::vector<std::string>{ "€", "m³", "Kč" }));
	EXPECT_EQ(Settings::getDefaultUnit(), "m³");
}

TEST_F(SettingsTest, NoUnitAsDefaultIsSavedAsDash)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":7,"valueMaxDecimals":2,"defaultUnits":["Kč"],"defaultUnit":"-"})"));
	EXPECT_TRUE(Settings::load(getConfigPath()));
	EXPECT_TRUE(Settings::getDefaultUnit().empty());

	ASSERT_TRUE(Settings::save(getConfigPath()));
	EXPECT_NE(readConfigFile().find(R"("defaultUnit":"-")"), std::string::npos);
	EXPECT_TRUE(Settings::load(getConfigPath()));
	EXPECT_TRUE(Settings::getDefaultUnit().empty());
}

TEST_F(SettingsTest, DefaultUnitNotInUnitsFallsBackToSourceDefault)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":7,"valueMaxDecimals":2,"defaultUnits":["€","Kč"],"defaultUnit":"kW"})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getDefaultUnit(), "Kč");
}

TEST_F(SettingsTest, DefaultUnitNotInUnitsFallsBackToFirstUnitWithoutSourceDefault)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":7,"valueMaxDecimals":2,"defaultUnits":["€","m³"],"defaultUnit":"kW"})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getDefaultUnit(), "€");
}

TEST_F(SettingsTest, MissingDefaultUnitKeepsSourceDefaultWhenAvailable)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":7,"valueMaxDecimals":2,"defaultUnits":["kW","Kč"]})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getDefaultUnit(), "Kč");
}

TEST_F(SettingsTest, SourceDefaultUnitNotInLoadedUnitsFallsBackToFirstUnit)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":7,"valueMaxDecimals":2,"defaultUnits":["€","m³"]})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getDefaultUnit(), "€");
}

TEST_F(SettingsTest, LoadMissingFileKeepsDefaults)
{
	EXPECT_FALSE(Settings::load(getConfigPath()));
	expectDefaults();
}

TEST_F(SettingsTest, LoadInvalidJsonKeepsDefaults)
{
	ASSERT_TRUE(writeConfigFile("{ not json"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	expectDefaults();
}

TEST_F(SettingsTest, InvalidValuesFallBackToDefaults)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"semicolon","valueMaxIntegerDigits":0,"valueMaxDecimals":"2","defaultUnits":[]})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	expectDefaults();
}

TEST_F(SettingsTest, MissingKeyFallsBackToDefaultOthersAreKept)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":5,"valueMaxDecimals":1})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getItemValueSeparator(), mgeCore::DecimalSeparator::Dot);
	EXPECT_EQ(Settings::getValueMaxIntegerDigits(), 5u);
	EXPECT_EQ(Settings::getValueMaxDecimals(), 1u);
	EXPECT_EQ(Settings::getAvailableUnits(), (std::vector<std::string>{ "Kč", "kW" }));
}

TEST_F(SettingsTest, TooManyDigitsInTotalResetsDecimals)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":14,"valueMaxDecimals":5,"defaultUnits":["Kč"]})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getValueMaxIntegerDigits(), 14u);
	EXPECT_EQ(Settings::getValueMaxDecimals(), 2u);
}

TEST_F(SettingsTest, BadUnitsAreDropped)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":7,"valueMaxDecimals":2,"defaultUnits":["Kč","",5,"Kč","-","kWh"]})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getAvailableUnits(), (std::vector<std::string>{ "Kč", "kWh" }));
}

TEST_F(SettingsTest, UnknownKeyNeedsRepair)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":7,"valueMaxDecimals":2,"defaultUnits":["Kč"],"old":1})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getItemValueSeparator(), mgeCore::DecimalSeparator::Dot);
}

TEST_F(SettingsTest, LoadOrRepairCreatesMissingFile)
{
	Settings::loadOrRepair(getConfigPath());
	ASSERT_TRUE(std::filesystem::exists(getConfigPath()));
	EXPECT_TRUE(Settings::load(getConfigPath()));
	expectDefaults();
}

TEST_F(SettingsTest, LoadOrRepairRewritesDamagedFileKeepingValidValues)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"comma","valueMaxIntegerDigits":-3,"old":true})"));
	Settings::loadOrRepair(getConfigPath());

	EXPECT_TRUE(Settings::load(getConfigPath())); //repaired file is complete
	EXPECT_EQ(Settings::getItemValueSeparator(), mgeCore::DecimalSeparator::Comma);
	EXPECT_EQ(Settings::getValueMaxIntegerDigits(), 7u);
	EXPECT_EQ(readConfigFile().find("old"), std::string::npos);
}

TEST_F(SettingsTest, LoadOrRepairLeavesValidFileUntouched)
{
	const std::string content = R"({"itemValueSeparator":"comma","valueMaxIntegerDigits":9,"valueMaxDecimals":3,"defaultUnits":["€"],"defaultUnit":"€"})";
	ASSERT_TRUE(writeConfigFile(content));
	Settings::loadOrRepair(getConfigPath());
	EXPECT_EQ(readConfigFile(), content);
}

//last opened list (app state, optional key)

TEST_F(SettingsTest, LastListIsEmptyByDefaultAndNotSaved)
{
	EXPECT_TRUE(Settings::getLastListName().empty());
	ASSERT_TRUE(Settings::save(getConfigPath()));
	EXPECT_EQ(readConfigFile().find("lastList"), std::string::npos);
}

TEST_F(SettingsTest, LastListRoundTrip)
{
	Settings::setLastListName("Účty 2026");
	ASSERT_TRUE(Settings::save(getConfigPath()));
	EXPECT_TRUE(Settings::load(getConfigPath()));
	EXPECT_EQ(Settings::getLastListName(), "Účty 2026");
}

TEST_F(SettingsTest, MissingLastListNeedsNoRepair)
{
	const std::string content = R"({"itemValueSeparator":"comma","valueMaxIntegerDigits":9,"valueMaxDecimals":3,"defaultUnits":["€"],"defaultUnit":"€"})";
	ASSERT_TRUE(writeConfigFile(content));
	EXPECT_TRUE(Settings::load(getConfigPath()));
	EXPECT_TRUE(Settings::getLastListName().empty());
}

TEST_F(SettingsTest, InvalidLastListIsDropped)
{
	ASSERT_TRUE(writeConfigFile(R"({"itemValueSeparator":"dot","valueMaxIntegerDigits":7,"valueMaxDecimals":2,"defaultUnits":["Kč"],"defaultUnit":"Kč","lastList":"a/b"})"));
	EXPECT_FALSE(Settings::load(getConfigPath()));
	EXPECT_TRUE(Settings::getLastListName().empty());
}
