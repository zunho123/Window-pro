#pragma once
using HashTable = std::unordered_map<std::wstring, std::wstring>;
class Table
{
	HashTable _parsedTable;
public:
	Table() = default;
	Table(HashTable table);
	~Table() = default;

	void Reset(const HashTable& table);
	void Reset(HashTable&& table);
	const HashTable& Export() const;

	void SetKeyVal(std::wstring_view key, std::wstring_view val);
	std::optional<std::wstring> Find(const std::wstring& key) const;

	template <typename T>
	std::optional<T> Convert(const std::wstring& key) const
	{
		auto value = Find(key);
		if (!value.has_value()) return std::nullopt;

		return ConvertVal<T>(*value);
	}

private:
	template <typename T>
	static std::optional<T> ConvertVal(const std::wstring& val)
	{
		std::wistringstream iss{ val };
		T result{};
		iss >> result;

		if (iss.fail())
			return std::nullopt;

		return result;
	}
};