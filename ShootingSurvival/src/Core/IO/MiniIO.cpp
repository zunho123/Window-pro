#include "pch.h"
#include "Core/IO/MiniIO.h"

Bytes MiniIO::ReadAllBytes(std::wstring_view fileName)
{
	Bytes ret{};
	// open file as binary & starts from the EOF
	std::ifstream file{
		std::filesystem::path{ std::filesystem::current_path() / fileName},
		std::ios::binary |
		std::ios::in |
		std::ios::ate
	};
	if (!file)
	{
		return ret;
	}
	const auto endPos = file.tellg();
	ret.resize(endPos);
	file.seekg(0, std::ios_base::beg);

	file.read(
		reinterpret_cast<char*>(ret.data()),
		static_cast<std::streamsize>(endPos)
	);

	if (file.bad())
	{
		ret.clear();
		return ret;
	}
	return ret;
}

std::wstring MiniIO::ReadAllString(std::wstring_view fileName)
{
	std::wstring ret{};

	std::wifstream file{
		std::filesystem::path{ std::filesystem::current_path() / fileName},
		std::ios::in |
		std::ios::ate
	};

	if (!file)
	{
		return ret;
	}

	ret.reserve(file.tellg());
	file.seekg(0, std::ios_base::beg);
	std::wstring buf;
	while (std::getline(file, buf))
	{
		if (buf.empty()) continue;
		ret += buf;
		ret += L'\n';
	}

	if (file.bad())
	{
		ret.clear();
		return ret;
	}
	return ret;
}