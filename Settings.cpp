#include "Settings.h"

#include <string_view>
#include <optional>
#include <algorithm>

#include "microJson.h"
#include "DataManager.h"
#include "Definitions.h"
#include "ListName.h"

//keys and values are the config file format: never rename them
constexpr std::string_view ITEM_VALUE_SEPARATOR = "itemValueSeparator";
constexpr std::string_view VALUE_MAX_INTEGER_DIGITS = "valueMaxIntegerDigits";
constexpr std::string_view VALUE_MAX_DECIMALS = "valueMaxDecimals";
constexpr std::string_view DEFAULT_UNITS = "defaultUnits"; //available units (the list)
constexpr std::string_view DEFAULT_UNIT = "defaultUnit"; //preselected unit, NO_UNIT_TEXT ("-") == no unit
constexpr std::string_view LAST_LIST = "lastList"; //list name (file name without ".json"), omitted when empty

constexpr std::string_view SEPARATOR_DOT = "dot";
constexpr std::string_view SEPARATOR_COMMA = "comma";
constexpr std::string_view SEPARATOR_DOT_AND_COMMA = "dotAndComma";

constexpr std::wstring_view CONFIG_FILE_NAME = L"config.json";

//a double keeps 15 significant digits -> integer digits + decimals must fit into them
constexpr size_t MAX_VALUE_DIGITS = 15;

namespace
{
	[[nodiscard]] std::optional<mgeCore::DecimalSeparator> toSeparator(std::string_view text) noexcept
	{
		if (text == SEPARATOR_DOT)
			return mgeCore::DecimalSeparator::Dot;
		if (text == SEPARATOR_COMMA)
			return mgeCore::DecimalSeparator::Comma;
		if (text == SEPARATOR_DOT_AND_COMMA)
			return mgeCore::DecimalSeparator::DotAndComma;
		return std::nullopt;
	}

	[[nodiscard]] std::string_view fromSeparator(mgeCore::DecimalSeparator separator) noexcept
	{
		switch (separator)
		{
		case mgeCore::DecimalSeparator::Dot:
			return SEPARATOR_DOT;
		case mgeCore::DecimalSeparator::Comma:
			return SEPARATOR_COMMA;
		case mgeCore::DecimalSeparator::DotAndComma:
			return SEPARATOR_DOT_AND_COMMA;
		}
		_ASSERT(false); //unhandled
		return SEPARATOR_DOT_AND_COMMA;
	}

	/**non-negative integer within <minValue, maxValue>, otherwise nullopt*/
	[[nodiscard]] std::optional<size_t> readCount(const mjs::JsonValue& value, size_t minValue, size_t maxValue)
	{
		if (!value.isInt())
			return std::nullopt;
		int64_t number = value.asInt();
		if (number < static_cast<int64_t>(minValue) || number > static_cast<int64_t>(maxValue))
			return std::nullopt;
		return static_cast<size_t>(number);
	}
}

namespace Filomena
{
	std::unique_ptr<Settings>& Settings::getInstanceHolder() noexcept
	{
		static std::unique_ptr<Settings> settings = std::make_unique<Settings>(ConstructorKey{});
		return settings;
	}

	Settings& Settings::getInstance() noexcept
	{
		auto& settings = getInstanceHolder();
		_ASSERT(settings); //resetToDefaults() always creates a new one
		return *settings;
	}

	mgeCore::DecimalSeparator Settings::getItemValueSeparator() noexcept
	{
		return getInstance().m_itemValueSeparator;
	}

	size_t Settings::getValueMaxIntegerDigits() noexcept
	{
		return getInstance().m_valueMaxIntegerDigits;
	}

	size_t Settings::getValueMaxDecimals() noexcept
	{
		return getInstance().m_valueMaxDecimals;
	}

	const std::vector<std::string>& Settings::getAvailableUnits() noexcept
	{
		return getInstance().m_availableUnits;
	}

	const std::string& Settings::getDefaultUnit() noexcept
	{
		return getInstance().m_defaultUnit;
	}

	const std::string& Settings::getLastListName() noexcept
	{
		return getInstance().m_lastListName;
	}

	void Settings::setLastListName(const std::string& newName_utf8)
	{
		_ASSERT(newName_utf8.empty() || filomena::isValidListName(newName_utf8));
		if (newName_utf8.empty() || filomena::isValidListName(newName_utf8))
			getInstance().m_lastListName = newName_utf8;
	}

	std::filesystem::path Settings::getConfigFilePath()
	{
		return mgeCore::getExecutableLocation() / CONFIG_FILE_NAME;
	}

	void Settings::resetToDefaults()
	{
		getInstanceHolder() = std::make_unique<Settings>(ConstructorKey{}); //defaults = member initializers
	}

	void Settings::loadOrRepair(const std::filesystem::path& path)
	{
		if (load(path))
			return;

		//missing / damaged file -> write the values in use (loaded + defaults) back
		bool isSaved = save(path);
		_ASSERT(isSaved); //the app still runs with the values in memory
	}

	bool Settings::load(const std::filesystem::path& path)
	{
		resetToDefaults();

		std::error_code errorCode;
		if (!std::filesystem::exists(path, errorCode))
			return false; //first start -> defaults

		auto root_opt = mjs::JsonParser::parse(path.wstring());
		if (!root_opt)
			return false; //unreadable file -> defaults

		auto& settings = getInstance();
		bool isComplete = true;
		bool hasSeparator = false;
		bool hasIntegerDigits = false;
		bool hasDecimals = false;
		bool hasUnits = false;
		std::optional<size_t> maxDecimals_opt;
		std::optional<std::string> defaultUnit_opt; //checked against the units after the loop

		for (const auto& [key, value] : root_opt->getObject())
		{
			if (key == ITEM_VALUE_SEPARATOR)
			{
				auto separator_opt = value.isString() ? toSeparator(value.asString()) : std::nullopt;
				hasSeparator = separator_opt.has_value();
				if (separator_opt)
					settings.m_itemValueSeparator = separator_opt.value();
			}
			else if (key == VALUE_MAX_INTEGER_DIGITS)
			{
				auto digits_opt = readCount(value, 1, MAX_VALUE_DIGITS);
				hasIntegerDigits = digits_opt.has_value();
				if (digits_opt)
					settings.m_valueMaxIntegerDigits = digits_opt.value();
			}
			else if (key == VALUE_MAX_DECIMALS)
			{
				maxDecimals_opt = readCount(value, 0, MAX_VALUE_DIGITS - 1);
				hasDecimals = maxDecimals_opt.has_value();
			}
			else if (key == DEFAULT_UNITS && value.isArray())
			{
				std::vector<std::string> units;
				for (const auto& unit : value.asArray())
				{
					//empty, reserved ("-" = no unit), duplicate or non-string entries are dropped
					if (!unit.isString() || unit.asString().empty() || unit.asString() == NO_UNIT_TEXT
						|| std::ranges::find(units, unit.asString()) != units.end())
					{
						isComplete = false;
						continue;
					}
					units.push_back(unit.asString());
				}
				hasUnits = !units.empty();
				if (hasUnits)
					settings.m_availableUnits = std::move(units);
			}
			else if (key == DEFAULT_UNIT && value.isString())
			{
				defaultUnit_opt = (value.asString() == NO_UNIT_TEXT) ? std::string() : value.asString();
			}
			else if (key == LAST_LIST && value.isString() && filomena::isValidListName(value.asString()))
			{
				settings.m_lastListName = value.asString();
			}
			else
			{
				isComplete = false; //unknown key or wrong type -> dropped on the next save
			}
		}

		//decimals after the integer digits: their limit depends on them
		if (maxDecimals_opt && settings.m_valueMaxIntegerDigits + maxDecimals_opt.value() <= MAX_VALUE_DIGITS)
			settings.m_valueMaxDecimals = maxDecimals_opt.value();
		else
			hasDecimals = false;

		//default unit after the units: it must be one of them (or no unit), otherwise the source default, if that is not one of them either, the first unit
		const auto& units = settings.m_availableUnits;
		auto isUsableUnit = [&units](const std::string& unit) { return unit.empty() || std::ranges::find(units, unit) != units.end(); };
		bool hasDefaultUnit = defaultUnit_opt && isUsableUnit(defaultUnit_opt.value());
		if (hasDefaultUnit)
			settings.m_defaultUnit = defaultUnit_opt.value();
		else if (!isUsableUnit(settings.m_defaultUnit))
			settings.m_defaultUnit = units.front(); //source default is not in the loaded list

		return isComplete && hasSeparator && hasIntegerDigits && hasDecimals && hasUnits && hasDefaultUnit;
	}

	bool Settings::save(const std::filesystem::path& path)
	{
		const auto& settings = getInstance();
		mjs::JsonObject root;
		root.pushValue(ITEM_VALUE_SEPARATOR.data(), std::string(fromSeparator(settings.m_itemValueSeparator)));
		root.pushValue(VALUE_MAX_INTEGER_DIGITS.data(), static_cast<int64_t>(settings.m_valueMaxIntegerDigits));
		root.pushValue(VALUE_MAX_DECIMALS.data(), static_cast<int64_t>(settings.m_valueMaxDecimals));

		mjs::JsonArray units;
		for (const auto& unit : settings.m_availableUnits)
			units.pushValue(unit);
		_ASSERT(!units.getValues().empty()); //MicroJson 0.1.1 writes an empty array as invalid JSON
		if (!units.getValues().empty())
			root.moveArray(DEFAULT_UNITS.data(), units.move());
		root.pushValue(DEFAULT_UNIT.data(), settings.m_defaultUnit.empty() ? std::string(NO_UNIT_TEXT) : settings.m_defaultUnit);
		if (!settings.m_lastListName.empty()) //missing key == no last list
			root.pushValue(LAST_LIST.data(), settings.m_lastListName);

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

		//never replace a good file with one that can't be loaded back
		if (!mjs::JsonParser::parse(content))
		{
			_ASSERT(false);
			return false;
		}

		return DataManager::writeFileAtomically(path, content);
	}
}
