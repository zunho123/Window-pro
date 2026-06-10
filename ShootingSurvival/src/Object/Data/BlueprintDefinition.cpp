#include "pch.h"
#include "Object/Data/BlueprintDefinition.h"

BlueprintDefinition::BlueprintDefinition(ObjectDefinition&& definition, bool isDisposable)
	:
	definition{std::move(definition)},
	isDisposable{isDisposable}
{
}
