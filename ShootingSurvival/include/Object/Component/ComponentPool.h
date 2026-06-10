#pragma once
#include "Object/Component/Base/ComponentBase.h"
template <typename T>
concept ComponentFamily = std::derived_from<T, ComponentBase>;

template <ComponentFamily Component>
class ComponentPool
{
private:
	using ComponentIndex = uint64;

	ComponentIndex _activeComponents{};
	std::vector<Component> _components;
	//std::vector<Component> _freeComponents;
	std::unordered_map<ObjectID, ComponentIndex> _componentMap;
	
public:
	ComponentPool() = default;
	~ComponentPool() = default;

	Component& Create(ObjectID owner)
	{
		if (auto existingComponent = Find(owner))
			return *existingComponent;
		const ComponentIndex index = _activeComponents;
		if (_components.size() == _activeComponents)
		{
			_components.emplace_back();
		}
		else
		{
			_components[index] = Component{};
		}
		Component& component = _components[index];
		component.owner = owner;
		component.active = true;

		_componentMap.emplace(owner, index);
		++_activeComponents;
		return component;
	}

	void Delete(ObjectID owner)
	{
		auto it = _componentMap.find(owner);
		if (it == _componentMap.end())
			return;

		const ComponentIndex index = it->second;
		const ComponentIndex lastActiveIndex = _activeComponents - 1;

		_componentMap.erase(it);

		if (index != lastActiveIndex)
		{
			std::swap(_components[index], _components[lastActiveIndex]);
			_componentMap[_components[index].owner] = index;
		}

		Component& inactive = _components[lastActiveIndex];
		inactive.owner = ObjectID{};
		inactive.active = false;

		--_activeComponents;
	}

	Component* Find(ObjectID owner)
	{
		auto it = _componentMap.find(owner);
		if (it == _componentMap.end())
			return nullptr;
		return &_components[it->second];
	}

	const Component* Find(ObjectID owner) const
	{
		auto it = _componentMap.find(owner);
		if (it == _componentMap.end())
			return nullptr;
		return &_components[it->second];
	}

	template<typename Fn>
	void ForEachActive(Fn&& function)
	{
		for (uint64 i = 0; i < _activeComponents; ++i)
		{
			function(_components[i].owner, _components[i]);
		}
	}

	uint64 ActiveCount() const
	{
		return _activeComponents;
	}
};
