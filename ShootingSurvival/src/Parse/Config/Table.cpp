#include "pch.h"
#include "Parse/Config/Table.h"

Table::Table(HashTable table)
	:
	_parsedTable{ std::move(table) }
{
}

void Table::Reset(const HashTable& table)
{
	if (_parsedTable == table)
		return;
	_parsedTable = table;
}

void Table::Reset(HashTable&& table)
{
	if (_parsedTable == table)
		return;
	_parsedTable = std::move(table);
}

const HashTable& Table::Export() const
{
	return _parsedTable;
}

void Table::SetKeyVal(std::wstring_view key, std::wstring_view val)
{
	std::wstring keyBuffer{ key };
	std::wstring valBuffer{ val };
	_parsedTable.try_emplace(keyBuffer, valBuffer);
}

std::optional<std::wstring> Table::Find(const std::wstring& key) const
{
	auto val = _parsedTable.find(key);
	if (val == _parsedTable.end())
		return std::nullopt;
	return val->second;
}