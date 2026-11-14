#pragma once

#include "MgeActor.h"

#include <memory>
#include <string>
#include <string_view>
#include <optional>
#include <filesystem>


class ListData;
class BudgetElement;

namespace mjs
{
	class JsonValue;
	class JsonObject;
	class JsonArray;
}

class DataManager : public MgeActor
{
public:
	[[nodiscard]] static std::filesystem::path getSaveFilePath();
	/**nullptr when the file does not exist or cannot be parsed*/
	[[nodiscard]] static std::shared_ptr<ListData> loadData(const std::filesystem::path& path);
	/**creates the parent folder if needed; the old file stays untouched when saving fails*/
	[[nodiscard]] static bool saveData(const std::filesystem::path& path);
	/**creates the parent folder, writes into "<path>.tmp" first, then replaces <path> in one step -> a crash never leaves a half-written file*/
	[[nodiscard]] static bool writeFileAtomically(const std::filesystem::path& path, std::string_view content);

private:

	/**all sections of the list (with their categories and items) as a JSON array, in the original order*/
	[[nodiscard]] static mjs::JsonArray buildSections(const ListData& listData);
	[[nodiscard]] static mjs::JsonObject buildCategory(const BudgetElement& category);

	/**string value of the key of a section / category / item object*/
	[[nodiscard]] static std::optional<std::string> readString(const mjs::JsonValue& elementData, std::string_view key);
	/**value of the "img" key, empty (== default icon) when it is missing*/
	[[nodiscard]] static std::string readIconName(const mjs::JsonValue& elementData);
	static void loadSection(const mjs::JsonValue& sectionData, ListData& loadedListData);
	static void loadCategory(const mjs::JsonValue& categoryData, BudgetElement& section);
	static void loadItems(const mjs::JsonValue& itemsData, BudgetElement& category);
	static void loadItem(const mjs::JsonValue& itemData, BudgetElement& category);
};

