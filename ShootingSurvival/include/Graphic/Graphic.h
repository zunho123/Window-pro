#pragma once
#include "Color.h"
namespace RenderSpec
{
	struct Segment2D;
	struct Rect2D;
	struct Ellipse2D;
	struct Text2D;
	struct Sprite2D;
}

namespace Resource
{
	struct Bitmap;
	struct Font;
}

class ResourceStorage;

class Graphic : public IEngineModule
{
	HWND _hWnd;

	HDC _hDC;
	HDC _backDC;
	HDC _imgDC;
	HDC _imgProcessDC;

	HBITMAP _oldBitmap;
	HBITMAP _dibSection;
	HBITMAP _oldImgBitmap;
	HBITMAP _imgDIBSection;

	uint32* _pixels;
	uint32* _imagePixels;

	RECT _winSize;

	const ResourceStorage* _resourceStorage;


	struct FontCacheKey
	{
		std::wstring family{};
		int weight{};
		int fontSize{};

		bool operator== (const FontCacheKey& rhs) const noexcept
		{
			return family == rhs.family &&
				weight == rhs.weight &&
				fontSize == rhs.fontSize;
		}
	};

	struct FontCacheKeyHash
	{
		size_t operator()(const FontCacheKey& key) const noexcept
		{
			size_t h = std::hash<std::wstring>{}(key.family);

			auto combine = [&](size_t v)
				{
					h ^= v + 0x9e3779b97f4a7c15ULL +
						(h << 6) + (h >> 2);
				};

			combine(std::hash<int>{}(key.weight));
			combine(std::hash<int>{}(key.fontSize));

			return h;
		}
	};

	std::unordered_map<FontCacheKey, HFONT, FontCacheKeyHash>
		_fontCache{};

public:
	Graphic(HWND hWnd);
	~Graphic();

	void Init(const ResourceStorage* storage);
	virtual void OnEvent(Event&) override;

	// Render commands are independent from the event system.
	// Graphic only handles system-level events such as window resize.
	void Render(std::span<const class GDIRenderCommand>);
private:
	void ResizeWindow(HWND hWnd);
	void InterpretGDICommand(const GDIRenderCommand&);

	bool ClipSegment2DToViewport(
		int& x0,
		int& y0,
		int& x1,
		int& y1, 
		int width
	);
	bool ClipRect2DToViewport(
		int& left,
		int& top,
		int& right,
		int& bottom
	);
	
	bool ClipRect2DToViewport(
		Rect2<int>& rect
	);

	void FillHorizontalSpan(int y, int x0, int x1, uint32 color);
	void FillVerticalSpan(int x, int y0, int y1, uint32 color);

	void DrawSegment2DSoftware(
		int x0,
		int y0,
		int x1,
		int y1,
		const RenderSpec::Segment2D& spec
	);

	void FillRect2DSoftware(
		int left,
		int top,
		int right,
		int bottom,
		uint32 color
	);
	void DrawRect2DSoftware(
		int left,
		int top,
		int right,
		int bottom,
		const RenderSpec::Rect2D& spec);

	void FillEllipse2DSoftware(
		int left,
		int top,
		int right,
		int bottom,
		uint32 color
	);

	void DrawFilledOutlineEllipse2DSoftware(
		int left,
		int top,
		int right,
		int bottom,
		int outlineWidth,
		uint32 fillColor,
		uint32 outlineColor
	);
	void DrawOutlineEllipse2DSoftware(
		int left,
		int top,
		int right,
		int bottom,
		int outlineWidth,
		uint32 color
	);

	void DrawEllipse2DSoftware(
		int left,
		int top,
		int right,
		int bottom,
		const RenderSpec::Ellipse2D& spec
	);

	struct SpriteRectPlan
	{
		// Destination Rect sent by RenderSystem
		Rect2<int> commandRect;

		// Actually drawn Rect after applying policy and anchor.
		Rect2<int> drawRect;

		// drawRect after viewport clipping
		Rect2<int> visibleRect;

		// bitmap source region corresponding to visibleRect.
		Rect2<int> srcRect;

	};

	Vector2<int> AnchorPoint
	(
		const Rect2<int>& commandRect,
		BitmapAnchor anchor
	);
	Rect2<int> MakeAnchoredRect
	(
		const Rect2<int>& commandRect,
		int drawW,
		int drawH,
		BitmapAnchor anchor
	);

	Rect2<int> MakePivottedRect
	(
		const Rect2<int>& commandRect,
		int drawW,
		int drawH,
		float scaleX,
		float scaleY,
		const Vector2<int>& pivot,
		BitmapAnchor anchor
	);

	SpriteRectPlan MakeSpriteRectPlan(
		const Rect2<int>& commandRect,
		const Rect2<int>& baseSrcRect,
		const RenderSpec::Sprite2D&
	);

	void DrawSprite2DGDI(
		int left,
		int top,
		int right,
		int bottom,
		const RenderSpec::Sprite2D& spec
	);

	bool ClipSpriteRectPlan(SpriteRectPlan&);

	void DrawSpriteRectPlan
	(
		const SpriteRectPlan& plan,
		const Resource::Bitmap& bitmap,
		bool flipX,
		bool flipY
	);

	HFONT CreateOrGetCachedFont(
		const Resource::Font& font,
		int pixelHeight,
		int weight
	);
	void DrawText2DGDI(
		int left,
		int top,
		int right,
		int bottom,
		const RenderSpec::Text2D& spec
	);
};
