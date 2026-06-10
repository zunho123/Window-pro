#include "pch.h"
#include "IEngineModule.h"
#include "Utils/Parsers/AnimationParser.h"
#include "Core/Event/EventDataImpl/FileEventData.h"
#include "Core/Event/EventDataImpl/ResourceEventData.h"
#include "Core/IO/FileMgr.h"

FileMgr::FileMgr()
	: IEngineModule()
{
}

FileMgr::~FileMgr()
{
}

void FileMgr::OnEvent(Event& event)
{
	// Future : Async IO Support
	const auto action = event.action();
	switch (event.code())
	{
	case EventCode::FileRead:
	{
		if (action == EventAction::Request)
		{
			FileReadRequest(event);
		}
		break;
	}
	case EventCode::FileWrite:
	{
		if (action == EventAction::Request)
		{
			FileWriteRequest(event);
		}
		break;
	}
	}
}

void FileMgr::FileWriteRequest(const Event& event)
{
	const auto* requestHandle = event.FetchDesiredData < FileEventData,
		EventData::FileWriteRequest >();
	auto publisher = event.publisher();
	if (!requestHandle)
	{
		FileWriteRequestFail(publisher);
		return;
	}
	EventData::FileWriteRequest request = *requestHandle;
	std::ofstream out{ request.fileName, request.openMode };
	if (!out)
	{
		FileWriteRequestFail(publisher);
		return;
	}

	out.write(reinterpret_cast<char*>(request.bytes.data()),
		request.bytes.size());

	if (out.bad())
	{
		FileWriteRequestFail(publisher);
		return;
	}

	PublishSystemEvent(
		Event::Create()
		.Subscribers(EventSubscriber::Game)
		.Action(EventAction::Response)
		.Code(EventCode::FileWrite)
		.Data(FileEventData{ EventData::FileWriteResponse{true} })
		.Issue(EventSubscriber::FileMgr)
	);
}

void FileMgr::FileWriteRequestFail(EventSubscriber publisher)
{
	PublishSystemEvent(
		Event::Create()
		.Subscribers(publisher)
		.Action(EventAction::Response)
		.Code(EventCode::FileWrite)
		.Data(FileEventData{ EventData::FileWriteResponse{false} })
		.Issue(EventSubscriber::FileMgr)
	);
}

void FileMgr::FileReadRequest(const Event& event)
{
	const auto* requestHandle = event.FetchDesiredData<FileEventData,
		EventData::FileReadRequest>();
	if (!requestHandle)
	{
		// Throw event error
		return;
	}
	auto publisher = event.publisher();
	EventData::FileReadRequest request = *requestHandle;
	std::ifstream in{ request.fileName, request.openMode };
	if (!in)
	{
		FileReadRequestFail(publisher, request.fileName);
		return;
	}

	in.seekg(0, std::ios_base::end);
	auto endPos = in.tellg();
	in.seekg(0, std::ios_base::beg);
	Bytes bytes(endPos);

	in.read(reinterpret_cast<char*>(bytes.data()), endPos);

	if (in.bad())
	{
		bytes.clear();
		FileReadRequestFail(publisher, request.fileName, request.requestID);
		return;
	}

	PublishSystemEvent(
		Event::Create()
		.Subscribers(event.publisher())
		.Action(EventAction::Response)
		.Code(EventCode::FileRead)
		.Data(FileEventData{
			EventData::FileReadResponse{
			request.fileName,
			bytes,
			request.requestID,
			true
			}
		})
		.Issue(EventSubscriber::FileMgr)
	);
}

void FileMgr::FileReadRequestFail(EventSubscriber publisher, std::wstring_view fileName,
	uint64 requestID)
{
	PublishSystemEvent(
		Event::Create()
		.Subscribers(publisher)
		.Action(EventAction::Response)
		.Code(EventCode::FileRead)
		.Data(FileEventData{
			EventData::FileReadResponse{
			fileName,
			Bytes{},
			requestID,
			false
		} })
		.Issue(EventSubscriber::FileMgr)
	);
}