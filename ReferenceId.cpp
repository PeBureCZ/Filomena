#include "ReferenceId.h"

#include <algorithm>
#include <random>

namespace
{
	constexpr std::string_view ID_CHARACTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

	std::string copiedReferenceId; // todo: could be removed with supporting ctrl+c & ctrl+v
}

bool filomena::isReferenceIdChar(wchar_t character) noexcept
{
	return (character >= L'a' && character <= L'z')
		|| (character >= L'A' && character <= L'Z')
		|| (character >= L'0' && character <= L'9');
}

bool filomena::isValidReferenceId(std::string_view id) noexcept
{
	return id.size() == REFERENCE_ID_LENGTH
		&& std::all_of(id.begin(), id.end(), [](char character) { return isReferenceIdChar(static_cast<unsigned char>(character)); });
}

std::string filomena::generateReferenceId()
{
	static std::mt19937 generator{ std::random_device{}() };
	std::uniform_int_distribution<size_t> distribution(0, ID_CHARACTERS.size() - 1);

	std::string id(REFERENCE_ID_LENGTH, ' ');
	for (auto& character : id)
		character = ID_CHARACTERS[distribution(generator)];
	return id;
}

void filomena::copyReferenceId(const std::string& id)
{
	copiedReferenceId = id;
}

const std::string& filomena::getCopiedReferenceId() noexcept
{
	return copiedReferenceId;
}
