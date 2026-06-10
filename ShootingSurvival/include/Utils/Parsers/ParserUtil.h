#pragma once
namespace ParserUtil
{
	struct KeyValueView
	{
		std::string_view key{};
		std::string_view val{};
		bool valid{};
	};

	struct IndexValueView
	{
		size_t idx{};
		std::string_view val{};
		bool valid{};
	};

	struct WideKeyValueView
	{
		std::wstring_view key{};
		std::wstring_view val{};
		bool valid{};
	};

	struct WideIndexValueView
	{
		size_t idx{};
		std::wstring_view val{};
		bool valid{};
	};

	namespace Line
	{

		std::string_view Trim(std::string_view str);

		std::wstring_view Trim(std::wstring_view str);

		std::string_view TrimComment(std::string_view str);

		std::wstring_view TrimComment(std::wstring_view str);

		std::string_view CleanLine(std::string_view str);

		std::wstring_view CleanLine(std::wstring_view str);

		// Requires : Clean Line
		KeyValueView SplitKeyValue(std::string_view str);

		// Requires : Clean Line
		WideKeyValueView SplitKeyValue(std::wstring_view str);

		// Requires : Clean Line
		IndexValueView SplitIndexValue(std::string_view str);
		// Requires : Clean Line
		WideIndexValueView SplitIndexValue(std::wstring_view str);
	}

	namespace Convert
	{
		std::wstring Utf8ToWide(std::string_view str);

		std::string ByteToString(Bytes&& bytes);
	}

	namespace Value
	{
		template<typename T, size_t Size>
		std::optional<std::array<T, Size>> ParseTuple(std::string_view str)
		{
			static_assert(Size > 0);
			std::array<T, Size> ret{};
			std::istringstream iss{ std::string{str} };
			char lParen{};
			char rParen{};
			if (!(iss >> lParen) || lParen != '(')
				return std::nullopt;
			for (size_t i = 0; i < Size; ++i)
			{
				if (!(iss >> ret[i]))
				{
					return std::nullopt;
				}

				if (i + 1 < Size)
				{
					char comma{};
					if (!(iss >> comma) || comma != ',')
						return std::nullopt;
				}
			}
			if (!(iss >> rParen) || rParen != ')')
				return std::nullopt;

			// return error if there are more values than expected.
			iss >> std::ws;
			if (!iss.eof())
			{
				return std::nullopt;
			}
			return ret;
		}

		template<typename T, size_t Size>
		std::optional<std::array<T, Size>> ParseTuple(std::wstring_view str)
		{
			static_assert(Size > 0);
			std::array<T, Size> ret{};
			std::wistringstream iss{ std::wstring{str} };
			wchar_t lParen{};
			wchar_t rParen{};
			if (!(iss >> lParen) || lParen != L'(')
				return std::nullopt;
			for (size_t i = 0; i < Size; ++i)
			{
				if (!(iss >> ret[i]))
				{
					return std::nullopt;
				}

				if (i + 1 < Size)
				{
					wchar_t comma{};
					if (!(iss >> comma) || comma != L',')
						return std::nullopt;
				}
			}
			if (!(iss >> rParen) || rParen != L')')
				return std::nullopt;

			iss >> std::ws;
			if (!iss.eof())
			{
				return std::nullopt;
			}
			return ret;
		}

		template <typename T>
		std::optional<T> Parse(std::string_view str)
		{
			T ret{};
			std::istringstream iss{ std::string{str} };
			if (!(iss >> ret))
				return std::nullopt;

			iss >> std::ws;
			if (!iss.eof())
				return std::nullopt;

			return ret;
		}

		template <typename T>
		std::optional<T> Parse(std::wstring_view str)
		{
			T ret{};
			std::wistringstream iss{ std::wstring{str} };
			if (!(iss >> ret))
				return std::nullopt;

			iss >> std::ws;
			if (!iss.eof())
				return std::nullopt;

			return ret;
		}

		std::array<uint8, 4> ParseColor4I(const std::array<uint32, 4>& parsedColor);
	}

	namespace Hierarchy
	{
		std::optional<std::string_view> StripPrefix(std::string_view str, std::string_view prefix);
	}
}