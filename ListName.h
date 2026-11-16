#pragma once

#include <string>
#include <string_view>
#include <filesystem>

//list name == file name of its save ("<Saves>\<name>.json"), so it may contain only characters a Windows file name accepts
namespace filomena
{
	constexpr size_t LIST_NAME_MAX_LENGTH = 16; //characters, INPUT_TEXT_SIZE_PXLS in the ~480 px rename field
	constexpr std::wstring_view LIST_FILE_EXTENSION = L".json";

	/**characters Windows does not accept in a file name: \ / : * ? " < > | and control characters*/
	[[nodiscard]] bool isForbiddenListNameChar(char32_t character) noexcept;
	/**removes leading / trailing spaces*/
	[[nodiscard]] std::string trimListName(const std::string& name_utf8);
	/**non-empty, trimmed, at most LIST_NAME_MAX_LENGTH characters, no forbidden character, not a reserved device name (CON, NUL, COM1...)*/
	[[nodiscard]] bool isValidListName(const std::string& name_utf8);
	/**name of a new list: the current year ("2026")*/
	[[nodiscard]] std::string getDefaultListName();

	/**"<folder>\<name>.json"*/
	[[nodiscard]] std::filesystem::path getListFilePath(const std::filesystem::path& folder, const std::string& name_utf8);
	/**file name without the extension, UTF-8*/
	[[nodiscard]] std::string getListNameFromPath(const std::filesystem::path& path);
}
