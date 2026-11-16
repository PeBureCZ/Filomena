#pragma once

#include <memory>
#include <string>
#include <vector>
#include <filesystem>

#include "GlobalFunctions.h"

namespace Filomena
{
	/**application settings (singleton), saved in "<exe>\config.json"; every missing or invalid value falls back to its default below*/
	class Settings
	{
		/**passkey: only Settings can create an instance, std::make_unique still can call the public constructor*/
		struct ConstructorKey
		{
			explicit ConstructorKey() = default;
		};

	public:
		explicit Settings(ConstructorKey) {} //public constructor preserve singleton due to private ConstructorKey (no dynamic 'new' used)
		Settings(const Settings&) = delete;
		Settings(Settings&&) = delete;
		Settings& operator=(const Settings&) = delete;
		Settings& operator=(Settings&&) = delete;

		[[nodiscard]] static mgeCore::DecimalSeparator getItemValueSeparator() noexcept;
		[[nodiscard]] static size_t getValueMaxIntegerDigits() noexcept;
		[[nodiscard]] static size_t getValueMaxDecimals() noexcept;
		/**units offered in the unit menus (after "-" = no unit), never empty, never contains "-"*/
		[[nodiscard]] static const std::vector<std::string>& getAvailableUnits() noexcept;
		/**unit preselected for a new item: one of getAvailableUnits(), or empty == no unit*/
		[[nodiscard]] static const std::string& getDefaultUnit() noexcept;
		/**name of the list opened by "Otevřít poslední list" (its file is "<Saves>\<name>.json"), empty == none yet*/
		[[nodiscard]] static const std::string& getLastListName() noexcept;
		/**memory only, save() writes it; an invalid name is ignored*/
		static void setLastListName(const std::string& newName_utf8);

		[[nodiscard]] static std::filesystem::path getConfigFilePath();
		/**app start: loads the file, writes it back (with defaults) when it is missing or needed a repair*/
		static void loadOrRepair(const std::filesystem::path& path);
		/**resets everything to defaults first; false when the file is missing or had to be repaired (some value replaced by its default)*/
		[[nodiscard]] static bool load(const std::filesystem::path& path);
		/**creates the parent folder if needed; the old file stays untouched when saving fails*/
		[[nodiscard]] static bool save(const std::filesystem::path& path);
		/**re-creates the instance -> references from getAvailableUnits() taken before are invalid*/
		static void resetToDefaults();

	private:
		/**owner of the single instance, created on the first call*/
		[[nodiscard]] static std::unique_ptr<Settings>& getInstanceHolder() noexcept;
		[[nodiscard]] static Settings& getInstance() noexcept;

		mgeCore::DecimalSeparator m_itemValueSeparator = mgeCore::DecimalSeparator::DotAndComma;
		size_t m_valueMaxIntegerDigits = 7;
		size_t m_valueMaxDecimals = 2;
		std::vector<std::string> m_availableUnits = { "Kč", "kW" };
		std::string m_defaultUnit = "Kč"; //must be in m_availableUnits or empty
		std::string m_lastListName; //app state, not a user setting: a missing key is not a repair
	};
}
