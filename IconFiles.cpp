#include "IconFiles.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cwctype>
#include <fstream>
#include <limits>

namespace
{
	constexpr std::array<unsigned char, 8> PNG_SIGNATURE{ 0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n' };
	constexpr size_t PNG_HEADER_SIZE = 24; //signature + IHDR length + "IHDR" + width + height
	constexpr size_t IHDR_TYPE_OFFSET = 12;
	constexpr size_t WIDTH_OFFSET = 16;
	constexpr size_t HEIGHT_OFFSET = 20;

	[[nodiscard]] uint32_t readBigEndian32(const std::array<unsigned char, PNG_HEADER_SIZE>& bytes, size_t offset)
	{
		return (static_cast<uint32_t>(bytes[offset]) << 24) | (static_cast<uint32_t>(bytes[offset + 1]) << 16)
			| (static_cast<uint32_t>(bytes[offset + 2]) << 8) | static_cast<uint32_t>(bytes[offset + 3]);
	}

	[[nodiscard]] bool hasPngExtension(const std::filesystem::path& file)
	{
		std::wstring extension = file.extension().wstring();
		std::transform(extension.begin(), extension.end(), extension.begin(), [](wchar_t ch) { return static_cast<wchar_t>(std::towlower(ch)); });
		return extension == L".png";
	}

	[[nodiscard]] std::string toUtf8(const std::u8string& text)
	{
		return std::string(reinterpret_cast<const char*>(text.data()), text.size());
	}
}

namespace filomena
{
	std::optional<ISize> readPngSize(const std::filesystem::path& file)
	{
		std::ifstream stream(file, std::ios::binary);
		if (!stream)
			return std::nullopt;

		std::array<unsigned char, PNG_HEADER_SIZE> bytes{};
		if (!stream.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size())))
			return std::nullopt;

		if (!std::equal(PNG_SIGNATURE.begin(), PNG_SIGNATURE.end(), bytes.begin()))
			return std::nullopt;
		if (bytes[IHDR_TYPE_OFFSET] != 'I' || bytes[IHDR_TYPE_OFFSET + 1] != 'H' || bytes[IHDR_TYPE_OFFSET + 2] != 'D' || bytes[IHDR_TYPE_OFFSET + 3] != 'R')
			return std::nullopt;

		const uint32_t width = readBigEndian32(bytes, WIDTH_OFFSET);
		const uint32_t height = readBigEndian32(bytes, HEIGHT_OFFSET);
		constexpr uint32_t maxSize = static_cast<uint32_t>((std::numeric_limits<int>::max)());
		if (width == 0 || height == 0 || width > maxSize || height > maxSize)
			return std::nullopt;

		return ISize(static_cast<int>(width), static_cast<int>(height));
	}

	std::vector<std::string> findIconNames(const std::filesystem::path& folder, const ISize& iconSize)
	{
		std::vector<std::string> names;
		std::error_code errorCode;
		std::filesystem::directory_iterator folder_it(folder, errorCode);
		if (errorCode)
			return names;

		for (const auto& entry : folder_it)
		{
			if (!entry.is_regular_file(errorCode) || !hasPngExtension(entry.path()))
				continue;

			const auto size_opt = readPngSize(entry.path());
			if (size_opt && size_opt.value() == iconSize)
				names.push_back(toUtf8(entry.path().stem().u8string()));
		}

		std::sort(names.begin(), names.end());
		return names;
	}
}
