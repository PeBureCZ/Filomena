#include "DataManager.h"

#include <string_view>
#include <fstream>

#include "ListData.h"
#include "microJson.h"
#include "BudgetElement.h"
#include "ListName.h"

//.json tags
constexpr std::string_view SECTIONS = "sections";
constexpr std::string_view CATEGORIES = "categories";
constexpr std::string_view IMAGE = "img";
constexpr std::string_view DESCRIPTION = "dscr";
constexpr std::string_view UNIT = "unit";
constexpr std::string_view ITEMS = "items";
constexpr std::string_view VALUE = "val";
constexpr std::string_view SECTION_INDEX = "secIndx";
constexpr std::string_view CATEGORY_INDEX = "catIndx";
constexpr std::string_view ID = "id";
constexpr std::string_view REFERENCE = "ref";
constexpr std::wstring_view SAVE_FOLDER = L"Saves";
constexpr std::wstring_view UNFINISHED_SAVE_EXTENSION = L".tmp";

std::filesystem::path DataManager::getSaveFolder()
{
	return mgeCore::getExecutableLocation() / SAVE_FOLDER;
}

DataManager::RenameResult DataManager::renameListFile(const std::filesystem::path& folder, const std::string& oldName_utf8,
	const std::string& newName_utf8)
{
	const auto oldPath = filomena::getListFilePath(folder, oldName_utf8);
	const auto newPath = filomena::getListFilePath(folder, newName_utf8);

	std::error_code errorCode;
	if (!std::filesystem::exists(oldPath, errorCode))
		return RenameResult::NoFile;

	//the same file under another letter case ("abc" -> "ABC") is not a clash
	if (std::filesystem::exists(newPath, errorCode) && !std::filesystem::equivalent(oldPath, newPath, errorCode))
		return RenameResult::AlreadyExists;

	std::filesystem::rename(oldPath, newPath, errorCode);
	return (errorCode) ? RenameResult::Failed : RenameResult::Renamed;
}

std::shared_ptr<ListData> DataManager::loadData(const std::filesystem::path& path)
{
	std::error_code errorCode;
	if (!std::filesystem::exists(path, errorCode))
		return nullptr; //nothing saved yet -> caller keeps the empty list

	auto root_opt = mjs::JsonParser::parse(path.wstring());
	if (!root_opt)
		return nullptr;

	auto data = std::make_shared<ListData>();
	data->setName(filomena::getListNameFromPath(path));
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
		else if (key == VALUE && value.isString())
		{
			//list name for the reader of the file; the app takes the name from the file name (a rename without a save leaves it outdated)
		}
		else if (key == ID && value.isString())
		{
			data->setListId(value.asString());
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

	//a missing / invalid / duplicate id gets a new one (written by the next save), then the references are linked by the ids
	data->ensureUniqueIds();
	data->resolveReferences();
	data->recalculateValues(); //totals are not saved; unresolved references are broken here (ListScreen reports them)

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

std::optional<std::string> DataManager::readString(const mjs::JsonValue& elementData, std::string_view key)
{
	const auto& element = elementData.asObject();
	auto value_it = element.find(std::string(key));
	if (value_it == element.end() || !value_it->second.isString())
		return std::nullopt;
	return value_it->second.asString();
}

std::string DataManager::readIconName(const mjs::JsonValue& elementData)
{
	auto iconName_opt = readString(elementData, IMAGE);
	if (!iconName_opt)
		return {}; //default icon
	return iconName_opt.value();
}

void DataManager::loadSection(const mjs::JsonValue& sectionData, ListData& loadedListData)
{
	_ASSERT(sectionData.isObject());
	if (!sectionData.isObject())
		return;

	auto name_opt = readString(sectionData, DESCRIPTION);
	_ASSERT(name_opt);
	if (!name_opt)
		return;

	loadedListData.addSection(name_opt.value(), readIconName(sectionData));
	auto& section = loadedListData.editElements().back();
	section->setId(readString(sectionData, ID).value_or(std::string()));

	for (const auto& [key, value] : sectionData.asObject())
	{
		if (key == CATEGORIES && value.isArray())
		{
			for (const auto& categoryData : value.asArray())
				loadCategory(categoryData, *section);
		}
		else if (key != DESCRIPTION && key != IMAGE && key != ID)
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

	auto name_opt = readString(categoryData, DESCRIPTION);
	_ASSERT(name_opt);
	if (!name_opt)
		return;

	auto category = std::make_shared<BudgetElement>(name_opt.value(), BudgetElement::ElementType::Category, readIconName(categoryData));
	category->setId(readString(categoryData, ID).value_or(std::string()));
	for (const auto& [key, value] : categoryData.asObject())
	{
		if (key == ITEMS)
		{
			loadItems(value, *category);
		}
		else if (key == IMAGE)
		{
			//not supported yet
		}
		else if (key != DESCRIPTION && key != ID) //description (name) and id are read above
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
		loadItem(itemData, category);
}

void DataManager::loadItem(const mjs::JsonValue& itemData, BudgetElement& category)
{
	_ASSERT(itemData.isObject());
	if (!itemData.isObject())
		return;

	auto value_opt = readString(itemData, VALUE);
	_ASSERT(value_opt);
	if (!value_opt)
		return;

	auto item = std::make_shared<BudgetElement>(value_opt.value(), BudgetElement::ElementType::Item, readIconName(itemData));
	auto description_opt = readString(itemData, DESCRIPTION);
	if (description_opt)
		item->setDescription(description_opt.value());
	auto unit_opt = readString(itemData, UNIT);
	if (unit_opt)
		item->setUnit(unit_opt.value());
	item->setId(readString(itemData, ID).value_or(std::string()));
	auto reference_opt = readString(itemData, REFERENCE);
	if (reference_opt && !reference_opt->empty())
		item->setUnresolvedReferenceId(reference_opt.value()); //linked by ListData::resolveReferences()

#ifdef _DEBUG
	for (const auto& [key, value] : itemData.asObject())
		_ASSERT(key == VALUE || key == IMAGE || key == DESCRIPTION || key == UNIT || key == ID || key == REFERENCE); //unhandled
#endif

	category.editElements().push_back(std::move(item));
}

bool DataManager::saveData(const std::filesystem::path& path)
{
	auto listData = Filomena::getSafeListData();
	mjs::JsonObject root;

	root.pushValue(VALUE.data(), listData->getName());
	if (!listData->getListId().empty()) //empty only for a list never recalculated (tests); the load assigns one
		root.pushValue(ID.data(), listData->getListId());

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
		jsonSection.pushValue(DESCRIPTION.data(), section->getDescription()); //name, always present
		if (!section->getId().empty())
			jsonSection.pushValue(ID.data(), section->getId());
		if (!section->getIconName().empty()) //missing key == default icon
			jsonSection.pushValue(IMAGE.data(), section->getIconName());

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
	jsonCategory.pushValue(DESCRIPTION.data(), category.getDescription()); //name, always present
	if (!category.getId().empty())
		jsonCategory.pushValue(ID.data(), category.getId());
	if (!category.getIconName().empty()) //missing key == default icon
		jsonCategory.pushValue(IMAGE.data(), category.getIconName());

	mjs::JsonArray jsonItems;
	for (const auto& item : category.getElements())
	{
		_ASSERT(item);
		if (!item)
			continue;

		mjs::JsonObject jsonItem;
		jsonItem.pushValue(VALUE.data(), item->getValue()); //with a reference: the referenced value (recalculated on load)
		if (!item->getId().empty())
			jsonItem.pushValue(ID.data(), item->getId());
		if (item->hasReference()) //missing key == no reference
			jsonItem.pushValue(REFERENCE.data(), item->getReferenceId());
		if (!item->getIconName().empty()) //missing key == default icon
			jsonItem.pushValue(IMAGE.data(), item->getIconName());
		if (!item->getDescription().empty()) //missing key == empty description
			jsonItem.pushValue(DESCRIPTION.data(), item->getDescription());
		if (!item->getUnit().empty()) //missing key == no unit
			jsonItem.pushValue(UNIT.data(), item->getUnit());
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
