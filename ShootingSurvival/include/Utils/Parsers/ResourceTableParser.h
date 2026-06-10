#pragma once
#include "Parser.h"
#include "Parse/Data/ResourceTable.h"
template<>
class Parser<ParseType::ResourceTable>
{
	enum class ParserMode
	{
		None,
		Bitmaps,
		Animations,
		Sounds,
		Fonts
	};
	struct ParseState
	{
		ParserMode mode{ ParserMode::None };
	};
public:
	static ResourceTable Parse(Bytes&& bytes)
	{
		ResourceTable table{};
		ParseState state{};

		std::string parsedText = ParserUtil::Convert::ByteToString(std::move(bytes));

		size_t lineIdx{ 0 };
		size_t textSize{ parsedText.size() };
		while (lineIdx < textSize)
		{
			size_t newLineIdx = parsedText.find('\n', lineIdx);
			std::string_view line;

			if (newLineIdx == std::string::npos)
			{
				line = std::string_view{ parsedText }.substr(lineIdx);
				lineIdx = textSize;
			}
			else
			{
				line = std::string_view{ parsedText }.substr(lineIdx, newLineIdx - lineIdx);
				lineIdx = newLineIdx + 1;
			}

			line = ParserUtil::Line::CleanLine(line);
			if (line.empty())
				continue;

			ParseLine(line, table, state);
		}
		return table;
	}

private:
	static void ParseLine(
		std::string_view line,
		ResourceTable& table,
		ParseState& state
	)
	{
		if (ParseSection(line, state))
			return;

		auto keyValView = ParserUtil::Line::SplitKeyValue(line);
		if (!keyValView.valid)
			return;

		std::wstring keyStr{ ParserUtil::Convert::Utf8ToWide(keyValView.key) };
		std::wstring valStr{ ParserUtil::Convert::Utf8ToWide(keyValView.val) };

		if (state.mode == ParserMode::Bitmaps)
		{
			const auto [key, inserted] = table._bitmaps.try_emplace(keyStr, valStr);
			if (!inserted)
			{
				// Duplicated Resource
				// Error!
				return;
			}
		}
		else if (state.mode == ParserMode::Sounds)
		{
			const auto [key, inserted] = table._sounds.try_emplace(keyStr, valStr);
			if (!inserted)
			{
				// Duplicated Resource
				// Error!
				return;
			}
		}
		else if (state.mode == ParserMode::Animations)
		{
			const auto [key, inserted] = table._animations.try_emplace(keyStr, valStr);
			if (!inserted)
			{
				// Duplicated Resource
				// Error!
				return;
			}
		}
		else if (state.mode == ParserMode::Fonts)
		{
			const auto [key, inserted] = table._fonts.try_emplace(keyStr, valStr);
			if (!inserted)
			{
				// Duplicated Resource
				// Error!
				return;
			}
		}

	}

	static bool ParseSection(
		std::string_view line,
		ParseState& state
	)
	{
		if (line == "[[Bitmaps]]")
		{
			state.mode = ParserMode::Bitmaps;
			return true;
		}
		else if (line == "[[Animations]]")
		{
			state.mode = ParserMode::Animations;
			return true;
		}
		else if (line == "[[Sounds]]")
		{
			state.mode = ParserMode::Sounds;
			return true;
		}
		else if (line == "[[Fonts]]")
		{
			state.mode = ParserMode::Fonts;
			return true;
		}
		return false;
	}
};

using ResourceTableParser = Parser<ParseType::ResourceTable>;