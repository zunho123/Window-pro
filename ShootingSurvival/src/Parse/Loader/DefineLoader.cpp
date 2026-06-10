#include "pch.h"
#include "Resource/ResourceStorage.h"
#include "Core/Event/EventDataImpl/LoadEventData.h"
#include "Core/Event/EventDataImpl/FileEventData.h"

#include "Parse/Loader/DefineLoader.h"
#include "Utils/Parsers/DefineParser.h"


void DefineLoader::OnEvent(Event& event)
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
				assert(false && "Invaild Load Event Data!");
				return;
			}

			auto* loadType = std::get_if<LoadType>(&loadEventData->type);
			if (!loadType || *loadType != LoadType::Definition)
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
					.Issue(EventSubscriber::DefineLoader)
				);
				return;
			}

			auto [_, inserted] = _pendingKeys.emplace(loadEventData->requestID, loadEventData->key);
			assert(inserted && "Duplicated definition load requestID");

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
					})
				.Issue(EventSubscriber::DefineLoader)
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
				assert(false && "Unknown definition requestID");
				return;
			}

			std::wstring definitionKey = std::move(it->second);
			_pendingKeys.erase(it);

			if (!fileReadResponse->success)
			{
				PublishSystemEvent(
					Event::Create()
					.Subscribers(EventSubscriber::Scene)
					.Code(EventCode::Load)
					.Action(EventAction::Notify)
					.Data(LoadEventData{ EventData::LoadEventNotify{
						definitionKey,
						std::monostate{},
						LoadResult::Fail,
						false,
						fileReadResponse->requestID
					} })
					.Issue(EventSubscriber::DefineLoader)
				);
				return;
			}

			// Parse Definitions
			ParsedDefine parsedDefinitions = DefinitionParser::Parse(std::move(fileReadResponse->bytes));

			// Make Blueprint
			BlueprintDefinitionTable blueprintTable{};

			const bool isDisposable{ parsedDefinitions.type == DefineType::Default };

			for (auto& [key, def] : parsedDefinitions.definitions)
			{
				blueprintTable.emplace(std::move(key), BlueprintDefinition{ std::move(def), isDisposable });
			}

			PublishSystemEvent(
				Event::Create()
				.Subscribers(EventSubscriber::Scene)
				.Code(EventCode::Load)
				.Action(EventAction::Notify)
				.Data(LoadEventData{ EventData::LoadEventNotify{
					definitionKey,
					std::move(blueprintTable),
					LoadResult::Ok,
					false,
					fileReadResponse->requestID
				} })
				.Issue(EventSubscriber::DefineLoader)
			);
		}
		break;
	}
	}
}
