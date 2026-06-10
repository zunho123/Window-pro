#pragma once

enum class EventSubscriber : uint64
{
	None = 0,
	// World Subscribers
	PlayerSystem = 1ULL << 0,
	TransformSystem	= 1ULL << 1,
	RenderSystem = 1ULL << 2,
	CameraSystem = 1ULL << 3,
	AnimationSystem = 1ULL << 4,
	CollisionSystem = 1ULL << 5,
	//...
	World = 1ULL << 31,
	
	Scene = 1ULL << 32,
	ResourceTableLoader = 1ULL << 33,
	DefineLoader = 1ULL << 34,

	// System Subscribers
	Game				= 1ULL << 40,

	TimeMgr				= 1ULL << 41,
	EventBus			= 1ULL << 42,
	WindowMgr			= 1ULL << 43,
	FileMgr				= 1ULL << 44,
	InputMgr			= 1ULL << 45,

	ResourceLoader		= 1ULL << 46,
	ResourceStorage		= 1ULL << 47,
	SceneMgr			= 1ULL << 48,
	Graphic				= 1ULL << 49,
	Sound				= 1ULL << 50,
};

namespace EventMask
{
	constexpr EventSubscriber World = 
		static_cast<EventSubscriber>(0x00000000FFFFFFFFull);

	constexpr EventSubscriber Scene =
		static_cast<EventSubscriber>(0x000000FF00000000ull);

	constexpr EventSubscriber System =
		static_cast<EventSubscriber>(0xFFFFFF0000000000ull);
}

constexpr EventSubscriber operator| (EventSubscriber lhs, EventSubscriber rhs)
{
	return static_cast<EventSubscriber> (
		std::to_underlying(lhs) | std::to_underlying(rhs)
		);
}

constexpr EventSubscriber operator& (EventSubscriber lhs, EventSubscriber rhs)
{
	return static_cast<EventSubscriber> (
		std::to_underlying(lhs) & std::to_underlying(rhs)
		);
}

constexpr bool HasSubscriber(EventSubscriber subscribers, EventSubscriber subscriber)
{
	return (subscribers & subscriber) != EventSubscriber::None;
}

enum class EventAction : uint64
{
	None = 0,

	Query,
	Request,

	Response,

	// Notify indicates that a value or state has changed.
	// Unlike Response, it is not a reply to a Query.
	Notify,
};

enum class EventCode : uint64
{
	None = 0,
	// World Event Codes

	// World
	WorldInitialized,


	// Object
	AddObject,
	AddComponent,
	UpdateObject,

	DeleteObject,
	DeleteComponent,

	//
	Collision,

	// System Event Codes
	// Game
	EngineConfig,

	// TimeMgr

	// EventBus

	// WindowMgr
	WindowResolution,

	// FileMgr
	FileRead,
	FileWrite,
	// InputMgr

	Load,
	// ResourceLoader
	ResourceParse,
	// ResourceStorage
	Resource,
	// SceneMgr
	Scene,
	SceneLoaded,

	Sound,
	Music
};
