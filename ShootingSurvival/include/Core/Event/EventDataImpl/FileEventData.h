#pragma once
#include "EventDataBase.h"

namespace EventData
{
	struct FileReadRequest
	{
		// 33 = std::ios_base::binary | std::ios_base::in
		explicit FileReadRequest(std::wstring_view fileName,
			std::ios_base::openmode openMode =
			std::ios_base::binary | std::ios_base::in | std::ios_base::ate)
			:
			fileName{ fileName },
			openMode{ openMode }
		{
		}

		explicit FileReadRequest(std::wstring_view fileName,
			uint64 id,
			std::ios_base::openmode openMode =
			std::ios_base::binary | std::ios_base::in | std::ios_base::ate
		)
			:
			fileName{ fileName },
			requestID{ id },
			openMode{ openMode }
		{
		}
		std::wstring fileName;
		std::ios_base::openmode openMode;

		uint64 requestID{};
	};

	struct FileReadResponse
	{
		explicit FileReadResponse(std::wstring_view fileName,
			const Bytes& bytes, bool success)
			:
			fileName{ fileName },
			bytes{ bytes },
			success{ success }
		{
		}

		explicit FileReadResponse(
			std::wstring_view fileName,
			const Bytes& bytes,
			uint64 id,
			bool success)
			:
			fileName{ fileName },
			bytes{ bytes },
			requestID {id},
			success{ success }
		{
		}
		std::wstring fileName;
		Bytes bytes;
		bool success;

		uint64 requestID{};
	};

	struct FileWriteRequest
	{
		explicit FileWriteRequest(std::wstring_view fileName, const Bytes& bytes,
			std::ios_base::openmode openMode = std::ios_base::out)
			:
			fileName{ fileName },
			bytes{ bytes },
			openMode{ openMode }
		{
		}
		std::wstring fileName;
		Bytes bytes;
		std::ios_base::openmode openMode;
	};

	struct FileWriteResponse
	{
		bool success;
	};
}

using FileEventDataType = std::variant<
	std::monostate,
	EventData::FileReadRequest,
	EventData::FileReadResponse,
	EventData::FileWriteRequest,
	EventData::FileWriteResponse
>;

struct FileEventData : public TypedEventDataBase<
	FileEventData,
	EventDataType::File,
	FileEventDataType
>
{
	using Base = TypedEventDataBase<
		FileEventData,
		EventDataType::File,
		FileEventDataType
	>;

	using Base::Base;
};