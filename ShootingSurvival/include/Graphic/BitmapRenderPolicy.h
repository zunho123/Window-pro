#pragma once
//enum class BitmapPolicy
//{
//	// Draw the bitmap at its original size.
//	// The bitmap is aligned inside the destination rectangle using BitmapAnchor.
//	Default,
//
//	// Stretch the bitmap to fill the destination rectangle.
//	// The original aspect ratio is not preserved.
//	Stretch,
//
//	// Scale the bitmap to fit inside the destination rectangle.
//	// The original aspect ratio is preserved.
//	Fit,
//
//	// Scale the bitmap to cover the destination rectangle.
//	// The original aspect ratio is preserved, but some parts may be clipped.
//	Fill,
//
//	// Repeat the bitmap to fill the destination rectangle.
//	Tile,
//
//	// Repeat using a fixed tile count.
//	// Each tile is scaled so the tiles exactly fill the destination rectangle.
//	// No clipping occurs.
//	TileFit
//};

enum class BitmapAnchor
{
	TopLeft,
	TopCenter,
	TopRight,
	CenterLeft,
	Center,
	CenterRight,
	BottomLeft,
	BottomCenter,
	BottomRight
};

enum class BitmapAlphaMode
{
	NoAlphaChannel,
	Opaque,
	Alpha
};