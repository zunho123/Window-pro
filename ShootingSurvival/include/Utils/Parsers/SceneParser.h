#pragma once
#include "Parser.h"
#include "Parse/Data/SceneData.h"
template <>
class Parser<ParseType::Scene>
{
	enum class SceneParserMode
	{
		None,
		Resources,
		Camera,
		Fonts,
		Definitions,
		Scripts
	};
	struct ParseState
	{
		SceneParserMode parserMode{ SceneParserMode::None };
	};
public:
	static SceneData Parse(Bytes&& bytes)
	{
		// Temp
		// Maybe it gonna be changed into binary information later.
		// (If possible)
		ParseState state{};
		SceneData data;
		std::string parsedText{ParserUtil::Convert::ByteToString(std::move(bytes))};

		// Read Line
		size_t lineIdx{ 0 };
		size_t textSize{ parsedText.size() };
		while (lineIdx < textSize)
		{
			size_t newlineIdx = parsedText.find('\n', lineIdx);
			std::string_view line;

			if (newlineIdx == std::string::npos)
			{
				line = std::string_view{ parsedText }.substr(lineIdx);
				lineIdx = textSize;
			}
			else
			{
				line = std::string_view{ parsedText }.substr(lineIdx, newlineIdx - lineIdx);
				lineIdx = newlineIdx + 1;
			}

			line = ParserUtil::Line::CleanLine(line);
			if (line.empty())
				continue;

			ParseLine(line, data, state);
		}
		return data;
	}
private:
	static void ParseLine(
		std::string_view line,
		SceneData& data,
		ParseState& parseState)
	{

		if (ParseSceneSection(line, parseState))
			return;

		ParserUtil::KeyValueView keyVal = ParserUtil::Line::SplitKeyValue(line);
		if (!keyVal.valid)
			return;

		if (parseState.parserMode == SceneParserMode::Resources)
		{
			std::wstring keyStr{ ParserUtil::Convert::Utf8ToWide(keyVal.key) };
			std::wstring valStr{ ParserUtil::Convert::Utf8ToWide(keyVal.val) };
			data._resourceTables.try_emplace(valStr, keyStr);
		}
		else if (parseState.parserMode == SceneParserMode::Camera)
		{
			// Create Camera Object Data
			ParseCameraData(keyVal, data);
		}
		else if (parseState.parserMode == SceneParserMode::Fonts)
		{
			std::wstring keyStr{ ParserUtil::Convert::Utf8ToWide(keyVal.key) };
			std::wstring valStr{ ParserUtil::Convert::Utf8ToWide(keyVal.val) };
			data._fontTable.try_emplace(keyStr, valStr);
		}
		else if (parseState.parserMode == SceneParserMode::Definitions)
		{
			std::wstring keyStr{ ParserUtil::Convert::Utf8ToWide(keyVal.key) };
			std::wstring valStr{ ParserUtil::Convert::Utf8ToWide(keyVal.val) };
			data._definitions.try_emplace(valStr, keyStr);
		}
		else if (parseState.parserMode == SceneParserMode::Scripts)
		{
			// Maybe Implemented in near future
		}
	}
	static bool ParseSceneSection(
		std::string_view line,
		ParseState& parseState
	)
	{
		if (line == "[[Scene.Resources]]")
		{
			parseState.parserMode = SceneParserMode::Resources;
			return true;
		}
		else if (line == "[[Scene.Fonts]]")
		{
			parseState.parserMode = SceneParserMode::Fonts;
			return true;
		}
		else if (line == "[[Scene.Camera]]")
		{
			parseState.parserMode = SceneParserMode::Camera;
			return true;
		}
		else if (line == "[[Scene.Definitions]]")
		{
			parseState.parserMode = SceneParserMode::Definitions;
			return true;
		}
		else if (line == "[[Scene.Scripts]]")
		{
			parseState.parserMode = SceneParserMode::Scripts;
			return true;
		}
		return false;
	}

	static void ParseCameraData(const ParserUtil::KeyValueView& keyValView,
		SceneData& data)
	{

		const auto key = keyValView.key;
		const auto val = keyValView.val;

		if (key == "pos")
		{
			auto parsedPos = ParserUtil::Value::ParseTuple<float, 2>(val);
			if (!parsedPos)
			{
				// Parse Vector2 Error
				return;
			}
			data._mainCamera._isMain = true;
			data._mainCamera._pos = *parsedPos;
		}
		else if (key == "zoom")
		{
			auto parsedZoom = ParserUtil::Value::Parse<float>(val);
			if (!parsedZoom)
			{
				// Parse float Error
				return;
			}
			data._mainCamera._zoom = *parsedZoom;
		}
		else if (key == "rotation")
		{
			auto parsedRotation = ParserUtil::Value::Parse<float>(val);
			if (!parsedRotation)
			{
				return;
			}
			data._mainCamera._rotation = *parsedRotation;
		}
	}
	
};

using SceneParser = Parser<ParseType::Scene>;