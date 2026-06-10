#pragma once

#include "Resource/ResourceTypes.h"

class ResourceLoader : public IEngineModule
{
private:
	Microsoft::WRL::ComPtr<IWICImagingFactory> _wicFactory;
	FMOD::System* _fmodSound;

	// Resource Handle Registry
	struct PendingResourceLoads
	{
		std::wstring key{};
		Resource::Type type{ Resource::Type::None };
		EventSubscriber root{ EventSubscriber::None };
	};

	std::unordered_map<uint64, PendingResourceLoads> _pendingLoads;
public:
	ResourceLoader();
	~ResourceLoader();

	void Init(FMOD::System*);

public:
	virtual void OnEvent(Event&) override;

private:
	void ResourceLoadRequest(const Event&);
	void FileReadResponse(Event&);
	void ResourceLoadFail(
		uint64 requestID,
		std::wstring_view key,
		EventSubscriber root
	);

	void ResourceLoadSuccess(
		uint64 requestID,
		std::wstring_view key,
		Resource::Payload&&, 
		EventSubscriber root
	);

	void ResourceBatchLoadSuccess(
		uint64 requestID,
		std::wstring_view key,
		Resource::Payload&&,
		EventSubscriber root,
		bool hasMoreInBatch
	);

	bool LoadBitmapResource(
		uint64 requestID,
		std::wstring_view key,
		std::wstring_view path,
		EventSubscriber root
	);

	bool LoadSoundResource(
		uint64 requestID,
		std::wstring_view key,
		std::wstring_view path,
		EventSubscriber root
	);
	
	bool LoadAnimationResource(
		uint64 requestID,
		std::wstring_view key,
		std::wstring_view path,
		EventSubscriber root
	);

	bool LoadFontResource(
		uint64 requestID,
		std::wstring_view key,
		std::wstring_view path,
		EventSubscriber root
	);

	void RequestFileRead(
		uint64 requestID,
		std::wstring_view key,
		std::wstring_view path,
		EventSubscriber root
	);
};

