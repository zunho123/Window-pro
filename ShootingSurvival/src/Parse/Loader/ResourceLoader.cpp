#include "pch.h"
#include "Core/Event/EventID.h"
#include "IEngineModule.h"

#include "Utils/Parsers/AnimationParser.h"

#include "Core/Event/EventDataImpl/LoadEventData.h"
#include "Core/Event/EventDataImpl/ResourceEventData.h"
#include "Core/Event/EventDataImpl/FileEventData.h"

#include "Resource/ResourceTypes.h"
#include "Parse/Loader/ResourceLoader.h"

ResourceLoader::ResourceLoader()
	: 
	IEngineModule(),
	_wicFactory{},
	_fmodSound{}
{
}

ResourceLoader::~ResourceLoader()
{
}

void ResourceLoader::Init(FMOD::System* system)
{
	HRESULT hr;
	hr = CoCreateInstance(
		CLSID_WICImagingFactory,
		nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&_wicFactory));

	if (FAILED(hr))
	{
		// throw an error
		DWORD error = GetLastError();
		return;
	}

	if (!system)
	{
		return;
	}
	_fmodSound = system;
}

void ResourceLoader::OnEvent(Event& event)
{
	auto action = event.action();
	switch (event.code())
	{
		case EventCode::Load:
		{
			if (action == EventAction::Request)
			{
				ResourceLoadRequest(event);
			}
			break;
		}
		case EventCode::FileRead:
		{
			if (action == EventAction::Response)
			{
				FileReadResponse(event);
			}
			break;
		}
	}

}

void ResourceLoader::ResourceLoadRequest(const Event& event)
{
	auto* request = event.FetchDesiredData<
		LoadEventData,
		EventData::LoadEventRequest>();

	if (!request)
	{
		// Throw an error
		assert(false && "Failed to Request Resource");
		return;
	}
	auto root = request->root;
	auto resourceType = std::get_if<Resource::Type>(&request->type);
	if (!resourceType)
	{
		ResourceLoadFail(request->requestID, request->key, root);
		return;
	}
	bool loadResult;
	switch (*resourceType)
	{
	case Resource::Type::Bitmap:
	{
		loadResult = LoadBitmapResource(
			request->requestID,
			request->key,
			request->path, 
			root
		);
		break;
	}
	case Resource::Type::Sound:
	{
		loadResult = LoadSoundResource(
			request->requestID,
			request->key,
			request->path,
			root
		);
		break;
	}
	case Resource::Type::Animation:
	{
		loadResult = LoadAnimationResource(
			request->requestID,
			request->key,
			request->path,
			root
		);
		break;
	}
	case Resource::Type::Font:
	{
		loadResult = LoadFontResource(
			request->requestID,
			request->key,
			request->path,
			root
		);
		break;
	}
	default:
	{
		// Undefined Resource Fallback
		ResourceLoadFail(request->requestID, request->key, root);
		return;
	}
	}

	if (!loadResult)
	{
		ResourceLoadFail(request->requestID, request->key, root);
	}

}

void ResourceLoader::FileReadResponse(Event& event)
{
	auto* responseHandle = event.FetchDesiredData<
		FileEventData, EventData::FileReadResponse>();
	if (!responseHandle)
	{
		// Throw an error
		return;
	}

 auto& response = *responseHandle;

	auto it = _pendingLoads.find(response.requestID);
	if (it == _pendingLoads.end())
	{
		// Throw an error
		assert(false && "failed to find Matching Pending Load!");
		return;
	}

	auto resourceLoad = std::move(it->second);

	if (!response.success)
	{
		ResourceLoadFail(response.requestID, resourceLoad.key, resourceLoad.root);
		_pendingLoads.erase(it);
		return;
	}

	switch (resourceLoad.type)
	{
		case Resource::Type::Animation:
		{
			auto parsedAnimation = AnimationParser::Parse(std::move(response.bytes));
			if (parsedAnimation.clips.empty())
			{
				_pendingLoads.erase(it);
				ResourceLoadFail(response.requestID, resourceLoad.key, resourceLoad.root);
				return;
			}
			size_t animationSize{ parsedAnimation.clips.size() };
			size_t i{0};
			for (;i < animationSize; ++i)
			{
				std::wstring finalKey{resourceLoad.key + L"." + parsedAnimation.clips[i].key};
				const bool hasMoreInBatch{ i + 1 != animationSize };

				ResourceBatchLoadSuccess(response.requestID, finalKey, std::move(parsedAnimation.clips[i].animation),
					resourceLoad.root, hasMoreInBatch);
			}
			break;
		}
		default:
		{
			ResourceLoadFail(response.requestID, resourceLoad.key, resourceLoad.root);
			break;
		}
	}
	_pendingLoads.erase(it);
}

void ResourceLoader::ResourceLoadFail(
	uint64 requestID,
	std::wstring_view key,
	EventSubscriber root
)
{
	PublishSystemEvent(
		Event::Create()
		.Subscribers(root)
		.Action(EventAction::Notify)
		.Code(EventCode::Load)
		.Data(LoadEventData
			{
				EventData::LoadEventNotify
				{
					std::wstring{key},
					std::monostate{},
					LoadResult::Fail,
					false,
					requestID
				}
			}
		)
		.Issue(EventSubscriber::ResourceLoader)
	);
}

void ResourceLoader::ResourceLoadSuccess(
	uint64 requestID,
	std::wstring_view key,
	Resource::Payload&& payload,
	EventSubscriber root
)
{
	PublishSystemEvent(
		Event::Create()
		.Subscribers(EventSubscriber::ResourceStorage)
		.Action(EventAction::Response)
		.Code(EventCode::Load)
		.Data(LoadEventData
			{
				EventData::LoadEventResponse
				{
					std::wstring{key},
					std::move(payload),
					LoadResult::Ok,
					root,
					false,
					requestID
				}
			}
		)
		.Issue(EventSubscriber::ResourceLoader)
	);
}

void ResourceLoader::ResourceBatchLoadSuccess(
	uint64 requestID,
	std::wstring_view key, 
	Resource::Payload&& payload, 
	EventSubscriber root, 
	bool hasMoreInBatch)
{
	PublishSystemEvent(
		Event::Create()
		.Subscribers(EventSubscriber::ResourceStorage)
		.Action(EventAction::Response)
		.Code(EventCode::Load)
		.Data(LoadEventData
			{
				EventData::LoadEventResponse
				{
					std::wstring{key},
					std::move(payload),
					LoadResult::Ok,
					root,
					hasMoreInBatch,
					requestID
				}
			}
		)
		.Issue(EventSubscriber::ResourceLoader)
	);
}

bool ResourceLoader::LoadBitmapResource(
	uint64 requestID,
	std::wstring_view key, 
	std::wstring_view path,
	EventSubscriber root
)
{
	HRESULT hr;

	Microsoft::WRL::ComPtr<IWICBitmapFrameDecode> decodedFrame;
	Microsoft::WRL::ComPtr<IWICBitmapDecoder> decoder;

	std::wstring pathStr{ path };
	hr = _wicFactory->CreateDecoderFromFilename(
		pathStr.c_str(),
		NULL,
		GENERIC_READ,
		WICDecodeMetadataCacheOnDemand,
		&decoder
	);

	if (FAILED(hr))
	{
		// Fallback
		return false;
	}

	hr = decoder->GetFrame(0, &decodedFrame);
	if (FAILED(hr))
	{
		// Fallback
		return false;
	}

	// Convert IWICBitmapFrameDecode into HBITMAP
	// Source : How do I convert a WIC bitmap back to a GDI HBITMAP?, 
	// The Old New Thing (May 28th, 2025)
	// by Raymond Chen
	// https://devblogs.microsoft.com/oldnewthing/20250528-00/?p=111225
	
	Microsoft::WRL::ComPtr<IWICBitmapSource> convertedSource;
	hr = WICConvertBitmapSource(GUID_WICPixelFormat32bppPBGRA,
		decodedFrame.Get(), &convertedSource);

	if (FAILED(hr))
	{
		return false;
	}
	UINT width, height;
	hr = convertedSource->GetSize(&width, &height);
	if (FAILED(hr) || width == 0 || height == 0)
	{
		return false;
	}

	// make sure the size won't create integer overflow
	if (width > (MAXDWORD / 4 / height))
	{
		return false;
	}

	BITMAPINFO bi{};
	bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bi.bmiHeader.biWidth = width;
	bi.bmiHeader.biHeight = -static_cast<LONG>(height);
	bi.bmiHeader.biPlanes = 1;
	bi.bmiHeader.biBitCount = 32;
	bi.bmiHeader.biCompression = BI_RGB;
	bi.bmiHeader.biSizeImage = width * height * 4;

	void* bits{ nullptr };
	HBITMAP result = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS,
		&bits, nullptr, 0);

	if (!result || !bits)
	{
		if (result)
			DeleteObject(result);
		return false;
	}
	hr = convertedSource->CopyPixels(
		nullptr,
		width * 4,
		bi.bmiHeader.biSizeImage,
		reinterpret_cast<BYTE*>(bits));

	if (FAILED(hr))
	{
		DeleteObject(result);
		return false;
	}

	size_t availableChunks = width / 8;
	const auto* pixels = reinterpret_cast<uint32*>(bits);
	__m256i alphaMask = _mm256_set1_epi32(0xFF000000u);
	auto alphaCheck = [&](void) ->BitmapAlphaMode
	{

		for (size_t y = 0; y < height; ++y)
		{
			const uint32* row = pixels + (width * y);
			for (size_t x = 0; x < availableChunks; ++x)
			{
				__m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(row + x * 8));
				__m256i alpha = _mm256_and_si256(v, alphaMask);
				__m256i cmp = _mm256_cmpeq_epi32(alpha, alphaMask);

				if (_mm256_movemask_epi8(cmp) != -1)
				{
					return BitmapAlphaMode::Alpha;
				}
			}
			// deal with remains

			for (size_t i = availableChunks * 8; i < width; ++i)
			{
				if ((row[i] & 0xFF000000u) != 0xFF000000u)
				{
					return BitmapAlphaMode::Alpha;
				}
			}
		}
		return BitmapAlphaMode::Opaque;
	};

	BitmapAlphaMode alphaMode{ alphaCheck() };
	ResourceLoadSuccess(requestID, key, Resource::Bitmap{ result, width, height, alphaMode},root);
	return true;

}

bool ResourceLoader::LoadSoundResource(
	uint64 requestID,
	std::wstring_view key, 
	std::wstring_view path,
	EventSubscriber from
	)
{
	std::wstring pathStr{ path.begin(), path.end() };

	int size = WideCharToMultiByte(
		CP_UTF8,
		NULL,
		pathStr.c_str(),
		-1,
		NULL,
		0,
		NULL,
		NULL
	);
	std::vector<char> utf8Path(size);
	
	WideCharToMultiByte(
		CP_UTF8,
		0,
		pathStr.c_str(),
		-1,
		utf8Path.data(),
		size,
		NULL,
		NULL
	);

	Resource::Sound sound{};
	FMOD_RESULT loadResult = _fmodSound->createSound(utf8Path.data(), FMOD_DEFAULT | FMOD_LOOP_OFF, 0, &sound.sound);

	if (loadResult != FMOD_OK)
	{
		if (sound.sound)
			sound.sound->release();
		return false;
	}

	ResourceLoadSuccess(requestID, key, std::move(sound),from);
	return true;
}

bool ResourceLoader::LoadAnimationResource(
	uint64 requestID,
	std::wstring_view key, 
	std::wstring_view path,
	EventSubscriber from)
{
	RequestFileRead(requestID, key, path, from);
	return true;
}

bool ResourceLoader::LoadFontResource(
	uint64 requestID,
	std::wstring_view key, 
	std::wstring_view path,
	EventSubscriber from)
{
	std::wstring keyStr{ key };
	std::wstring familyName{ key };
	if (auto dot = familyName.find('.'); dot != std::wstring::npos)
	{
		familyName = familyName.substr(dot + 1);
	}
	std::wstring pathStr{ path };
	bool isPrivate{ false };
	if (keyStr.empty()) return false;
	if(!pathStr.empty())
	{
		if (AddFontResourceExW(pathStr.c_str(), FR_PRIVATE, NULL) == 0)
		{
			return false;
		}
		isPrivate = true;
	}
	HFONT tmpFont = CreateFontW(-18, 0, 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
		FF_DONTCARE | DEFAULT_PITCH, familyName.c_str());
	if (!tmpFont)
	{
		if(isPrivate)
		{
			RemoveFontResourceExW(pathStr.c_str(), FR_PRIVATE, NULL);
		}
		return false;
	}
	HDC tmpDC = CreateCompatibleDC(nullptr);
	if (!tmpDC)
	{
		DeleteObject(tmpFont);
		if(isPrivate)
		{
			RemoveFontResourceExW(pathStr.c_str(), FR_PRIVATE, NULL);
		}
		return false;
	}
	HFONT oldFont = (HFONT)SelectObject(tmpDC, tmpFont);
	if (!oldFont)
	{
		DeleteDC(tmpDC);
		DeleteObject(tmpFont);
		if (isPrivate)
		{
			RemoveFontResourceExW(pathStr.c_str(), FR_PRIVATE, NULL);
		}
		return false;
	}
	wchar_t faceName[LF_FACESIZE]{};
	const int copied = GetTextFaceW(tmpDC, LF_FACESIZE, faceName);
	if (!copied || familyName != faceName)
	{
		SelectObject(tmpDC, oldFont);
		DeleteObject(tmpFont);
		DeleteDC(tmpDC);
		if(isPrivate)
		{
			RemoveFontResourceExW(pathStr.c_str(), FR_PRIVATE, NULL);
		}
		return false;
	}
	
	Resource::Font fontName{ familyName, pathStr ,isPrivate };
	ResourceLoadSuccess(requestID, key, std::move(fontName),from);
	SelectObject(tmpDC, oldFont);
	DeleteObject(tmpFont);
	DeleteDC(tmpDC);
	return true;
}

void ResourceLoader::RequestFileRead
(
	uint64 requestID,
	std::wstring_view key, 
	std::wstring_view path, 
	EventSubscriber root
)
{

	_pendingLoads.emplace(requestID, PendingResourceLoads{
		std::wstring{key},
		Resource::Type::Animation,
		root
		});

	PublishSystemEvent(Event::Create()
		.Subscribers(EventSubscriber::FileMgr)
		.Code(EventCode::FileRead)
		.Action(EventAction::Request)
		.Data(FileEventData{
			EventData::FileReadRequest
			{
				path,
				requestID
			}
			}
		)
		.Issue(EventSubscriber::ResourceLoader)
	);
}
