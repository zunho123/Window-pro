#include "pch.h"
#include "Scene/World/ObjectRegistry.h"

ObjectID ObjectRegistry::CreateObject()
{
	ObjectID id{};
	if (!_freeObjects.empty())
	{
		id = _freeObjects.back();
		_freeObjects.pop_back();
	}
	else
	{
		id._value = ++_nextObjectID;
		id._generation = 1;
	}

	const uint64 idx = _objects.size();
	_objects.push_back(id);


	_objectMap.try_emplace(id, idx);
	
	return id;
}

void ObjectRegistry::DeleteObject(ObjectID id)
{
	auto it = _objectMap.find(id);
	if (it == _objectMap.end()) return;

	const uint64 index = it->second;
	const uint64 lastIndex = _objects.size() - 1;

	if (index != lastIndex)
	{
		const ObjectID lastObject = _objects[lastIndex];
		_objects[index] = lastObject;
		_objectMap[lastObject] = index;

	}
	_objects.pop_back();
	_objectMap.erase(it);

	ObjectID reuseID = id;
	++reuseID._generation;

	if (reuseID._generation == 0)
		reuseID._generation = 1;
	_freeObjects.push_back(reuseID);
}

bool ObjectRegistry::Contains(ObjectID id)
{
	return _objectMap.contains(id);
}

 

