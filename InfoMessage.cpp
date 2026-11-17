#include "InfoMessage.h"

#include <algorithm>

namespace
{
	const std::wstring ELLIPSIS = L"…";

	MgeMessageButton createOkButton()
	{
		return MgeMessageButton{ L"Rozumím", nullptr };
	}
}

std::vector<std::wstring> filomena::wrapMessageText(const std::wstring& text, size_t maxLength)
{
	std::vector<std::wstring> lines;
	if (maxLength == 0)
		return lines;

	std::wstring line;
	size_t position = 0;
	while (position < text.size())
	{
		if (text[position] == L' ')
		{
			++position;
			continue;
		}

		size_t wordEnd = text.find(L' ', position);
		if (wordEnd == std::wstring::npos)
			wordEnd = text.size();
		std::wstring word = text.substr(position, wordEnd - position);
		position = wordEnd;

		while (!word.empty())
		{
			const size_t needed = line.empty() ? word.size() : line.size() + 1 + word.size();
			if (needed <= maxLength)
			{
				if (!line.empty())
					line += L' ';
				line += word;
				word.clear();
			}
			else if (!line.empty())
			{
				lines.push_back(std::move(line));
				line.clear();
			}
			else //a word longer than a line
			{
				lines.push_back(word.substr(0, maxLength));
				word.erase(0, maxLength);
			}
		}
	}
	if (!line.empty())
		lines.push_back(std::move(line));
	return lines;
}

mge::MessageWindow filomena::createInfoMessage(const std::wstring& header, const std::vector<std::wstring>& paragraphs)
{
	std::vector<std::wstring> lines;
	for (const auto& paragraph : paragraphs)
	{
		auto paragraphLines = wrapMessageText(paragraph);
		lines.insert(lines.end(), paragraphLines.begin(), paragraphLines.end());
	}

	if (lines.size() > MESSAGE_MAX_LINES)
	{
		_ASSERT(false); //shorten the message
		lines.resize(MESSAGE_MAX_LINES);
		auto& lastLine = lines.back();
		if (lastLine.size() >= MESSAGE_LINE_MAX_LENGTH)
			lastLine.resize(MESSAGE_LINE_MAX_LENGTH - 1);
		lastLine += ELLIPSIS;
	}

	static_assert(MESSAGE_MAX_LINES == 6); //the switch below
	auto label = [&lines](size_t index) { return MgeMessageLabel{ lines[index] }; };
	_ASSERT(lines.size() <= 6);
	switch (lines.size())
	{
	case 0:
		return mge::createMessageWindow(header, createOkButton());
	case 1:
		return mge::createMessageWindow(header, label(0), createOkButton());
	case 2:
		return mge::createMessageWindow(header, label(0), label(1), createOkButton());
	case 3:
		return mge::createMessageWindow(header, label(0), label(1), label(2), createOkButton());
	case 4:
		return mge::createMessageWindow(header, label(0), label(1), label(2), label(3), createOkButton());
	case 5:
		return mge::createMessageWindow(header, label(0), label(1), label(2), label(3), label(4), createOkButton());
	default:
		return mge::createMessageWindow(header, label(0), label(1), label(2), label(3), label(4), label(5), createOkButton());
	}
}
