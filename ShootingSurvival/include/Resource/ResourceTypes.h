#pragma once

#include "Graphic/BitmapRenderPolicy.h"
namespace Resource
{
	enum class Type
	{
		None,
		Bitmap,
		Animation,
		Sound,
		Font
	};
	struct Bitmap
	{
		HBITMAP bitmap{nullptr};
		uint32 width{ 0 };
		uint32 height{0};
		BitmapAlphaMode alphaMode{ BitmapAlphaMode::NoAlphaChannel };
	public:
		Bitmap() = default;
		Bitmap(HBITMAP bitmap, uint32 width, uint32 height, BitmapAlphaMode alphaMode) noexcept;
		~Bitmap();

		Bitmap(const Bitmap&) = delete;
		Bitmap& operator= (const Bitmap&) = delete;

		Bitmap(Bitmap&&) noexcept;
		Bitmap& operator= (Bitmap&&) noexcept;

	};
	struct Animation
	{
		std::wstring bitmapKey{};

		uint32 startFrame{};
		uint32 endFrame{};
		uint32 loopStart{};
		uint32 loopEnd{};
		bool hasExplicitLoopEnd{ false };
		std::vector<Rect2<int>> frameRects{};
		std::vector<Vector2<int>> pivots{};
		std::vector<float> frameTimes{};
	public:
		Animation() = default;
		~Animation() = default;

		Animation(const Animation&) = delete;
		Animation& operator= (const Animation&) = delete;

		Animation(Animation&&) noexcept = default;
		Animation& operator= (Animation&&) noexcept = default;

	};
	struct Sound
	{
		FMOD::Sound* sound{ nullptr };
	public:
		Sound() = default;
		Sound(FMOD::Sound* sound) noexcept;
		~Sound();

		Sound(const Sound&) = delete;
		Sound& operator= (const Sound&) = delete;

		Sound(Sound&&) noexcept;
		Sound& operator= (Sound&&) noexcept;
	};
	struct Font
	{
		std::wstring fontFamily{};
		std::wstring path{};
		bool isPrivate{ false };

	public:
		Font() = default;
		Font(std::wstring_view fontFamily, std::wstring_view path, bool isPrivate) noexcept;
		~Font();

		Font(const Font&) = delete;
		Font& operator= (const Font&) = delete;

		Font(Font&&) noexcept;
		Font& operator= (Font&&) noexcept;
	};

	using Payload = std::variant<std::monostate,
		Bitmap,
		Animation,
		Sound,
		Font
	>;
}