#include "pch.h"
#include "Utils/Parsers/ParserUtil.h"
namespace ParserUtil::Line
{
	std::string_view Trim(std::string_view str)
	{
		const auto isSpace = [](char c)
			{
				return c == '\t' || c == ' ';
			};

		while (!str.empty() && isSpace(str.front()))
			str.remove_prefix(1);
		while (!str.empty() && isSpace(str.back()))
			str.remove_suffix(1);

		return str;
	}

	std::wstring_view Trim(std::wstring_view str)
	{
		const auto isSpace = [](wchar_t c)
			{
				return c == L'\t' || c == L' ';
			};

		while (!str.empty() && isSpace(str.front()))
			str.remove_prefix(1);
		while (!str.empty() && isSpace(str.back()))
			str.remove_suffix(1);

		return str;
	}

	std::string_view TrimComment(std::string_view str)
	{
		size_t commentIdx = str.find('#');
		// Trim Comment either
		if (commentIdx != std::string_view::npos)
		{
			str = str.substr(0, commentIdx);
		}

		return str;
	}
	std::wstring_view TrimComment(std::wstring_view str)
	{
		size_t commentIdx = str.find(L'#');
		// Trim Comment either
		if (commentIdx != std::wstring_view::npos)
		{
			str = str.substr(0, commentIdx);
		}

		return str;
	}
	std::string_view CleanLine(std::string_view str)
	{
		str = TrimComment(str);
		str = Trim(str);
		return str;
	}
	std::wstring_view CleanLine(std::wstring_view str)
	{
		str = TrimComment(str);
		str = Trim(str);
		return str;
	}

	// Requires : Clean Line
	KeyValueView SplitKeyValue(std::string_view str)
	{
		KeyValueView view{};

		size_t separatorIdx = str.find('=');
		if (separatorIdx == std::string_view::npos)
		{
			return view;
		}

		auto key = Trim(str.substr(0, separatorIdx));
		if (key.empty())
		{
			return view;
		}
		auto val = Trim(str.substr(separatorIdx + 1));
		view.key = key;
		view.val = val;
		view.valid = true;

		return view;
	}

	// Requires : Clean Line
	WideKeyValueView SplitKeyValue(std::wstring_view str)
	{
		WideKeyValueView view{};

		size_t separatorIdx = str.find(L'=');
		if (separatorIdx == std::wstring_view::npos)
		{
			return view;
		}

		auto key = Trim(str.substr(0, separatorIdx));
		if (key.empty())
		{
			return view;
		}
		auto val = Trim(str.substr(separatorIdx + 1));
		view.key = key;
		view.val = val;
		view.valid = true;

		return view;
	}

	IndexValueView SplitIndexValue(std::string_view str)
	{
		IndexValueView view{};

		size_t separatorIdx = str.find(L':');
		if (separatorIdx == std::string_view::npos)
		{
			return view;
		}

		auto key = Trim(str.substr(0, separatorIdx));
		if (key.empty())
		{
			return view;
		}
		auto parsedIdx = ParserUtil::Value::Parse<size_t>(key);
		if (!parsedIdx)
		{
			return view;
		}
		auto val = Trim(str.substr(separatorIdx + 1));
		view.idx = *parsedIdx;
		view.val = val;
		view.valid = true;

		return view;
	}

	WideIndexValueView SplitIndexValue(std::wstring_view str)
	{
		WideIndexValueView view{};

		size_t separatorIdx = str.find(L':');
		if (separatorIdx == std::wstring_view::npos)
		{
			return view;
		}

		auto key = Trim(str.substr(0, separatorIdx));
		if (key.empty())
		{
			return view;
		}
		auto parsedIdx = ParserUtil::Value::Parse<size_t>(key);
		if (!parsedIdx)
		{
			return view;
		}
		view.idx = *parsedIdx;
		auto val = Trim(str.substr(separatorIdx + 1));
		view.val = val;
		view.valid = true;

		return view;
	}

}

namespace ParserUtil::Convert
{
	std::wstring Utf8ToWide(std::string_view str)
	{
		if (str.empty())
			return std::wstring{};

		int size = MultiByteToWideChar(
			CP_UTF8,
			NULL,
			str.data(),
			static_cast<int>(str.size()),
			nullptr,
			0
		);

		if (size <= 0)
			return std::wstring{};

		std::wstring res(size, L'\0');

		MultiByteToWideChar(
			CP_UTF8,
			0,
			str.data(),
			static_cast<int>(str.size()),
			res.data(),
			size
		);

		return res;
	}

	std::string ByteToString(Bytes&& bytes)
	{
		std::string ret;
		ret.reserve(bytes.size());

		std::ranges::transform(
			bytes,
			std::back_inserter(ret),
			[](std::byte b)
			{
				return static_cast<char>(b);
			}
		);
		std::erase(ret, '\r');

		return ret;
	}
}

std::optional<std::string_view> ParserUtil::Hierarchy::StripPrefix(std::string_view str, std::string_view prefix)
{
	if (!str.starts_with(prefix))
	{
		return std::nullopt;
	}
	return str.substr(prefix.size());
}

std::array<uint8, 4> ParserUtil::Value::ParseColor4I(const std::array<uint32, 4>& parsedColor)
{
	std::array<uint8, 4> ret{};
	for (size_t i = 0; i < 4; ++i)
	{
		if (parsedColor[i] > 255u)
			return ret;
		ret[i] = static_cast<uint8>(parsedColor[i]);
	}
	return ret;
}
