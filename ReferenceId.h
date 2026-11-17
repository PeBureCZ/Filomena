#pragma once

#include <string>
#include <string_view>

//unique id of a list / section / category / item: what an item stores as its reference
namespace filomena
{
	constexpr size_t REFERENCE_ID_LENGTH = 6;

	/**a-z, A-Z, 0-9*/
	[[nodiscard]] bool isReferenceIdChar(wchar_t character) noexcept;
	/**exactly REFERENCE_ID_LENGTH characters accepted by isReferenceIdChar()*/
	[[nodiscard]] bool isValidReferenceId(std::string_view id) noexcept;
	/**random valid id; uniqueness in the list is up to the caller (ListData::ensureUniqueIds())*/
	[[nodiscard]] std::string generateReferenceId();

	//app clipboard of a reference id ("Kopírovat" / "Vložit" in ReferenceWindow), kept while the app runs; not the Windows clipboard
	void copyReferenceId(const std::string& id);
	/**empty == nothing copied yet*/
	[[nodiscard]] const std::string& getCopiedReferenceId() noexcept;
}
