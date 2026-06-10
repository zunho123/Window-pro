#include "pch.h"
#include "IEngineModule.h"
#include "Graphic/RenderCommand.h"
#include "Graphic/API/GDIRenderCommand.h"
#include "Graphic/Graphic.h"

#include "Resource/ResourceStorage.h"

Graphic::Graphic(HWND hWnd)
	:
	IEngineModule(),
	_hWnd{ hWnd },
	_hDC{ GetDC(hWnd) },
	_backDC{nullptr},
	_imgDC{nullptr},
	_imgProcessDC{nullptr},

	_oldBitmap{ nullptr },
	_dibSection{ nullptr },
	_oldImgBitmap{nullptr},
	_imgDIBSection{nullptr},

	_pixels{ nullptr },
	_imagePixels{nullptr},

	_winSize{},
	_resourceStorage{nullptr}
{
}

Graphic::~Graphic()
{

	for (auto& [key, font] : _fontCache)
	{
		if(font)
			DeleteObject(font);
	}

	_fontCache.clear();

	if (_imgProcessDC && _oldImgBitmap)
	{
		SelectObject(_imgProcessDC, _oldImgBitmap);
		_oldImgBitmap = nullptr;
	}
	if (_imgProcessDC)
	{
		DeleteDC(_imgProcessDC);
		_imgProcessDC = nullptr;
	}
	if (_imgDIBSection)
	{
		DeleteObject(_imgDIBSection);
		_imgDIBSection = nullptr;
	}
	if (_imgDC)
	{
		DeleteDC(_imgDC);
		_imgDC = nullptr;
	}
	if (_backDC && _oldBitmap)
	{
		SelectObject(_backDC, _oldBitmap);
		_oldBitmap = nullptr;
	}
	if (_dibSection)
	{
		DeleteObject(_dibSection);
		_dibSection = nullptr;
	}
	if(_backDC)
	{
		DeleteDC(_backDC);
		_backDC = nullptr;
	}
	ReleaseDC(_hWnd, _hDC);
}

void Graphic::Init(const ResourceStorage* storage)
{
	_resourceStorage = storage;

	_backDC = CreateCompatibleDC(_hDC);
	if (!_backDC)
	{
		// TODO : Throw an Error
		return;
	}
	SetGraphicsMode(_backDC, GM_ADVANCED);
	_imgDC = CreateCompatibleDC(_backDC);
	if (!_imgDC)
	{
		DeleteDC(_backDC);
		// Throw an Error also here
		return;
	}
	_imgProcessDC = CreateCompatibleDC(_backDC);
	if (!_imgProcessDC)
	{
		DeleteDC(_imgDC);
		DeleteDC(_backDC);
		// Throw an Error...
		return;
	}
	ResizeWindow(_hWnd);
}

void Graphic::OnEvent(Event& event)
{
	switch (event.code())
	{
	case EventCode::WindowResolution:
	{
		if (event.action() == EventAction::Notify)
		{
			ResizeWindow(_hWnd);
		}
		break;
	}
	}
}

void Graphic::ResizeWindow(HWND hWnd)
{
	if (!_backDC || !_imgProcessDC)
	{
		return;
	}
	GetClientRect(hWnd, &_winSize);
	if (_oldBitmap)
	{
		SelectObject(_backDC, _oldBitmap);
		_oldBitmap = nullptr;
	}
	if (_dibSection)
	{
		DeleteObject(_dibSection);
	}
	if (_oldImgBitmap)
	{
		SelectObject(_imgProcessDC, _oldImgBitmap);
		_oldImgBitmap = nullptr;
	}
	if (_imgDIBSection)
	{
		DeleteObject(_imgDIBSection);
	}

	BITMAPINFO info{};
	info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	info.bmiHeader.biWidth = _winSize.right;
	info.bmiHeader.biHeight = _winSize.bottom * -1;
	info.bmiHeader.biPlanes = 1;
	info.bmiHeader.biBitCount = 32;

	void* bits, *imageBits;
	_dibSection = CreateDIBSection(_backDC, &info, DIB_RGB_COLORS,
		&bits, NULL, 0);
	_imgDIBSection = CreateDIBSection(_imgProcessDC, &info, DIB_RGB_COLORS,
		&imageBits, NULL, 0);
	if (!_dibSection || !bits || !_imgDIBSection || !imageBits)
	{
		_pixels = nullptr;
		_imagePixels = nullptr;
		// Throw Error with Debugger
		return;
	}
	_pixels = reinterpret_cast<uint32*>(bits);
	_imagePixels = reinterpret_cast<uint32*>(imageBits);

	_oldBitmap = static_cast<HBITMAP>(SelectObject(_backDC, _dibSection));
	_oldImgBitmap = static_cast<HBITMAP>(SelectObject(_imgProcessDC, _imgDIBSection));
}

void Graphic::InterpretGDICommand(const GDIRenderCommand& command)
{
	const auto center = command._destCenterPos;
	const auto size = command._destSize;

	const int rawLeft = static_cast<int>(center.x - size.x / 2.f);
	const int rawRight = static_cast<int>(center.x + size.x / 2.f);
	const int rawTop = static_cast<int>(center.y - size.y / 2.f);
	const int rawBottom = static_cast<int>(center.y + size.y / 2.f);

	auto renderFuncs = [&](const auto& payload)
	{
		using PayloadType = std::remove_cvref_t<decltype(payload)>;
		if constexpr (std::same_as<PayloadType, RenderSpec::Segment2D>)
		{
			int left = static_cast<int>(payload._start.x);
			int top = static_cast<int>(payload._start.y);
			int right = static_cast<int>(payload._end.x);
			int bottom = static_cast<int>(payload._end.y);

			if (!ClipSegment2DToViewport(left, top, right, bottom, payload._width))
				return;
			DrawSegment2DSoftware(left, top, right, bottom, payload);
		}
		else if constexpr (std::same_as<PayloadType, RenderSpec::Rect2D>)
		{
			int left = rawLeft, top = rawTop;
			int right = rawRight, bottom = rawBottom;

			DrawRect2DSoftware(left,top,right,bottom, payload);
		}
		else if constexpr (std::same_as<PayloadType, RenderSpec::Ellipse2D>)
		{
			int left = rawLeft, top = rawTop;
			int right = rawRight, bottom = rawBottom;

			if (right <= 0 || bottom <= 0 || left >= _winSize.right || top >= _winSize.bottom)
				return;
			DrawEllipse2DSoftware(left, top, right, bottom, payload);
		}
		else if constexpr (std::same_as<PayloadType, RenderSpec::Text2D>)
		{
			int left = rawLeft, top = rawTop;
			int right = rawRight, bottom = rawBottom;

			if (!_resourceStorage)
				return;
			DrawText2DGDI(left, top, right, bottom, payload);
		}
		else if constexpr (std::same_as<PayloadType, RenderSpec::Sprite2D>)
		{
			if (!_resourceStorage)
				return;

			int left = rawLeft, top = rawTop;
			int right = rawRight, bottom = rawBottom;

			DrawSprite2DGDI(left, top, right, bottom, payload);
		}
	};
	std::visit(renderFuncs, command._renderPayload);
}

bool Graphic::ClipSegment2DToViewport(int& x0, int& y0, int& x1, int& y1, int width)
{
	// Liang-Barsky Algorithm
	const int margin = std::max(0, width / 2);

	const float xMin = static_cast<float>(-margin);
	const float yMin = static_cast<float>(-margin);

	const float xMax = static_cast<float>(_winSize.right - 1 + margin);
	const float yMax = static_cast<float>(_winSize.bottom - 1 + margin);

	const float dx = static_cast<float>(x1 - x0);
	const float dy = static_cast<float>(y1 - y0);

	float t0 = 0.0f;
	float t1 = 1.0f;

	auto ClipTest = [&](float p, float q) -> bool
	{
		if (p == 0.0f)
			return q >= 0.0f;

		const float r = q / p;

		if (p < 0.f)
		{
			if (r > t1)
				return false;
			if (r > t0)
				t0 = r;
		}
		else
		{
			if (r < t0)
				return false;
			if (r < t1)
				t1 = r;
		}
		return true;
	};

	if (!ClipTest(-dx, static_cast<float>(x0) - xMin)) return false;
	if (!ClipTest(dx, xMax - static_cast<float>(x0))) return false;
	if (!ClipTest(-dy, static_cast<float>(y0) - yMin)) return false;
	if (!ClipTest(dy, yMax - static_cast<float>(y0))) return false;

	if (t0 > t1)
		return false;

	const float oldX0 = static_cast<float>(x0);
	const float oldY0 = static_cast<float>(y0);

	const float nx0 = oldX0 + dx * t0;
	const float ny0 = oldY0 + dy * t0;
	const float nx1 = oldX0 + dx * t1;
	const float ny1 = oldY0 + dy * t1;

	x0 = static_cast<int>(std::lround(nx0));
	y0 = static_cast<int>(std::lround(ny0));
	x1 = static_cast<int>(std::lround(nx1));
	y1 = static_cast<int>(std::lround(ny1));

	return true;
}

bool Graphic::ClipRect2DToViewport(int& left, int& top, int& right, int& bottom)
{
	if (left >= right || top >= bottom) return false;

	left = std::max(left, 0);
	top = std::max(top, 0);
	right = std::min(right, static_cast<int>(_winSize.right));
	bottom = std::min(bottom, static_cast<int>(_winSize.bottom));

	// Even if world-space objects are culled before rendering,
	// screen-space clipping is still required to avoid out-of-bounds pixel access.
	return left < right && top < bottom;
}

bool Graphic::ClipRect2DToViewport(Rect2<int>& rect)
{
	int left = rect.min.x;
	int top = rect.min.y;
	int right = rect.max.x;
	int bottom = rect.max.y;

	if (!ClipRect2DToViewport(left, top, right, bottom))
		return false;

	rect = Rect2<int>
	{
		Vector2<int>{left,top},
		Vector2<int>{right, bottom}
	};
	return true;
}

void Graphic::FillHorizontalSpan(
	int y,
	int x0,
	int x1,
	uint32 color)
{
	if (y < 0 || y >= _winSize.bottom)
		return;

	if (x0 > x1)
		std::swap(x0, x1);

	x0 = std::max(0, x0);
	x1 = std::min(x1, static_cast<int>(_winSize.right - 1));

	if (x0 > x1)
		return;

	auto* row = _pixels + y * _winSize.right;

	std::fill(row + x0, row + x1 + 1, color);

}

void Graphic::FillVerticalSpan(
	int x,
	int y0,
	int y1,
	uint32 color)
{
	if (x < 0 || x >= _winSize.right)
		return;

	if (y0 > y1)
		std::swap(y0, y1);

	y0 = std::max(0, y0);
	y1 = std::min(y1, static_cast<int>(_winSize.bottom - 1));

	if (y0 > y1)
		return;

	for (int y = y0; y <= y1; ++y)
	{
		_pixels[y * _winSize.right + x] = color;
	}

}
void Graphic::DrawSegment2DSoftware(
	int x0, 
	int y0,
	int x1,
	int y1,
	const RenderSpec::Segment2D& spec)
{
	if (spec._color.a == 0 || spec._width == 0) return;
	uint32 color = spec._color.ConvertToGDIRawBGRA();
	int width = spec._width;

	const int r = std::max(0, width / 2);

	int dx = std::abs(x1 - x0);
	int dy = std::abs(y1 - y0);

	int sx = (x0 < x1) ? 1 : -1;
	int sy = (y0 < y1) ? 1 : -1; 

	int err = dx - dy;

	while (true)
	{
		if (dx >= dy)
		{
			FillVerticalSpan(x0, y0 - r, y0 + r, color);
		}
		else
		{
			FillHorizontalSpan(y0, x0 - r, x0 + r, color);
		}

		if (x0 == x1 && y0 == y1)
			break;

		const int e2 = err * 2;

		if (e2 > -dy)
		{
			err -= dy;
			x0 += sx;
		}
		if(e2 < dx)
		{
			err += dx;
			y0 += sy;
		}
	}
}

void Graphic::FillRect2DSoftware(
	int left, 
	int top,
	int right,
	int bottom, 
	uint32 color)
{
	if (!ClipRect2DToViewport(left, top, right, bottom)) return;
	for (int y = top; y < bottom; ++y)
	{
		auto* row = _pixels + y * _winSize.right;
		std::fill(row + left, row + right, color);
	}
}

void Graphic::DrawRect2DSoftware(
	int left,
	int top,
	int right,
	int bottom,
	const RenderSpec::Rect2D& spec)
{

	bool hasOutline = spec._outlineColor.a > 0 && spec._outlineWidth > 0;
	bool hasFill = spec._fillColor.a > 0;
	if (!hasOutline && !hasFill) return;

	uint32 outlineColor = spec._outlineColor.ConvertToGDIRawBGRA();
	uint32 fillColor = spec._fillColor.ConvertToGDIRawBGRA();
	int32 outlineWidth = spec._outlineWidth;

	if(hasFill)
	{
		FillRect2DSoftware(left, top, right, bottom, fillColor);
	}

	if(hasOutline)
	{
		int32 sideTop = std::clamp(top + outlineWidth,
			0, static_cast<int>(_winSize.bottom));
		int32 sideBottom = std::clamp(bottom - outlineWidth,
			0, static_cast<int>(_winSize.bottom));
		const int width = right - left;
		const int height = bottom - top;

		outlineWidth = std::min(outlineWidth, width);
		outlineWidth = std::min(outlineWidth, height);

		FillRect2DSoftware(left, top, right, top + outlineWidth, outlineColor);
		FillRect2DSoftware(left, bottom - outlineWidth, right, bottom, outlineColor);
		FillRect2DSoftware(right - outlineWidth, top, right, bottom, outlineColor);
		FillRect2DSoftware(left, top, left + outlineWidth, bottom, outlineColor);

	}

}

void Graphic::FillEllipse2DSoftware(
	int left, 
	int top,
	int right, 
	int bottom, 
	uint32 color
)
{

	// Midpoint-Ellipse Algorithm
	int rx{ (right - left) / 2 };
	int ry{ (bottom - top) / 2 };
	int xc{ right - rx };
	int yc{ bottom - ry };

	float x = 0;
	float y = static_cast<float>(ry);

	float d1 = (ry * ry) - (rx * rx * ry) + (0.25f * rx * rx);
	float dx = 2 * ry * ry * x;
	float dy = 2 * rx * rx * y;

	// region 1
	while (dx < dy)
	{
		int px0 = static_cast<int>(x + xc);
		int px1 = static_cast<int>(-x + xc);
		int py0 = static_cast<int>(y + yc);
		int py1 = static_cast<int>(-y + yc);

		FillHorizontalSpan(py0, px0, px1, color);
		FillHorizontalSpan(py1, px0, px1, color);

		if (d1 < 0)
		{
			x++;
			dx = dx + (2 * ry * ry);
			d1 = d1 + dx + (ry * ry);
		}
		else
		{
			x++;
			y--;
			dx = dx + (2 * ry * ry);
			dy = dy - (2 * rx * rx);
			d1 = d1 + dx - dy + (ry * ry);
		}
	}

	float d2 = ((ry * ry) * ((x + 0.5f) * (x + 0.5f))) +
		((rx * rx) * ((y - 1) * (y - 1))) -
		(rx * rx * ry * ry);

	// plotting region 2
	while (y >= 0)
	{

		int px0 = static_cast<int>(x + xc);
		int px1 = static_cast<int>(-x + xc);
		int py0 = static_cast<int>(y + yc);
		int py1 = static_cast<int>(-y + yc);

		FillHorizontalSpan(py0, px0, px1, color);
		FillHorizontalSpan(py1, px0, px1, color);

		if (d2 > 0)
		{
			y--;
			dy = dy - (2 * rx * rx);
			d2 = d2 + (rx * rx) - dy;
		}
		else
		{
			y--;
			x++;
			dx = dx + (2 * ry * ry);
			dy = dy - (2 * rx * rx);
			d2 = d2 + dx - dy + (rx * rx);
		}
	}
	
}

void Graphic::DrawFilledOutlineEllipse2DSoftware(
	int left,
	int top, 
	int right, 
	int bottom, 
	int outlineWidth,
	uint32 fillColor, 
	uint32 outlineColor
)
{
	// Midpoint-Ellipse Algorithm
	int rx{ (right - left) / 2 };
	int ry{ (bottom - top) / 2 };
	int xc{ right - rx };
	int yc{ bottom - ry };


	const int irx = std::max(0, rx - outlineWidth);
	const int iry = std::max(0, ry - outlineWidth);

	for (int dy = -ry; dy <= ry; ++dy)
	{
		float ny = static_cast<float>(dy) / static_cast<float>(ry);
		float outerInside = 1.0f - ny * ny;

		if (outerInside < 0.0f)
			continue;

		int outerSpan = static_cast<int>(std::floor(rx * std::sqrt(outerInside)));

		int y = yc + dy;
		int outerL = xc - outerSpan;
		int outerR = xc + outerSpan;

		if (iry <= 0 || std::abs(dy) > iry)
		{
			FillHorizontalSpan(y, outerL, outerR, outlineColor);
			continue;
		}

		float iny = static_cast<float>(dy) / static_cast<float>(iry);
		float innerInside = 1.f - iny * iny;

		if (innerInside < 0.0f)
			continue;

		int innerSpan = static_cast<int>(std::floor(irx * std::sqrt(innerInside)));

		int innerL = xc - innerSpan;
		int innerR = xc + innerSpan;

		FillHorizontalSpan(y, outerL, innerL - 1, outlineColor);
		FillHorizontalSpan(y, innerL, innerR, fillColor);
		FillHorizontalSpan(y, innerR + 1, outerR, outlineColor);
	}
}

void Graphic::DrawOutlineEllipse2DSoftware(
	int left, 
	int top, 
	int right, 
	int bottom, 
	int outlineWidth,
	uint32 color
)
{
	// Midpoint-Ellipse Algorithm
	int rx{ (right - left) / 2 };
	int ry{ (bottom - top) / 2 };
	int xc{ right - rx };
	int yc{ bottom - ry };


	const int irx = std::max(0, rx - outlineWidth);
	const int iry = std::max(0, ry - outlineWidth);

	for (int dy = -ry; dy <= ry; ++dy)
	{
		float ny = static_cast<float>(dy) / static_cast<float>(ry);
		float outerInside = 1.0f - ny * ny;

		if (outerInside < 0.0f)
			continue;

		int outerSpan = static_cast<int>(std::floor(rx * std::sqrt(outerInside)));

		int y = yc + dy;
		int outerL = xc - outerSpan;
		int outerR = xc + outerSpan;

		// Fill whole outer space if it's out of inner ellipse range
		if (iry <= 0 || std::abs(dy) > iry)
		{
			FillHorizontalSpan(y, outerL, outerR, color);
			continue;
		}

		float iny = static_cast<float>(dy) / static_cast<float>(iry);
		float innerInside = 1.0f - iny * iny;

		if (innerInside < 0.0f)
			continue;

		int innerSpan = static_cast<int>(std::floor(irx * std::sqrt(innerInside)));

		int innerL = xc - innerSpan;
		int innerR = xc + innerSpan;

		FillHorizontalSpan(y, outerL, innerL - 1, color);
		FillHorizontalSpan(y, innerR + 1, outerR, color);
	}
}

void Graphic::DrawEllipse2DSoftware(
	int left, 
	int top, 
	int right, 
	int bottom, 
	const RenderSpec::Ellipse2D& spec
)
{
	bool hasFill = spec._fillColor.a > 0;
	bool hasOutline = spec._outlineColor.a > 0 && spec._outlineWidth > 0;

	if (!hasFill && !hasOutline)
		return;

	uint32 outlineColor = spec._outlineColor.ConvertToGDIRawBGRA();
	uint32 fillColor = spec._fillColor.ConvertToGDIRawBGRA();
	uint32 outlineWidth = spec._outlineWidth;

	if (hasFill && hasOutline)
	{
		// Use this if got an rendering error
		/*FillEllipse2DSoftware(left, top, right, bottom, outlineColor);
		FillEllipse2DSoftware(left + outlineWidth, top + outlineWidth,
			right - outlineWidth, bottom - outlineWidth, fillColor);*/
		DrawFilledOutlineEllipse2DSoftware(left, top, right, bottom, outlineWidth, fillColor, outlineColor);
	}
	else if (hasFill)
	{
		FillEllipse2DSoftware(left, top, right, bottom, fillColor);
	}
	else if(hasOutline)
	{
		DrawOutlineEllipse2DSoftware(left, top, right, bottom, outlineWidth, outlineColor);
	}
}

Vector2<int> Graphic::AnchorPoint(
	const Rect2<int>& commandRect,
	BitmapAnchor anchor
)
{
	const int commandW = commandRect.width();
	const int commandH = commandRect.height();

	switch (anchor)
	{
	case BitmapAnchor::TopLeft:
	{
		return Vector2<int>{commandRect.min.x, commandRect.min.y};
	}
	case BitmapAnchor::TopCenter:
	{
		return Vector2<int>{commandRect.min.x + commandW / 2, commandRect.min.y};
	}
	case BitmapAnchor::TopRight:
	{
		return Vector2<int>{commandRect.max.x, commandRect.min.y};
	}
	case BitmapAnchor::CenterLeft:
	{
		return Vector2<int>{commandRect.min.x, commandRect.min.y + commandH / 2};
	}
	case BitmapAnchor::Center:
	{
		return Vector2<int>{commandRect.min.x + commandW /2, commandRect.min.y + commandH / 2};
	}
	case BitmapAnchor::CenterRight:
	{
		return Vector2<int>{commandRect.max.x, commandRect.min.y + commandH / 2};
	}
	case BitmapAnchor::BottomLeft:
	{
		return Vector2<int>{commandRect.min.x, commandRect.max.y};
	}
	case BitmapAnchor::BottomCenter:
	{
		return Vector2<int>{commandRect.min.x + commandW / 2,
			commandRect.max.y };
	}
	case BitmapAnchor::BottomRight:
	{
		return Vector2<int>{commandRect.max.x, commandRect.max.y};
	}
	default:
	{
		return Vector2<int>{commandRect.min.x + commandW / 2, commandRect.min.y + commandH / 2};
	}
	}
}

Rect2<int> Graphic::MakeAnchoredRect(
	const Rect2<int>& commandRect,
	int drawW, 
	int drawH, 
	BitmapAnchor anchor
)
{
	Vector2<int> pivot{};
	switch (anchor)
	{
	case BitmapAnchor::TopCenter:
		pivot.x = (drawW + 1) / 2;
		break;
	case BitmapAnchor::TopRight:
		pivot.x = drawW;
		break;
	case BitmapAnchor::CenterLeft:
		pivot.y = (drawH + 1) / 2;
		break;
	case BitmapAnchor::Center:
		pivot.x = (drawW + 1) / 2;
		pivot.y = (drawH + 1) / 2;
		break;
	case BitmapAnchor::CenterRight:
		pivot.x = drawW;
		pivot.y = (drawH + 1) / 2;
		break;
	case BitmapAnchor::BottomLeft:
		pivot.y = drawH;
		break;
	case BitmapAnchor::BottomCenter:
		pivot.x = (drawW + 1) / 2;
		pivot.y = drawH;
		break;
	case BitmapAnchor::BottomRight:
		pivot.x = drawW;
		pivot.y = drawH;
		break;
	}
	return MakePivottedRect(commandRect, drawW,
		drawH, 1.f, 1.f, pivot, anchor);
}

Rect2<int> Graphic::MakePivottedRect
(
	const Rect2<int>& commandRect, 
	int drawW, 
	int drawH,
	float scaleX,
	float scaleY,
	const Vector2<int>& pivot,
	BitmapAnchor anchor
)
{
	Vector2<int> anchorPoint = AnchorPoint(commandRect, anchor);

	const int scaledPivotX = static_cast<int>(std::round(pivot.x * scaleX));
	const int scaledPivotY = static_cast<int>(std::round(pivot.y * scaleY));

	const int left = anchorPoint.x - scaledPivotX;
	const int top = anchorPoint.y - scaledPivotY;

	return Rect2<int>{
		Vector2<int>{left, top},
		Vector2<int>{left + drawW, top + drawH}
	};
}

Graphic::SpriteRectPlan
Graphic::MakeSpriteRectPlan(
	const Rect2<int>& commandRect, 
	const Rect2<int>& baseSrcRect, 
	const RenderSpec::Sprite2D& sprite
)
{
	SpriteRectPlan ret{};
	ret.commandRect = commandRect;
	ret.srcRect = baseSrcRect;
	

	int drawW{};
	int drawH{};

	float scaleX{1.f};
	float scaleY{1.f};

	drawW = ret.commandRect.width();
	drawH = ret.commandRect.height();

	scaleX = static_cast<float>(drawW) / static_cast<float>(ret.srcRect.width());
	scaleY = static_cast<float>(drawH) / static_cast<float>(ret.srcRect.height());
	/*switch (sprite._policy)
	{
	case BitmapPolicy::Default:
	{
		drawW = ret.srcRect.width();
		drawH = ret.srcRect.height();
		break;
	}
	case BitmapPolicy::Stretch:
	{
		ret.drawRect = ret.commandRect;
		ret.visibleRect = ret.drawRect;
		return ret;
	}
	case BitmapPolicy::Fit:
	{
		scaleX =
			static_cast<float>(ret.commandRect.width()) /
			static_cast<float>(ret.srcRect.width());

		scaleY =
			static_cast<float>(ret.commandRect.height()) /
			static_cast<float>(ret.srcRect.height());

		const float scale = std::min(scaleX, scaleY);

		drawW = static_cast<int>(std::round(ret.srcRect.width() * scale));
		drawH = static_cast<int>(std::round(ret.srcRect.height() * scale));

		scaleX = scale;
		scaleY = scale;
		break;
	}
	case BitmapPolicy::Fill:
	{
		scaleX =
			static_cast<float>(ret.commandRect.width()) /
			static_cast<float>(ret.srcRect.width());

		scaleY =
			static_cast<float>(ret.commandRect.height()) /
			static_cast<float>(ret.srcRect.height());

		const float scale = std::max(scaleX, scaleY);

		drawW = static_cast<int>(std::round(ret.srcRect.width() * scale));
		drawH = static_cast<int>(std::round(ret.srcRect.height() * scale));

		scaleX = scale;
		scaleY = scale;

		break;
	}
	default:
		assert(false && "Not implemented :(");
		std::terminate();
		break;
	}
	*/
	if (sprite._pivot)
	{
		Vector2<int> pivot = *sprite._pivot;

		if (sprite._flipX)
		{
			pivot.x = ret.srcRect.width() - pivot.x;
		}
		if (sprite._flipY)
		{
			pivot.y = ret.srcRect.height() - pivot.y;
		}
		ret.drawRect = MakePivottedRect(
			ret.commandRect,
			drawW,
			drawH,
			scaleX, 
			scaleY,
			pivot,
			sprite._anchor
		);
	}
	else
	{
		ret.drawRect = MakeAnchoredRect(
			ret.commandRect,
			drawW,
			drawH,
			sprite._anchor
		);
	}
	ret.visibleRect = ret.drawRect;
	return ret;
}

void Graphic::DrawSprite2DGDI(
	int left,
	int top, 
	int right, 
	int bottom, 
	const RenderSpec::Sprite2D& spec
)
{

	const auto* bitmapPayload = _resourceStorage->FindPayload(spec._spriteHandle);
	if (!bitmapPayload)
		return;

	const auto* bitmap = std::get_if<Resource::Bitmap>(bitmapPayload);
	if (!bitmap)
		return;

	Rect2<int> commandBaseRect
	{
		Vector2<int>{left, top},
		Vector2<int>{right, bottom}
	};

	if (commandBaseRect.height() == 0 ||
		commandBaseRect.width() == 0)
		return;

	Rect2<int> bitmapRect{
		Vector2<int>{0,0},
		Vector2<int>{
		static_cast<int>(bitmap->width),
		static_cast<int>(bitmap->height)
		}
	};

	Rect2<int> baseSrcRect{ bitmapRect };

	if (spec._srcRect)
		baseSrcRect = *spec._srcRect;

	if (baseSrcRect.width() == 0 || baseSrcRect.height() == 0)
		return;

	if (!Intersects(baseSrcRect, bitmapRect))
		return;

	auto clippedBaseSrcRect = Clip(baseSrcRect, bitmapRect);

	SpriteRectPlan plan{ 
		MakeSpriteRectPlan(
			commandBaseRect,
			clippedBaseSrcRect,
			spec
		) 
	};

	DrawSpriteRectPlan(plan, *bitmap, spec._flipX, spec._flipY);
}

bool Graphic::ClipSpriteRectPlan(SpriteRectPlan& plan)
{
	if (!Intersects(plan.drawRect, plan.commandRect))
		return false;

	plan.visibleRect = Clip(plan.drawRect, plan.commandRect);
	if (!ClipRect2DToViewport(plan.visibleRect))
		return false;

	const float lRatio =
		static_cast<float>(plan.visibleRect.min.x - plan.drawRect.min.x) /
		static_cast<float>(plan.drawRect.width());

	const float rRatio =
		static_cast<float>(plan.visibleRect.max.x - plan.drawRect.min.x) /
		static_cast<float>(plan.drawRect.width());

	const float tRatio =
		static_cast<float>(plan.visibleRect.min.y - plan.drawRect.min.y) /
		static_cast<float>(plan.drawRect.height());

	const float bRatio =
		static_cast<float>(plan.visibleRect.max.y - plan.drawRect.min.y) /
		static_cast<float>(plan.drawRect.height());

	const int srcW = plan.srcRect.width();
	const int srcH = plan.srcRect.height();

	int srcLeft = plan.srcRect.min.x + static_cast<int>(std::floor(lRatio * srcW));
	int srcRight = plan.srcRect.min.x + static_cast<int>(std::ceil(rRatio * srcW));

	int srcTop = plan.srcRect.min.y + static_cast<int>(std::floor(tRatio * srcH));
	int srcBottom = plan.srcRect.min.y + static_cast<int>(std::ceil(bRatio * srcH));

	plan.srcRect = Rect2<int>{
	Vector2<int>{srcLeft, srcTop},
	Vector2<int>{srcRight, srcBottom}
	};

	return true;
}

void Graphic::DrawSpriteRectPlan
(
	const SpriteRectPlan& plan, 
	const Resource::Bitmap& bitmap,
	bool flipX, 
	bool flipY
)
{
	HBITMAP oldBitmap = static_cast<HBITMAP>(SelectObject(_imgDC, bitmap.bitmap));
	const int dstX{plan.visibleRect.min.x}, dstY{plan.visibleRect.min.y},
		dstW{plan.visibleRect.width()}, dstH{plan.visibleRect.height()};
	int srcX{plan.srcRect.min.x}, srcY{plan.srcRect.min.y},
		srcW{plan.srcRect.width()}, srcH{plan.srcRect.height()};

	if (flipX)
	{
		srcX = plan.srcRect.max.x - 1;
		srcW = -srcW;
	}
	if (flipY)
	{
		srcY = plan.srcRect.max.y - 1;
		srcH = -srcH;
	}
	if (bitmap.alphaMode == BitmapAlphaMode::Alpha)
	{
		SetStretchBltMode(_imgProcessDC, COLORONCOLOR);

		StretchBlt(_imgProcessDC, 0, 0, dstW, dstH,
			_imgDC, srcX, srcY, srcW, srcH, SRCCOPY);

		BLENDFUNCTION blend{};
		blend.AlphaFormat = AC_SRC_ALPHA;
		blend.BlendOp = AC_SRC_OVER;
		blend.BlendFlags = 0;
		blend.SourceConstantAlpha = 255;

		AlphaBlend(_backDC, dstX, dstY, dstW, dstH,
			_imgProcessDC, 0, 0, dstW, dstH, blend);
	}
	else
	{
		StretchBlt(_backDC, dstX, dstY, dstW, dstH,
			_imgDC, srcX, srcY, srcW, srcH, SRCCOPY);
	}
	SelectObject(_imgDC, oldBitmap);
}

HFONT Graphic::CreateOrGetCachedFont(
	const Resource::Font& font, 
	int pixelHeight, 
	int weight)
{
	FontCacheKey key{ font.fontFamily, pixelHeight, weight };
	auto it = _fontCache.find(key);
	if (it != _fontCache.end())
		return it->second;

	HFONT hFont = CreateFontW(-pixelHeight, 0, 0, 0, weight,
		FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		font.fontFamily.c_str());

	if (!hFont)
		return nullptr;

	_fontCache.emplace(std::move(key), hFont);
	return hFont;
}

void Graphic::DrawText2DGDI(
	int left, 
	int top, 
	int right,
	int bottom, 
	const RenderSpec::Text2D& spec
)
{
	if (spec._label.empty())
		return;

	if (spec._textColor.a == 0)
		return;

	auto* payload = _resourceStorage->FindPayload(spec._fontHandle);
	if (!payload)
		return;

	const auto* font = std::get_if<Resource::Font>(payload);

	if (!font)
		return;

	HFONT hFont = CreateOrGetCachedFont(*font, spec._fontSize, FW_NORMAL);

	if (!hFont)
		return;

	HFONT oldFont = static_cast<HFONT>(SelectObject(_backDC, hFont));
	
	COLORREF oldColor = SetTextColor(_backDC,
		RGB(spec._textColor.r, spec._textColor.g, spec._textColor.b)
	);

	int oldBkMode = SetBkMode(_backDC, TRANSPARENT);

	RECT rc{ left,top,right,bottom };

	DrawTextW(_backDC,
		spec._label.c_str(),
		static_cast<int>(spec._label.size()),
		&rc,
		DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX 
	);

	SetBkMode(_backDC, oldBkMode);
	SetTextColor(_backDC, oldColor);
	SelectObject(_backDC, oldFont);
}

void Graphic::Render(std::span<const GDIRenderCommand> commands)
{
	PatBlt(_backDC, 0, 0, _winSize.right, _winSize.bottom, BLACKNESS);
	for (const auto& command : commands)
	{
		InterpretGDICommand(command);
	}
	//
	BitBlt(_hDC, 0, 0, _winSize.right, _winSize.bottom, _backDC, 0, 0, SRCCOPY);
}

