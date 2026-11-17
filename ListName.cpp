#include "ListName.h"

#include <array>
#include <chrono>
#include <string_view>
#include <algorithm>
#include <format>
#include <system_error>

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
			//length in wchar_t like the rename field's input rule: a 4-byte character (outside the BMP) is a UTF-16 surrogate pair
			if (static_cast<unsigned char>(byte) >= 0xF0)
				length += 2;
			else if (!isUtf8ContinuationByte(byte))
				++length;
		}

		return length <= LIST_NAME_MAX_LENGTH && !isReservedName(name_utf8);
	}

	std::string getDateListName(const std::chrono::year_month_day& date)
	{
		return std::format("{:04}_{:02}_{:02}", static_cast<int>(date.year()), static_cast<unsigned int>(date.month()),
			static_cast<unsigned int>(date.day()));
	}

	std::string getFirstFreeListName(const std::filesystem::path& folder, const std::string& baseName_utf8)
	{
		auto isFree = [&folder](const std::string& name_utf8)
			{
				std::error_code errorCode;
				return !std::filesystem::exists(getListFilePath(folder, name_utf8), errorCode);
			};

		if (isFree(baseName_utf8))
			return baseName_utf8;

		for (int suffix = 1; ; ++suffix)
		{
			std::string name = baseName_utf8 + " (" + std::to_string(suffix) + ")";
			if (isFree(name))
				return name;
		}
	}

	std::string getDefaultListName(const std::filesystem::path& saveFolder)
	{
		//local date: the user's "today", not UTC
		const auto now = std::chrono::current_zone()->to_local(std::chrono::system_clock::now());
		const std::chrono::year_month_day today{ std::chrono::floor<std::chrono::days>(now) };
		return getFirstFreeListName(saveFolder, getDateListName(today));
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

	ListFileCheck checkListFileToOpen(const std::filesystem::path& file, const std::filesystem::path& saveFolder)
	{
		//equivalent(): the same folder under another letter case / spelling is still the save folder
		std::error_code errorCode;
		if (!std::filesystem::equivalent(file.parent_path(), saveFolder, errorCode) || errorCode)
			return ListFileCheck::OutsideSaveFolder;

		std::wstring extension = file.extension().wstring();
		std::ranges::transform(extension, extension.begin(), [](wchar_t character)
			{
				return (character >= L'A' && character <= L'Z') ? static_cast<wchar_t>(character - L'A' + L'a') : character;
			});
		if (extension != LIST_FILE_EXTENSION)
			return ListFileCheck::NotJsonFile;

		return isValidListName(getListNameFromPath(file)) ? ListFileCheck::Valid : ListFileCheck::InvalidName;
	}
}
