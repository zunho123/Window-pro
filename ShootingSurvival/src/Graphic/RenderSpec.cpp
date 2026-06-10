#include "pch.h"
#include "Graphic/RenderSpec.h"

namespace RenderSpec
{
	Segment2D Segment2D::Create() noexcept
	{
		return Segment2D{};
	}
	Segment2D& Segment2D::StartPos(Vector2<float> start)& noexcept
	{
		_start = start;
		return *this;
	}

	Segment2D&& Segment2D::StartPos(Vector2<float> start)&& noexcept
	{
		_start = start;
		return std::move(*this);
	}

	Segment2D& Segment2D::EndPos(Vector2<float> end)& noexcept
	{
		_end = end;
		return *this;
	}

	Segment2D&& Segment2D::EndPos(Vector2<float> end)&& noexcept
	{
		_end = end;
		return std::move(*this);
	}

	Segment2D& Segment2D::Color(Color4I color)& noexcept
	{
		_color = color;
		return *this;
	}

	Segment2D&& Segment2D::Color(Color4I color)&& noexcept
	{
		_color = color;
		return std::move(*this);
	}

	Segment2D& Segment2D::Width(uint32 width)& noexcept
	{
		_width = width;
		return *this;
	}
	Segment2D&& Segment2D::Width(uint32 width)&& noexcept
	{
		_width = width;
		return std::move(*this);
	}

	void Segment2D::Update(RenderSpec::Update::Segment2D&& segment)
	{
		if (segment._color)
			_color = *segment._color;

		if (segment._start)
			_start = *segment._start;

		if (segment._end)
			_end = *segment._end;

		if (segment._width)
			_width = *segment._width;
	}

	Rect2D Rect2D::Create() noexcept
	{
		return Rect2D{};
	}

	Rect2D Rect2D::Filled(Color4I color) noexcept
	{
		Rect2D ret{};
		ret._fillColor = color;
		ret._outlineWidth = 0;
		return ret;
	}

	Rect2D Rect2D::Outlined(Color4I outlineColor, uint32 width, Color4I fillColor) noexcept
	{
		Rect2D ret{};
		ret._outlineColor = outlineColor;
		ret._outlineWidth = width;
		ret._fillColor = fillColor;
		return ret;
	}

	// Rect2D
	Rect2D& Rect2D::OutlineColor(Color4I color)& noexcept
	{
		_outlineColor = color;
		return *this;
	}
	Rect2D&& Rect2D::OutlineColor(Color4I color)&& noexcept
	{
		_outlineColor = color;
		return std::move(*this);
	}

	Rect2D& Rect2D::OutlineWidth(uint32 width)& noexcept
	{
		_outlineWidth = width;
		return *this;
	}

	Rect2D&& Rect2D::OutlineWidth(uint32 width)&& noexcept
	{
		_outlineWidth = width;
		return std::move(*this);
	}

	Rect2D& Rect2D::Fill(Color4I color)& noexcept
	{
		_fillColor = color;
		return *this;
	}
	Rect2D&& Rect2D::Fill(Color4I color)&& noexcept
	{
		_fillColor = color;
		return std::move(*this);
	}

	void Rect2D::Update(RenderSpec::Update::Rect2D&& rect)
	{
		if (rect._fillColor)
			_fillColor = *rect._fillColor;

		if (rect._outlineColor)
			_outlineColor = *rect._outlineColor;

		if (rect._outlineWidth)
			_outlineWidth = *rect._outlineWidth;
	}

	// Ellipse2D
	Ellipse2D Ellipse2D::Create() noexcept
	{
		return Ellipse2D{};
	}

	Ellipse2D Ellipse2D::Filled(Color4I fillColor) noexcept
	{
		Ellipse2D ret{};
		ret._fillColor = fillColor;
		return ret;
	}

	Ellipse2D Ellipse2D::Outlined(Color4I outlineColor, uint32 outlineWidth, Color4I fillColor) noexcept
	{
		Ellipse2D ret{};
		ret._outlineColor = outlineColor;
		ret._outlineWidth = outlineWidth;
		ret._fillColor = fillColor;
		return ret;
	}

	Ellipse2D& Ellipse2D::OutlineColor(Color4I color) & noexcept
	{
		_outlineColor = color;
		return *this;
	}

	Ellipse2D&& Ellipse2D::OutlineColor(Color4I color) && noexcept
	{
		_outlineColor = color;
		return std::move(*this);
	}

	Ellipse2D& Ellipse2D::OutlineWidth(uint32 width) & noexcept
	{
		_outlineWidth = width;
		return *this;
	}

	Ellipse2D&& Ellipse2D::OutlineWidth(uint32 width) && noexcept
	{
		_outlineWidth = width;
		return std::move(*this);
	}

	Ellipse2D& Ellipse2D::Fill(Color4I color) & noexcept
	{
		_fillColor = color;
		return *this;
	}

	Ellipse2D&& Ellipse2D::Fill(Color4I color) && noexcept
	{
		_fillColor = color;
		return std::move(*this);
	}

	void Ellipse2D::Update(RenderSpec::Update::Ellipse2D&& ellipse)
	{
		if (ellipse._fillColor)
			_fillColor = *ellipse._fillColor;

		if (ellipse._outlineColor)
			_outlineColor = *ellipse._outlineColor;

		if (ellipse._outlineWidth)
			_outlineWidth = *ellipse._outlineWidth;
	}

	Text2D Text2D::Create() noexcept
	{
		return Text2D{};
	}

	Text2D& Text2D::Handle(ResourceHandle handle) & noexcept
	{
		_fontHandle = handle;
		return *this;
	}
	Text2D&& Text2D::Handle(ResourceHandle handle) && noexcept
	{
		_fontHandle = handle;
		return std::move(*this);
	}

	// Text2D
	Text2D& Text2D::Label(std::wstring_view label)& noexcept
	{
		_label = label;
		return *this;
	}

	Text2D&& Text2D::Label(std::wstring_view label)&& noexcept
	{
		_label = label;
		return std::move(*this);
	}

	Text2D& Text2D::FontSize(int fontSize) & noexcept
	{
		_fontSize = fontSize;
		return *this;
	}

	Text2D&& Text2D::FontSize(int fontSize) && noexcept
	{
		_fontSize = fontSize;
		return std::move(*this);
	}

	Text2D& Text2D::Color(Color4I color)& noexcept
	{
		_textColor = color;
		return *this;
	}

	Text2D&& Text2D::Color(Color4I color)&& noexcept
	{
		_textColor = color;
		return std::move(*this);
	}

	void Text2D::Update(RenderSpec::Update::Text2D&& text)
	{
		if (text._label)
			_label = std::move(*text._label);

		if (text._fontHandle)
			_fontHandle = *text._fontHandle;

		if (text._fontSize)
			_fontSize = *text._fontSize;

		if (text._textColor)
			_textColor = *text._textColor;
	}


	Sprite2D Sprite2D::Create() noexcept
	{
		return Sprite2D{};
	}

	Sprite2D& Sprite2D::Handle(ResourceHandle handle) & noexcept
	{
		_spriteHandle = handle;
		return *this;
	}
	Sprite2D&& Sprite2D::Handle(ResourceHandle handle) && noexcept
	{
		_spriteHandle = handle;
		return std::move(*this);
	}
	/*Sprite2D& Sprite2D::SetPolicy(BitmapPolicy policy) & noexcept
	{
		_policy = policy;
		return *this;
	}
	Sprite2D&& Sprite2D::SetPolicy(BitmapPolicy policy) && noexcept
	{
		_policy = policy;
		return std::move(*this);
	}*/

	Sprite2D& Sprite2D::SourceRect(Rect2<int> rect) & noexcept
	{
		_srcRect = std::move(rect);
		return *this;
	}

	Sprite2D&& Sprite2D::SourceRect(Rect2<int> rect) && noexcept
	{
		_srcRect = std::move(rect);
		return std::move(*this);
	}


	Sprite2D& Sprite2D::SetAnchor(BitmapAnchor anchor) & noexcept
	{
		_anchor = anchor;
		return *this;
	}
	Sprite2D&& Sprite2D::SetAnchor(BitmapAnchor anchor) && noexcept
	{
		_anchor = anchor;
		return std::move(*this);
	}

	Sprite2D& Sprite2D::FlipX(bool flip) & noexcept
	{
		_flipX = flip;
		return *this;
	}
	Sprite2D&& Sprite2D::FlipX(bool flip) && noexcept
	{
		_flipX = flip;
		return std::move(*this);
	}
	Sprite2D& Sprite2D::FlipY(bool flip) & noexcept
	{
		_flipY = flip;
		return *this;
	}
	Sprite2D&& Sprite2D::FlipY(bool flip) && noexcept
	{
		_flipY = flip;
		return std::move(*this);
	}
	void Sprite2D::Update(RenderSpec::Update::Sprite2D&& sprite)
	{
		if (sprite._spriteHandle)
			_spriteHandle = *sprite._spriteHandle;

		/*if (sprite._policy)
			_policy = *sprite._policy;*/

		if (sprite._anchor)
			_anchor = *sprite._anchor;

		if (sprite._srcRect)
			_srcRect = *sprite._srcRect;

		if (sprite._flipX)
			_flipX = *sprite._flipX;

		if (sprite._flipY)
			_flipY = *sprite._flipY;
	}
}
