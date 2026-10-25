#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

#ifdef MICROJSON_EXPORTS
#define MJS_API __declspec(dllexport)
#else
#define MJS_API __declspec(dllimport)
#endif

namespace mjs
{
	MJS_API std::string getVersion();

	enum class JsonType : int
	{
		Undefined = -1, //error type only, not a valid JSON type
		Null,
		Boolean,
		Number_double,
		Number_int,
		String,
		Array,
		Object
	};

	class JsonValue;
	class JsonArray;

	using mJsonObject = std::unordered_map<std::string, JsonValue>;
	using mJsonArray = std::vector<JsonValue>;

	using mJsonValue = std::variant
		<
			std::nullptr_t,
			bool,
			int64_t,
			double,
			std::string,
			mJsonArray,
			mJsonObject
		>;

	class JsonValue
	{
	public:
		JsonValue() = default;
		JsonValue(const JsonValue& other) = default;
		JsonValue(JsonValue&& other) = default;

		MJS_API explicit JsonValue(bool b);
		MJS_API explicit JsonValue(int i);
		MJS_API explicit JsonValue(int64_t i);
		MJS_API explicit JsonValue(double d);
		MJS_API explicit JsonValue(const char* s);
		MJS_API explicit JsonValue(std::string s);

		MJS_API JsonValue(const mJsonArray& arr);
		MJS_API JsonValue(const mJsonObject& obj);
		MJS_API JsonValue(mJsonObject&& obj);
		MJS_API JsonValue(const mJsonValue& newValue);

		JsonValue& operator=(const JsonValue& other) = default;
		JsonValue& operator=(JsonValue&& other) = default;

		bool operator==(const JsonValue& other) const
		{
			return type == other.type && value == other.value;
		}

		[[nodiscard]] bool isNull() const { return type == JsonType::Null; }
		[[nodiscard]] bool isBoolean() const { return type == JsonType::Boolean; }
		[[nodiscard]] bool isNumber() const { return type == JsonType::Number_double || type == JsonType::Number_int; }
		[[nodiscard]] bool isInt() const { return type == JsonType::Number_int; }
		[[nodiscard]] bool isDouble() const { return type == JsonType::Number_double; }
		[[nodiscard]] bool isString() const { return type == JsonType::String; }
		[[nodiscard]] bool isObject() const { return type == JsonType::Object; }
		[[nodiscard]] bool isArray() const { return type == JsonType::Array; }

		[[nodiscard]] JsonType getType() const { return type; }

		MJS_API [[nodiscard]] bool asBoolean() const;
		MJS_API [[nodiscard]] int64_t asInt() const;
		MJS_API [[nodiscard]] double asDouble() const;
		MJS_API [[nodiscard]] const mJsonObject& asObject() const;
		MJS_API [[nodiscard]] const mJsonArray& asArray() const;
		MJS_API [[nodiscard]] const std::string& asString() const;
		MJS_API [[nodiscard]] std::string copyString() const;

		MJS_API void setValue(int64_t newValue);
		MJS_API void setValue(double newValue);
		MJS_API void setValue(const std::string& newValue);
		MJS_API void setValue(const char* newValue);
		MJS_API void setValue(bool newValue);
		MJS_API void setValue(std::nullptr_t nullValue);

		[[nodiscard]] std::string serialize() const;

	private:
		mJsonValue value;
		JsonType type = JsonType::Null;
	};

	class JsonObject
	{
	public:
		JsonObject() = default;

		const mJsonObject& getObject() const { return m_object; };

		MJS_API void pushValue(std::string key, const JsonValue& value);
		MJS_API void pushValue(std::string key, bool value);
		MJS_API void pushValue(std::string key, int value);
		MJS_API void pushValue(std::string key, int64_t value);
		MJS_API void pushValue(std::string key, double value);
		MJS_API void pushValue(std::string key, const char* value);
		MJS_API void pushValue(std::string key, std::string value);
		MJS_API void moveValue(std::string key, JsonValue&& value);

		MJS_API void pushArray(std::string key, const mJsonArray& arr);
		MJS_API void moveArray(std::string key, mJsonArray&& arr);

		MJS_API void pushObject(std::string key, const mJsonObject& obj);
		MJS_API void moveObject(std::string key, mJsonObject&& obj);

		MJS_API [[nodiscard]] std::string serialize(const bool makeLinesBetweenObjects = false) const;

		MJS_API mJsonObject move();

	private:
		mJsonObject m_object;
	};

	class JsonArray
	{
	public:
		JsonArray() = default;
		const mJsonArray& getValues() const { return m_values; };

		MJS_API void pushValue(JsonValue value);
		MJS_API void moveValue(JsonValue&& value);

		MJS_API void pushValue(bool value);
		MJS_API void pushValue(int value);
		MJS_API void pushValue(int64_t value);
		MJS_API void pushValue(double value);
		MJS_API void pushValue(const char* value);
		MJS_API void pushValue(const std::string& value);

		MJS_API void pushValues(const std::vector<mJsonValue>& vectorValues);

		MJS_API void pushVectorAsArray(const std::vector<mJsonValue>& vectorValues);

		MJS_API mJsonArray move();

	private:
		std::vector<JsonValue> m_values;
	};

	using mJsonBaseItem = std::variant<JsonValue, JsonArray, JsonObject>;
	using mJsonItem = std::pair<std::string, mJsonBaseItem>; //key-value pair

	class BaseJsonItem
	{
	public:
		BaseJsonItem() = default;
		BaseJsonItem(std::string key, mJsonBaseItem value) : item(std::move(key), std::move(value)) {}
		MJS_API void setKey(std::string newKey) { item.first = std::move(newKey); }
		MJS_API const std::string& getKey() const { return item.first; };
		MJS_API [[nodiscard]] bool hasKey() const { return !item.first.empty(); };

		MJS_API const mJsonBaseItem& getValue() const { return item.second; }

	private:
		mJsonItem item;
	};

	class MJS_API JsonSerializer
	{
	public:
		static [[nodiscard]] bool serialize(const std::string& directoryPath, const std::string& fileName, const JsonObject& root, const bool makeLinesBetweenObjects = false) noexcept;
	};

	class MJS_API JsonParser
	{
	public:
		explicit JsonParser() = default;
		static [[nodiscard]] std::optional<JsonObject> parse(std::string_view text) noexcept;
		static [[nodiscard]] std::optional<JsonObject> parse(const std::wstring& filePath) noexcept;

	private:

		//return next char without consuming it, return '\0' if end of text
		static char peek(std::string_view text, size_t& charPos);

		//consume and return next char, return '\0' if end of text
		static char get(std::string_view text, size_t& charPos);

		//if next char matches c, consume it and return true, otherwise return false without consuming
		static bool match(std::string_view text, char c, size_t& charPos);

		//shift to next non-whitespace character
		static void skipWhitespace(std::string_view text, size_t& charPos);

		static [[nodiscard]] bool parseObject(std::string_view text, JsonObject& obj, size_t& charPos);
		static [[nodiscard]] bool parseValue(std::string_view text, JsonValue& value, size_t& charPos);
		static [[nodiscard]] bool parseArray(std::string_view text, JsonValue& value, size_t& charPos);
		static [[nodiscard]] bool parseString(std::string_view text, std::string& out, size_t& charPos);
		static [[nodiscard]] bool parseBool(std::string_view text, JsonValue& value, size_t& charPos);
		static [[nodiscard]] bool parseNull(std::string_view text, JsonValue& value, size_t& charPos);
		static [[nodiscard]] bool parseNumber(std::string_view text, JsonValue& value, size_t& charPos);
	};
}
