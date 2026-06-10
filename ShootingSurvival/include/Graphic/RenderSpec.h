#pragma once
#include "Color.h"
#include "BitmapRenderPolicy.h"

namespace RenderSpec::Update
{
	struct Segment2D;
	struct Rect2D;
	struct Ellipse2D;
	struct Text2D;
	struct Sprite2D;
}
namespace RenderSpec
{
	struct Segment2D
	{
		// Segment Uses world coordinate if it has transform component
		// and is placed in the world space.
		// e.g)
		// Segment2D
		// Transform.pos : 600, 300
		// (Transform.size is ignored at this moment.)
		// start : 100,30
		// end : 200,10
		// Actual Render Pos
		// From 700, 330
		// To 800, 310
		Vector2<float> _start{};
		Vector2<float> _end{};

		Color4I _color{ Colors::Black4I };
		uint32	_width{ 1 };
	public:
		static Segment2D Create() noexcept;

		Segment2D&		StartPos(Vector2<float> start) & noexcept;
		Segment2D&&		StartPos(Vector2<float> start) && noexcept;

		Segment2D&		EndPos(Vector2<float> end)& noexcept;
		Segment2D&&		EndPos(Vector2<float> end)&& noexcept;

		Segment2D&		Color(Color4I color)& noexcept;
		Segment2D&&		Color(Color4I color)&& noexcept;

		Segment2D&		Width(uint32 width)& noexcept;
		Segment2D&&		Width(uint32 width)&& noexcept;

		void Update(RenderSpec::Update::Segment2D&& segment);
	};

	struct Rect2D
	{
		Color4I	_outlineColor{ Colors::Transparent4I };
		uint32	_outlineWidth{ 1 };
		Color4I _fillColor{};
	public:
		static Rect2D Create() noexcept;
		static Rect2D Filled(Color4I) noexcept;
		static Rect2D Outlined(Color4I, uint32, Color4I = Colors::Transparent4I) noexcept;

		Rect2D& OutlineColor(Color4I color)& noexcept;
		Rect2D&& OutlineColor(Color4I color)&& noexcept;

		Rect2D& OutlineWidth(uint32 width)& noexcept;
		Rect2D&& OutlineWidth(uint32 width)&& noexcept;

		Rect2D& Fill(Color4I color)& noexcept;
		Rect2D&& Fill(Color4I color)&& noexcept;

		void Update(RenderSpec::Update::Rect2D&& rect);
	};

	struct Ellipse2D
	{
		Color4I	_outlineColor{ Colors::Transparent4I };
		uint32 _outlineWidth{ 1 };
		Color4I _fillColor{};
	public:
		static Ellipse2D Create() noexcept;
		static Ellipse2D Filled(Color4I) noexcept;
		static Ellipse2D Outlined(Color4I, uint32, Color4I = Colors::Transparent4I) noexcept;

		Ellipse2D& OutlineColor(Color4I color) & noexcept;
		Ellipse2D&& OutlineColor(Color4I color) && noexcept;

		Ellipse2D& OutlineWidth(uint32 width) & noexcept;
		Ellipse2D&& OutlineWidth(uint32 width) && noexcept;

		Ellipse2D& Fill(Color4I color) & noexcept;
		Ellipse2D&& Fill(Color4I color) && noexcept;

		void Update(RenderSpec::Update::Ellipse2D&& ellipse);
	};

	struct Text2D
	{
		ResourceHandle _fontHandle{};

		std::wstring	_label{};
		int				_fontSize{};
		Color4I			_textColor{ Colors::Black4I };
	public:
		static Text2D Create() noexcept;

		Text2D& Handle(ResourceHandle handle) & noexcept;
		Text2D&& Handle(ResourceHandle handle) && noexcept;

		Text2D& Label(std::wstring_view label)& noexcept;
		Text2D&& Label(std::wstring_view label)&& noexcept;

		Text2D& FontSize(int fontSize) & noexcept;
		Text2D&& FontSize(int fontSize) && noexcept;

		Text2D& Color(Color4I color) & noexcept;
		Text2D&& Color(Color4I color)&& noexcept;

		void Update(RenderSpec::Update::Text2D&& text);
	};

	struct Sprite2D
	{
		ResourceHandle		_spriteHandle{ };
		//BitmapPolicy		_policy{ BitmapPolicy::Default };
		BitmapAnchor		_anchor{ BitmapAnchor::Center };
		
		std::optional<Rect2<int>> _srcRect{ std::nullopt };
		std::optional<Vector2<int>> _pivot{ std::nullopt };

		bool _flipX{ false };
		bool _flipY{ false };
	public:
		static Sprite2D Create() noexcept;
		Sprite2D& Handle(ResourceHandle handle)& noexcept;
		Sprite2D&& Handle(ResourceHandle handle)&& noexcept;

		//Sprite2D& SetPolicy(BitmapPolicy policy) & noexcept;
		//Sprite2D&& SetPolicy(BitmapPolicy policy) && noexcept;

		Sprite2D& SourceRect(Rect2<int> rect)& noexcept;
		Sprite2D&& SourceRect(Rect2<int> rect)&& noexcept;

		Sprite2D& SetAnchor(BitmapAnchor anchor) & noexcept;
		Sprite2D&& SetAnchor(BitmapAnchor anchor) && noexcept;

		Sprite2D& FlipX(bool flip) & noexcept;
		Sprite2D&& FlipX(bool flip) && noexcept;

		Sprite2D& FlipY(bool flip) & noexcept;
		Sprite2D&& FlipY(bool flip) && noexcept;

		void Update(RenderSpec::Update::Sprite2D&& sprite);
	};

	using Payload = std::variant<std::monostate,
		Segment2D,
		Rect2D,
		Ellipse2D,
		Text2D,
		Sprite2D
	>;
}

namespace RenderSpec::Update
{
	struct Segment2D
	{
		using Type = RenderSpec::Segment2D;

		std::optional<Vector2<float>> _start{};
		std::optional<Vector2<float>> _end{};

		std::optional<Color4I> _color{};
		std::optional<uint32>	_width{};
	};
	struct Rect2D
	{
		using Type = RenderSpec::Rect2D;

		std::optional<Color4I>	_outlineColor{};
		std::optional<uint32> _outlineWidth{};
		std::optional<Color4I> _fillColor{};
	};
	struct Ellipse2D
	{
		using Type = RenderSpec::Ellipse2D;

		std::optional<Color4I>	_outlineColor{};
		std::optional<uint32> _outlineWidth{};
		std::optional<Color4I> _fillColor{};
	};
	struct Text2D
	{
		using Type = RenderSpec::Text2D;

		std::optional<ResourceHandle> _fontHandle{};

		std::optional<std::wstring> _label{};
		std::optional<int> _fontSize{};
		std::optional<Color4I> _textColor{};
	};
	struct Sprite2D
	{
		using Type = RenderSpec::Sprite2D;

		std::optional<ResourceHandle> _spriteHandle{};
		//std::optional<BitmapPolicy> _policy{};
		std::optional<BitmapAnchor> _anchor{};
		std::optional<Rect2<int>> _srcRect{};

		std::optional<bool> _flipX{};
		std::optional<bool> _flipY{};
	};

	using Payload = std::variant<
		Update::Segment2D,
		Update::Rect2D,
		Update::Ellipse2D,
		Update::Text2D,
		Update::Sprite2D
	>;
}