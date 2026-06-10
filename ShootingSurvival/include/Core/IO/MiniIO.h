#pragma once
// MiniIO - Basic IO Manager for Initialization
//
class MiniIO
{
private:
	MiniIO() = default;
public:
	static Bytes ReadAllBytes(std::wstring_view fileName);
	static std::wstring ReadAllString(std::wstring_view fileName);
};
