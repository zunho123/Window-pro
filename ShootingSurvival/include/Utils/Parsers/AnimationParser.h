#pragma once
#include <vector>
#include "Parser.h"
#include "Resource/ResourceTypes.h"

struct ParsedAnimation
{
	struct Clip
	{
		std::wstring key;
		Resource::Animation animation;
	};
	std::vector<Clip> clips{};
};
template<>
class Parser<ParseType::Animation>
{
	enum class ParseMode
	{
		None,
		FrameTime,
		FrameRect,
		PivotOverride,
	};
	struct PivotOverride
	{
		size_t idx{};
		Vector2<int> value{};
	};
	struct ParseState
	{
		ParseMode mode{ ParseMode::None };
		std::optional<size_t> currentClipIdx;
		Rect2<int> baseFrameRect{};
		std::optional<Vector2<int>> basePivot{};
		std::vector<PivotOverride> pivotOverrides{};
		uint32 framesPerRow{};
	};
public:
	static ParsedAnimation Parse(Bytes&& bytes)
	{
		ParsedAnimation ret{};
		ParseState state{};
		std::string parsedString = ParserUtil::Convert::ByteToString(std::move(bytes));

		size_t lineIdx{ 0 };
		size_t textSize{ parsedString.size() };

		while (lineIdx < textSize)
		{
			size_t newlineIdx = parsedString.find('\n', lineIdx);
			std::string_view line;
			if (newlineIdx == std::string::npos)
			{
				line = std::string_view{ parsedString }.substr(lineIdx);
				lineIdx = textSize;
			}
			else
			{
				line = std::string_view{ parsedString }.substr(lineIdx, newlineIdx - lineIdx);
				lineIdx = newlineIdx + 1;
			}

			line = ParserUtil::Line::CleanLine(line);
			if (line.empty())
				continue;
			ParseLine(line, ret, state);
		}

		if(state.currentClipIdx)
		NormalizeClip(ret.clips[*state.currentClipIdx].animation, state);
		return ret;
	}

	static void ParseLine(
		std::string_view line,
		ParsedAnimation& animation,
		ParseState& state
	)
	{
		if (ParseMarker(line, animation, state))
			return;

		if (!state.currentClipIdx)
			return;

		auto& currentClip = animation.clips[*state.currentClipIdx].animation;

		if (state.mode == ParseMode::FrameRect)
		{
			if (TryParseFrameRect(line, currentClip, state))
				return;
			state.mode = ParseMode::None;
		}
		if (state.mode == ParseMode::FrameTime)
		{
			if (TryParseFrameTime(line, currentClip, state))
				return;
			state.mode = ParseMode::None;
		}
		if (state.mode == ParseMode::PivotOverride)
		{
			if (TryParsePivotOverride(line, state))
				return;
			state.mode = ParseMode::None;
		}

		auto keyValView = ParserUtil::Line::SplitKeyValue(line);
		if (!keyValView.valid)
		{
			return;
		}

		if (state.mode == ParseMode::None)
		{

			const auto key = keyValView.key;
			const auto val = keyValView.val;

			ParseKeyVal(key, val, currentClip, state);
		}
	}

	static bool ParseMarker(
		std::string_view line,
		ParsedAnimation& animation,
		ParseState& state
	)
	{
		if (line.front() == '@')
		{
			line.remove_prefix(1);
			if (line.empty())
				return true;

			if (state.currentClipIdx)
			{
				NormalizeClip(animation.clips[*state.currentClipIdx].animation, state);
			}

			ParseState newState{};
			newState.currentClipIdx = animation.clips.size();
			state = std::move(newState);

			animation.clips.emplace_back(ParserUtil::Convert::Utf8ToWide(line),
				Resource::Animation{});

			return true;
		}
		return false;
	}

	static void ParseKeyVal(
		std::string_view key,
		std::string_view val,
		Resource::Animation& currentClip,
		ParseState& state
	)
	{
		if (key == "source")
		{
			currentClip.bitmapKey = ParserUtil::Convert::Utf8ToWide(val);
		}
		else if (key == "start")
		{
			auto parsedStartFrame = ParserUtil::Value::Parse<uint32>(val);
			if (!parsedStartFrame)
			{
				// Value Parse Error
				return;
			}
			currentClip.startFrame = *parsedStartFrame;
		}

		// Maybe we need 3d Coordinates Later...
		else if (key == "baseFrameRect")
		{
			auto parsedBaseFrameRect = ParserUtil::Value::ParseTuple<int, 4>(val);
			if (!parsedBaseFrameRect)
			{
				return;
			}

			auto baseFrameRect = *parsedBaseFrameRect;
			Vector2<int> v0{ baseFrameRect[0], baseFrameRect[1] };
			Vector2<int> v1{ baseFrameRect[2], baseFrameRect[3] };

			state.baseFrameRect = Rect2<int>{ v0,v1 };
		}
		else if (key == "endFrame")
		{
			auto parsedEndFrame = ParserUtil::Value::Parse<uint32>(val);
			if (!parsedEndFrame)
			{
				return;
			}
			currentClip.endFrame = *parsedEndFrame;
		}
		else if (key == "framesPerRow")
		{
			auto parsedColumns = ParserUtil::Value::Parse<uint32>(val);
			if (!parsedColumns)
			{
				return;
			}
			state.framesPerRow = *parsedColumns;
		}
		else if (key == "frameTime")
		{
			state.mode = ParseMode::FrameTime;

			if (val.empty())
			{
				return;
			}

			auto parsedFrameTime = ParserUtil::Value::Parse<float>(val);
			if (!parsedFrameTime)
			{
				state.mode = ParseMode::None;
				return;
			}
			auto frameTime = *parsedFrameTime;
			currentClip.frameTimes.push_back(frameTime);
		}
		else if (key == "frameRects")
		{
			if (val == "auto")
			{
				// Calculate Frame Rects...
				if (state.framesPerRow == 0)
				{
					state.mode = ParseMode::None;
					return;
				}

				const size_t start = currentClip.startFrame;
				const size_t end = currentClip.endFrame;
				if (end < start)
				{
					state.mode = ParseMode::None;
					return;
				}

				size_t frameCount = end - start + 1;

				const int width = state.baseFrameRect.width();
				const int height = state.baseFrameRect.height();

				if (width <= 0 || height <= 0)
				{
					state.mode = ParseMode::None;
					return;
				}

				currentClip.frameRects.clear();
				currentClip.frameRects.reserve(frameCount);

				for (size_t i = 0; i < frameCount; ++i)
				{
					const size_t frameIdx = start + i;

					const size_t row = frameIdx / state.framesPerRow;
					const size_t col = frameIdx % state.framesPerRow;

					const int left = state.baseFrameRect.min.x
						+ static_cast<int>(col) * width;
					const int top = state.baseFrameRect.min.y
						+ static_cast<int>(row) * height;

					Vector2<int> u{left, top};
					Vector2<int> v{left + width, top + height};
					currentClip.frameRects.emplace_back(u, v);
				}
				state.mode = ParseMode::None;
				return;
			}

			state.mode = ParseMode::FrameRect;

			if (val.empty())
			{
				return;
			}

			auto parsedFrameRect = ParserUtil::Value::ParseTuple<int, 4>(val);
			if (!parsedFrameRect)
			{
				state.mode = ParseMode::None;
				return;
			}

			auto frameRect = *parsedFrameRect;
			Vector2<int> v0{ frameRect[0], frameRect[1] };
			Vector2<int> v1{ frameRect[2], frameRect[3] };

			currentClip.frameRects.push_back(Rect2<int>{ v0, v1 });
		}
		else if (key == "loop.start")
		{
			auto parsedLoopStart = ParserUtil::Value::Parse<uint32>(val);
			if (!parsedLoopStart)
				return;

			currentClip.loopStart = *parsedLoopStart;
		}
		else if (key == "loop.end")
		{
			auto parsedLoopEnd = ParserUtil::Value::Parse<uint32>(val);
			if (!parsedLoopEnd)
				return;

			currentClip.loopEnd = *parsedLoopEnd;
			currentClip.hasExplicitLoopEnd = true;
		}
		else if (key == "pivot")
		{
			auto parsedPivot = ParserUtil::Value::ParseTuple<int, 2>(val);
			if (!parsedPivot)
			{
				assert(false && "failed to parse tuple");
				return;
			}

			state.basePivot = *parsedPivot;
		}
		else if (key == "pivotOverrides")
		{
			state.mode = ParseMode::PivotOverride;

			if (val.empty())
			{
				return;
			}

			auto parsedPivotOverride = ParserUtil::Line::SplitIndexValue(val);
			auto parsedOverrideValue = ParserUtil::Value::ParseTuple<int, 2>(parsedPivotOverride.val);
			if (!parsedPivotOverride.valid || !parsedOverrideValue)
			{
				state.mode = ParseMode::None;
				return;
			}

			PivotOverride pivotOverride{ parsedPivotOverride.idx,
			Vector2<int>{*parsedOverrideValue} };

			state.pivotOverrides.push_back(pivotOverride);
		}
	}

	static bool TryParseFrameTime(
		std::string_view line,
		Resource::Animation& currentClip,
		ParseState& state
	)
	{
		auto parsedFrameTime = ParserUtil::Value::Parse<float>(line);
		if (!parsedFrameTime)
		{
			return false;
		}
		auto frameTime = *parsedFrameTime;
		currentClip.frameTimes.push_back(frameTime);
		return true;
	}

	static bool TryParseFrameRect(
		std::string_view line,
		Resource::Animation& currentClip,
		ParseState& state
	)
	{
		auto parsedFrameRect = ParserUtil::Value::ParseTuple<int, 4>(line);
		if (!parsedFrameRect)
		{
			return false;
		}
		auto frameRect = *parsedFrameRect;
		Vector2<int> v0{ frameRect[0], frameRect[1] };
		Vector2<int> v1{ frameRect[2], frameRect[3] };
		currentClip.frameRects.push_back(Rect2<int>{v0, v1});
		return true;
	}

	static bool TryParsePivotOverride(
		std::string_view line,
		ParseState& state
	)
	{
		auto parsedPivotOverride = ParserUtil::Line::SplitIndexValue(line);
		if (!parsedPivotOverride.valid)
		{
			return false;
		}

		for (const auto& pivot : state.pivotOverrides)
		{
			// Duplicated Index
			if (pivot.idx == parsedPivotOverride.idx)
				return true;
		}

		auto parsedOverrideValue = ParserUtil::Value::ParseTuple<int, 2>(parsedPivotOverride.val);
		if (!parsedOverrideValue)
			return false;
		PivotOverride pivotOverride{ parsedPivotOverride.idx,
		Vector2<int>{*parsedOverrideValue} };

		AddOrReplacePivotOverride(state, pivotOverride);
		return true;
	}

	static void NormalizeClip(Resource::Animation& clip,
		ParseState& state)
	{
		const size_t frameCount = clip.frameRects.size();
		if (frameCount == 0)
			return;

		constexpr float defaultDeltaTime = 0.16f;

		if (clip.frameTimes.empty())
		{
			clip.frameTimes.assign(frameCount, defaultDeltaTime);
		}
		else if (clip.frameTimes.size() < frameCount)
		{
			const float last = clip.frameTimes.back();
			clip.frameTimes.resize(frameCount, last);
		}
		else if (clip.frameTimes.size() > frameCount)
		{
			clip.frameTimes.resize(frameCount);
		}

		const uint32 lastFrame = static_cast<uint32>(frameCount - 1);

		if (clip.loopStart > lastFrame)
			clip.loopStart = 0;

		if (!clip.hasExplicitLoopEnd)
		{
			clip.loopEnd = lastFrame;
		}
		else if (clip.loopEnd > lastFrame)
		{
			clip.loopEnd = lastFrame;
		}

		if (clip.loopEnd < clip.loopStart)
		{
			clip.loopEnd = lastFrame;
		}

		clip.pivots.clear();
		clip.pivots.reserve(frameCount);

		for (size_t i = 0; i < frameCount; ++i)
		{
			Vector2<int> pivot{};
			if (state.basePivot)
			{
				pivot = *state.basePivot;
			}
			else
			{
				const auto& rect = clip.frameRects[i];
				pivot = Vector2<int>{
					rect.width() / 2,
					rect.height() / 2
				};
			}

			clip.pivots.push_back(pivot);
		}

		for (auto& pivotOverride : state.pivotOverrides)
		{
			if (pivotOverride.idx >= frameCount)
				continue;

			clip.pivots[pivotOverride.idx] = pivotOverride.value;
		}
	}

	static void AddOrReplacePivotOverride(
		ParseState& state,
		const PivotOverride& pivot
	)
	{
		for (auto& overridePivot : state.pivotOverrides)
		{
			if (overridePivot.idx == pivot.idx)
			{
				overridePivot.value = pivot.value;
				return;
			}
		}

		state.pivotOverrides.push_back(pivot);
	}
};


using AnimationParser = Parser<ParseType::Animation>;