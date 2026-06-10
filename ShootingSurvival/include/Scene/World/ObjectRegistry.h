#pragma once
class ObjectRegistry
{
	inline static uint64 _nextObjectID{0};
	std::vector<ObjectID> _objects;
	std::vector<ObjectID> _freeObjects;
	std::unordered_map<ObjectID, uint64> _objectMap;
public:
	ObjectRegistry() = default;
	~ObjectRegistry() = default;

	 ObjectID CreateObject();
	 void DeleteObject(ObjectID id);

	 bool Contains(ObjectID id);
};
