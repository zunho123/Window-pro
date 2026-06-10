#pragma once
#include "Parser.h"
#include "Parse/Config/Table.h"
#include "Parse/Config/EngineConfig.h"
template <>
class Parser<ParseType::Config>
{
public:
	static Table Parse(std::wstring_view configView)
	{
		Table table{};
		size_t lineIdx{ 0 };
		size_t textSize{ configView.size() };
		while (lineIdx < textSize)
		{
			size_t newlineIdx = configView.find(L'\n', lineIdx);
			std::wstring_view line;

			if (newlineIdx == std::wstring_view::npos)
			{
				line = configView.substr(lineIdx);
				lineIdx = textSize;
			}
			else
			{
				line = configView.substr(lineIdx, newlineIdx - lineIdx);
				lineIdx = newlineIdx + 1;
			}

			line = ParserUtil::Line::CleanLine(line);

			if (line.empty())
				continue;

			ParserUtil::WideKeyValueView keyValView = ParserUtil::Line::SplitKeyValue(line);
			if (!keyValView.valid)
				continue;

			table.SetKeyVal(keyValView.key, keyValView.val);
		}
		return table;
	}

	static Bytes Serialize(const EngineConfig& config)
	{
		Bytes bytes;
		std::ostringstream oss;
		oss << "Time.maxFPS=" << config.maxFps << '\n';
		oss << "Window.width=" << config.resolution.x << '\n';
		oss << "Window.height=" << config.resolution.y << '\n';

		std::string str{ oss.str() };
		bytes.resize(str.size());
		::memcpy_s(bytes.data(), bytes.size(), str.data(), str.size());

		return bytes;
	}
private:

};

using ConfigParser = Parser<ParseType::Config>;