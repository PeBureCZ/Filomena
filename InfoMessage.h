#pragma once

#include <string>
#include <vector>

#include "MgeMessageWindow.h"

namespace filomena
{
	/**characters of one message label that surely fit MgeMessageWindow: the engine sizes the window only by its buttons (min 460 px)
	and never measures the labels, so a longer label is drawn over the window edge*/
	constexpr size_t MESSAGE_LINE_MAX_LENGTH = 42;
	/**more lines are cut (the last one ends with "…")*/
	constexpr size_t MESSAGE_MAX_LINES = 6;

	/**splits the text into lines of at most maxLength characters at spaces (a longer word is split), no empty lines*/
	[[nodiscard]] std::vector<std::wstring> wrapMessageText(const std::wstring& text, size_t maxLength = MESSAGE_LINE_MAX_LENGTH);

	/**"Rozumím" message, every paragraph wrapped by wrapMessageText() (at most MESSAGE_MAX_LINES labels)*/
	[[nodiscard]] mge::MessageWindow createInfoMessage(const std::wstring& header, const std::vector<std::wstring>& paragraphs);
}
