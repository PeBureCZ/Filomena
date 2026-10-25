#include "DataManager.h"

#include <string_view>
#include <fstream>

#include "ListData.h"
#include "microJson.h"
#include "BudgetElement.h"

constexpr std::string_view NAME = "name";
constexpr std::string_view SECTIONS = "sections";
constexpr std::string_view CATEGORIES = "categories";
constexpr std::string_view IMAGE = "img";
constexpr std::string_view DESCRIPTION = "dscr";
constexpr std::string_view ITEMS = "items";
constexpr std::string_view VALUE = "val";
constexpr std::string_view SECTION_INDEX = "secIndx";
constexpr std::string_view CATEGORY_INDEX = "catIndx";

constexpr std::wstring_view SAVE_FOLDER = L"Saves";
constexpr std::wstring_view TEMP_SAVE_FILE_NAME = L"output1.json";
constexpr std::wstring_view UNFINISHED_SAVE_EXTENSION = L".tmp";

std::filesystem::path DataManager::getSaveFilePath()
{
	return std::filesystem::path(mgeCore::getWExecutablePath()) / SAVE_FOLDER / TEMP_SAVE_FILE_NAME;
}

std::shared_ptr<ListData> DataManager::loadData(const std::filesystem::path& path)
{
	std::error_code errorCode;
	if (!std::filesystem::exists(path, errorCode))
		return nullptr; //nothing saved yet -> caller keeps the empty list

	auto root_opt = mjs::JsonParser::parse(path.wstring());

	_ASSERT(root_opt);
	if (!root_opt)
		return nullptr;

	auto data = std::make_shared<ListData>();
	std::optional<size_t> activeSectionIndex_opt = std::nullopt;
	std::optional<size_t> activeCategoryIndex_opt = std::nullopt;

	for (const auto& [key, value] : root_opt->getObject())
	{
		if (key == SECTION_INDEX && value.isNumber())
		{
			int64_t index = value.asInt();
			_ASSERT(index >= 0);
			if (index >= 0)
				activeSectionIndex_opt = static_cast<size_t>(index);
		}
		else if (key == CATEGORY_INDEX && value.isNumber())
		{
			int64_t index = value.asInt();
			_ASSERT(index >= 0);
			if (index >= 0)
				activeCategoryIndex_opt = static_cast<size_t>(index);
		}
		else if (key == NAME && value.isString())
		{
			//not used yet - there is only one list ("2026")
		}
		else if (key == SECTIONS && value.isArray())
		{
			for (const auto& sectionData : value.asArray())
				loadSection(sectionData, *data);
		}
		else
		{
			_ASSERT(false); //unhandled
		}
	}

	auto& sections = data->getElements();
	if (sections.empty())
		return data;

	//without a saved index the last section stays active (same as before)
	size_t usedSectionIndex = activeSectionIndex_opt.value_or(sections.size() - 1);
	_ASSERT(usedSectionIndex < sections.size());
	if (usedSectionIndex >= sections.size())
		usedSectionIndex = sections.size() - 1;
	data->setActiveSection(usedSectionIndex);

	if (activeCategoryIndex_opt.has_value())
	{
		auto usedCategoryIndex = activeCategoryIndex_opt.value();
		auto& usedSection = sections[usedSectionIndex];
		_ASSERT(usedCategoryIndex < usedSection->getElements().size());
		if (usedCategoryIndex < usedSection->getElements().size())
			usedSection->setActiveElement(usedCategoryIndex);
	}

	return data;
}

std::optional<std::string> DataManager::readName(const mjs::JsonValue& elementData)
{
	const auto& element = elementData.asObject();
	auto name_it = element.find(std::string(NAME));
	if (name_it == element.end() || !name_it->second.isString())
		return std::nullopt;
	return name_it->second.asString();
}

void DataManager::loadSection(const mjs::JsonValue& sectionData, ListData& loadedListData)
{
	_ASSERT(sectionData.isObject());
	if (!sectionData.isObject())
		return;

	auto name_opt = readName(sectionData);
	_ASSERT(name_opt);
	if (!name_opt)
		return;

	loadedListData.addSection(name_opt.value());
	auto& section = loadedListData.editElements().back();

	for (const auto& [key, value] : sectionData.asObject())
	{
		if (key == CATEGORIES && value.isArray())
		{
			for (const auto& categoryData : value.asArray())
				loadCategory(categoryData, *section);
		}
		else if (key != NAME)
		{
			_ASSERT(false); //unhandled
		}
	}

	//the last category stays active (same as before), the saved index can override it for the active section
	if (!section->getElements().empty())
		section->setActiveElement(section->getElements().size() - 1);
}

void DataManager::loadCategory(const mjs::JsonValue& categoryData, BudgetElement& section)
{
	_ASSERT(categoryData.isObject());
	if (!categoryData.isObject())
		return;

	auto name_opt = readName(categoryData);
	_ASSERT(name_opt);
	if (!name_opt)
		return;

	auto category = std::make_shared<BudgetElement>(name_opt.value(), BudgetElement::ElemendType::Category);
	for (const auto& [key, value] : categoryData.asObject())
	{
		if (key == ITEMS)
		{
			loadItems(value, *category);
		}
		else if (key == IMAGE || key == DESCRIPTION)
		{
			//nothing yet
		}
		else if (key != NAME)
		{
			_ASSERT(false); //unhandled
		}
	}
	section.editElements().push_back(std::move(category));
}

void DataManager::loadItems(const mjs::JsonValue& itemsData, BudgetElement& category)
{
	_ASSERT(itemsData.isArray());
	if (!itemsData.isArray())
		return;

	for (const auto& itemData : itemsData.asArray())
	{
		_ASSERT(itemData.isObject());
		if (!itemData.isObject())
			continue;

		for (const auto& [key, value] : itemData.asObject())
		{
			if (key == IMAGE || key == DESCRIPTION)
			{
				//nothing yet
			}
			else if (key == VALUE && value.isString())
			{
				category.editElements().push_back(std::make_shared<BudgetElement>(value.asString(), BudgetElement::ElemendType::Item));
			}
			else
			{
				_ASSERT(false); //unhandled
			}
		}
	}
}

bool DataManager::saveData(const std::filesystem::path& path)
{
	auto listData = Filomena::getSafeListData();
	mjs::JsonObject root;

	root.pushValue(NAME.data(), "2026");

	mjs::JsonArray sections = buildSections(*listData);
	if (!sections.getValues().empty())
		root.moveArray(SECTIONS.data(), sections.move());

	if (auto sectionIndex_opt = listData->getActiveSectionIndex())
	{
		root.pushValue(SECTION_INDEX.data(), static_cast<int64_t>(sectionIndex_opt.value()));
		if (auto categoryIndex_opt = listData->getActiveCategoryIndex())
			root.pushValue(CATEGORY_INDEX.data(), static_cast<int64_t>(categoryIndex_opt.value()));
	}

	std::string content;
	try
	{
		content = root.serialize();
	}
	catch (const std::exception&)
	{
		_ASSERT(false); //out of memory -> keep the old file
		return false;
	}

	//never replace a good file with one that can't be loaded back (e.g. invalid JSON from MicroJson)
	if (!mjs::JsonParser::parse(content))
	{
		_ASSERT(false);
		return false;
	}

	return writeFileAtomically(path, content);
}

mjs::JsonArray DataManager::buildSections(const ListData& listData)
{
	mjs::JsonArray jsonSections;
	for (const auto& section : listData.getElements())
	{
		_ASSERT(section);
		if (!section)
			continue;

		mjs::JsonObject jsonSection;
		jsonSection.pushValue(NAME.data(), section->getName());

		mjs::JsonArray jsonCategories;
		for (const auto& category : section->getElements())
		{
			_ASSERT(category);
			if (!category)
				continue;
			jsonCategories.moveValue(buildCategory(*category).move());
		}

		if (!jsonCategories.getValues().empty())
			jsonSection.moveArray(CATEGORIES.data(), jsonCategories.move());

		jsonSections.moveValue(jsonSection.move());
	}
	return jsonSections;
}

mjs::JsonObject DataManager::buildCategory(const BudgetElement& category)
{
	mjs::JsonObject jsonCategory;
	jsonCategory.pushValue(NAME.data(), category.getName());
	jsonCategory.pushValue(IMAGE.data(), "not_yet");
	jsonCategory.pushValue(DESCRIPTION.data(), "not_yet");

	mjs::JsonArray jsonItems;
	for (const auto& item : category.getElements())
	{
		_ASSERT(item);
		if (!item)
			continue;

		mjs::JsonObject jsonItem;
		jsonItem.pushValue(VALUE.data(), item->getName());
		jsonItem.pushValue(IMAGE.data(), "not_yet");
		jsonItem.pushValue(DESCRIPTION.data(), "not_yet");
		jsonItems.moveValue(jsonItem.move());
	}

	if (!jsonItems.getValues().empty())
		jsonCategory.moveArray(ITEMS.data(), jsonItems.move());

	return jsonCategory;
}

bool DataManager::writeFileAtomically(const std::filesystem::path& path, std::string_view content)
{
	std::error_code errorCode;
	std::filesystem::create_directories(path.parent_path(), errorCode);
	_ASSERT(!errorCode);
	if (errorCode)
		return false;

	//temp file in the same folder -> rename below is a single replace on the same volume
	std::filesystem::path tempPath = path;
	tempPath += UNFINISHED_SAVE_EXTENSION;
	{
		std::ofstream file(tempPath, std::ios::binary | std::ios::trunc);
		file.write(content.data(), static_cast<std::streamsize>(content.size()));
		file.close();
		if (file.fail())
		{
			_ASSERT(false); //disk full, no access...
			std::filesystem::remove(tempPath, errorCode);
			return false;
		}
	}

	std::filesystem::rename(tempPath, path, errorCode);
	_ASSERT(!errorCode);
	if (errorCode)
	{
		std::filesystem::remove(tempPath, errorCode);
		return false;
	}
	return true;
}
