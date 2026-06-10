#include "pch.h"
#include "Resource/ResourceTypes.h"

namespace Resource
{
	Bitmap::Bitmap(
		HBITMAP bitmap, 
		uint32 width, 
		uint32 height,
		BitmapAlphaMode alphaMode
		) noexcept
		:
		bitmap{bitmap},
		width{width},
		height{height},
		alphaMode{alphaMode}
	{
	}

	Bitmap::~Bitmap()
	{
		if(bitmap)
		{
			DeleteObject(bitmap);
			bitmap = nullptr;
		}
	}

	Bitmap::Bitmap(Bitmap&& rhs) noexcept
		:
		bitmap{rhs.bitmap},
		width{rhs.width},
		height{rhs.height},
		alphaMode{rhs.alphaMode}
	{
		rhs.bitmap = nullptr;
		rhs.width = 0;
		rhs.height = 0;
		rhs.alphaMode = BitmapAlphaMode::NoAlphaChannel;
	}

	Bitmap& Bitmap::operator=(Bitmap&& rhs) noexcept
	{
		if (this == &rhs)
			return *this;

		if (bitmap)
		{
			DeleteObject(bitmap);
		}
		bitmap = rhs.bitmap;
		rhs.bitmap = nullptr;

		width = rhs.width;
		rhs.width = 0;

		height = rhs.height;
		rhs.height = 0;

		alphaMode = rhs.alphaMode;
		rhs.alphaMode = BitmapAlphaMode::NoAlphaChannel;
		return *this;
	}

	Sound::Sound(FMOD::Sound* sound) noexcept
		:
		sound{sound}
	{
	}

	Sound::~Sound()
	{
		if(sound)
		{
			sound->release();
			sound = nullptr;
		}
	}
	Sound::Sound(Sound&& rhs) noexcept
		: sound{rhs.sound}
	{
		rhs.sound = nullptr;
	}
	Sound& Sound::operator=(Sound&& rhs) noexcept
	{
		if (this == &rhs)
			return *this;

		if (sound)
		{
			sound->release();
		}

		sound = rhs.sound;
		rhs.sound = nullptr;

		return *this;
	}

	Font::Font(std::wstring_view fontFamily,
		std::wstring_view path, 
		bool isPrivate) noexcept
		:
		fontFamily {fontFamily},
		path{path},
		isPrivate{isPrivate}
	{
	}


	Font::~Font()
	{
		if (isPrivate && !path.empty())
		{
			RemoveFontResourceExW(path.c_str(), FR_PRIVATE, NULL);
		}
	}
	Font::Font(Font&& rhs) noexcept
		: 
		fontFamily{std::move(rhs.fontFamily)},
		path{ std::move(rhs.path) },
		isPrivate{rhs.isPrivate}
	{
		rhs.fontFamily.clear();
		rhs.path.clear();
		rhs.isPrivate = false;
	}

	Font& Font::operator=(Font&& rhs) noexcept
	{
		if (this == &rhs)
			return *this;

		if (isPrivate && !path.empty())
		{
			RemoveFontResourceExW(path.c_str(), FR_PRIVATE, NULL);
		}
		fontFamily = std::move(rhs.fontFamily);
		rhs.fontFamily.clear();

		path = std::move(rhs.path);
		rhs.path.clear();

		isPrivate = rhs.isPrivate;
		rhs.isPrivate = false;

		return *this;
	}
}
