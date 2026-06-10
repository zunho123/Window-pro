#include "pch.h"
#include "Core/Event/EventDataImpl/FileEventData.h"
#include "Core/Event/EventDataImpl/LoadEventData.h"
#include "Parse/Loader/ResourceTableLoader.h"
#include "Utils/Parsers/ResourceTableParser.h"

void ResourceTableLoader::OnEvent(Event& event)
{
	auto action = event.action();
	switch (event.code())
	{
	case EventCode::Load:
	{
		if (action == EventAction::Request)
		{
			auto* loadEventData = event.FetchDesiredData<
				LoadEventData, EventData::LoadEventRequest>();
			if (!loadEventData)
			{
				assert(false && "Invalid Load Event Data!");
				return;
			}

			auto* loadType = std::get_if<LoadType>(&loadEventData->type);
			if (!loadType || *loadType != LoadType::ResourceTable)
			{
				PublishSystemEvent(
					Event::Create()
					.Subscribers(EventSubscriber::Scene)
					.Code(EventCode::Load)
					.Action(EventAction::Notify)
					.Data(LoadEventData{ EventData::LoadEventNotify
					{
						std::wstring{},
						std::monostate{},
						LoadResult::Fail,
						false,
						loadEventData->requestID
					} })
					.Issue(EventSubscriber::ResourceTableLoader)
				);
				return;
			}

			_pendingKeys.emplace(loadEventData->requestID, loadEventData->key);

			PublishSystemEvent(
				Event::Create()
				.Subscribers(EventSubscriber::FileMgr)
				.Code(EventCode::FileRead)
				.Action(EventAction::Request)
				.Data(FileEventData{
					EventData::FileReadRequest
					{
					loadEventData->path,
					loadEventData->requestID
					}
				}
				)
				.Issue(EventSubscriber::ResourceTableLoader)
			);
		}
		break;
	}
	case EventCode::FileRead:
	{
		if (action == EventAction::Response)
		{
			auto* fileReadResponse = event.FetchDesiredData<FileEventData,
				EventData::FileReadResponse>();

			if (!fileReadResponse)
			{
				assert(false && "Invalid FileReadResponse payload");
				return;
			}

			auto it = _pendingKeys.find(fileReadResponse->requestID);
			if (it == _pendingKeys.end())
			{
				assert(false && "Unknown ResourceTable requestID");
				return;
			}

			std::wstring packKey = std::move(it->second);
			_pendingKeys.erase(it);

			if (!fileReadResponse->success)
			{
				PublishSystemEvent(
					Event::Create()
					.Subscribers(EventSubscriber::Scene)
					.Code(EventCode::Load)
					.Action(EventAction::Notify)
					.Data(LoadEventData{ EventData::LoadEventNotify{
						packKey,
						std::monostate{},
						LoadResult::Fail,
						false,
						fileReadResponse->requestID
					} })
					.Issue(EventSubscriber::ResourceTableLoader)
				);
				return;
			}

			// Parse Resource Table
			ResourceTable table = ResourceTableParser::Parse(std::move(fileReadResponse->bytes));

			PublishSystemEvent(
				Event::Create()
				.Subscribers(EventSubscriber::Scene)
				.Code(EventCode::Load)
				.Action(EventAction::Notify)
				.Data(LoadEventData{ EventData::LoadEventNotify{
					packKey,
					std::move(table),
					LoadResult::Ok,
					false,
					fileReadResponse->requestID
				} })
				.Issue(EventSubscriber::ResourceTableLoader)
			);
		}
		break;
	}
	}
}
