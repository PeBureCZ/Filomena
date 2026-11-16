#include "ListName.h"

#include <array>
#include <chrono>
#include <string_view>
#include <algorithm>

namespace
{
	constexpr std::string_view FORBIDDEN_CHARS = "\\/:*?\"<>|";
	//Windows device names: "CON.json" can't be a normal file
	constexpr std::array<std::string_view, 22> RESERVED_NAMES =
	{
		"CON", "PRN", "AUX", "NUL",
		"COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7", "COM8", "COM9",
		"LPT1", "LPT2", "LPT3", "LPT4", "LPT5", "LPT6", "LPT7", "LPT8", "LPT9"
	};

	[[nodiscard]] bool isUtf8ContinuationByte(char byte) noexcept
	{
		return (static_cast<unsigned char>(byte) & 0xC0) == 0x80;
	}

	[[nodiscard]] bool isReservedName(const std::string& name_utf8)
	{
		//Windows ignores everything from the first dot: "con.abc" is reserved too
		std::string baseName = name_utf8.substr(0, name_utf8.find('.'));
		std::ranges::transform(baseName, baseName.begin(), [](char character)
			{
				return (character >= 'a' && character <= 'z') ? static_cast<char>(character - 'a' + 'A') : character;
			});
		return std::ranges::find(RESERVED_NAMES, baseName) != RESERVED_NAMES.end();
	}
}

namespace filomena
{
	bool isForbiddenListNameChar(char32_t character) noexcept
	{
		if (character < 0x20 || character == 0x7F)
			return true;
		return character < 0x80 && FORBIDDEN_CHARS.find(static_cast<char>(character)) != std::string_view::npos;
	}

	std::string trimListName(const std::string& name_utf8)
	{
		const size_t first = name_utf8.find_first_not_of(' ');
		if (first == std::string::npos)
			return {};
		const size_t last = name_utf8.find_last_not_of(' ');
		return name_utf8.substr(first, last - first + 1);
	}

	bool isValidListName(const std::string& name_utf8)
	{
		if (name_utf8.empty() || trimListName(name_utf8) != name_utf8)
			return false;

		size_t length = 0;
		for (char byte : name_utf8)
		{
			//forbidden characters are ASCII: a byte of a multi-byte character is never one of them
			if (static_cast<unsigned char>(byte) < 0x80 && isForbiddenListNameChar(static_cast<char32_t>(byte)))
				return false;
			if (!isUtf8ContinuationByte(byte))
				++length;
		}

		return length <= LIST_NAME_MAX_LENGTH && !isReservedName(name_utf8);
	}

	std::string getDefaultListName()
	{
		const std::chrono::year_month_day today{ std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now()) };
		return std::to_string(static_cast<int>(today.year()));
	}

	std::filesystem::path getListFilePath(const std::filesystem::path& folder, const std::string& name_utf8)
	{
		//never path(std::string): MSVC reads it as ANSI
		std::filesystem::path fileName(std::u8string(name_utf8.begin(), name_utf8.end()));
		fileName += LIST_FILE_EXTENSION;
		return folder / fileName;
	}

	std::string getListNameFromPath(const std::filesystem::path& path)
	{
		const std::u8string stem = path.stem().u8string();
		return std::string(stem.begin(), stem.end());
	}
}
