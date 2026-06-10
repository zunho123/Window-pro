#pragma once

namespace EventData
{
	struct ResourceParseResponse;
}
class FileMgr : public IEngineModule
{
public:
	FileMgr();
	~FileMgr();

	virtual void OnEvent(Event&) override;

private:
	void FileWriteRequest(const Event&);
	void FileWriteRequestFail(EventSubscriber publisher);
	void FileReadRequest(const Event&);
	void FileReadRequestFail(EventSubscriber publisher, std::wstring_view fileName, uint64 requestID = 0);
};
