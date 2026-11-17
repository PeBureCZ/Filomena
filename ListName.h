#pragma once

#include <string>
#include <string_view>
#include <filesystem>
#include <chrono>

//list name == file name of its save ("<Saves>\<name>.json"), so it may contain only characters a Windows file name accepts
namespace filomena
{
	constexpr size_t LIST_NAME_MAX_LENGTH = 20; //wchar_t (UTF-16 units, like the input rule), INPUT_TEXT_SIZE_PXLS in the ~600 px rename field
	constexpr std::wstring_view LIST_FILE_EXTENSION = L".json";

	/**characters Windows does not accept in a file name: \ / : * ? " < > | and control characters*/
	[[nodiscard]] bool isForbiddenListNameChar(char32_t character) noexcept;
	/**removes leading / trailing spaces*/
	[[nodiscard]] std::string trimListName(const std::string& name_utf8);
	/**non-empty, trimmed, at most LIST_NAME_MAX_LENGTH wchar_t (a character outside the BMP counts 2), no forbidden character, not a reserved device name (CON, NUL, COM1...)*/
	[[nodiscard]] bool isValidListName(const std::string& name_utf8);
	/**date as a list name: "YYYY_MM_DD" ("2026_11_16")*/
	[[nodiscard]] std::string getDateListName(const std::chrono::year_month_day& date);
	/**baseName when "<folder>\<baseName>.json" does not exist, otherwise the first free "<baseName> (1)", "<baseName> (2)"...*/
	[[nodiscard]] std::string getFirstFreeListName(const std::filesystem::path& folder, const std::string& baseName_utf8);
	/**name of a new list: today's local date ("2026_11_16"), with a " (n)" suffix when its file already exists in saveFolder*/
	[[nodiscard]] std::string getDefaultListName(const std::filesystem::path& saveFolder);

	/**"<folder>\<name>.json"*/
	[[nodiscard]] std::filesystem::path getListFilePath(const std::filesystem::path& folder, const std::string& name_utf8);
	/**file name without the extension, UTF-8*/
	[[nodiscard]] std::string getListNameFromPath(const std::filesystem::path& path);

	enum class ListFileCheck
	{
		Valid,
		OutsideSaveFolder, //lists are saved / renamed / remembered only in the save folder
		NotJsonFile,
		InvalidName, //the file name is not a valid list name (isValidListName())
	};

	/**a file picked to be opened as a list: "<saveFolder>\<valid list name>.json" (extension in any letter case);
	the folder is compared as the same directory on disk, both must exist*/
	[[nodiscard]] ListFileCheck checkListFileToOpen(const std::filesystem::path& file, const std::filesystem::path& saveFolder);
}
