#pragma once
#include "ObjectData.h"

class World;
class ObjectCreator
{
public:
	static ObjectID CreateObject
    (
        World& context, 
        ObjectData::ComponentList&& params
    );

};

