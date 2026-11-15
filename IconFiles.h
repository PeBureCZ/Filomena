#pragma once
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "BasicTypes.h"

namespace filomena
{
	/**width x height from the IHDR chunk of a PNG file; nullopt == not a readable PNG (missing file, wrong signature or header)*/
	[[nodiscard]] std::optional<ISize> readPngSize(const std::filesystem::path& file);

	/**names (UTF-8, without extension) of the *.png files directly in the folder that are PNG images of iconSize, sorted;
	other files, wrong sizes, subfolders and a missing folder are skipped*/
	[[nodiscard]] std::vector<std::string> findIconNames(const std::filesystem::path& folder, const ISize& iconSize);
}
