#include "pch.h"
#include "Scene/SceneType.h"
#include "Scene/SceneBase.h"
#include "Scene/World/World.h"
#include "Scene/Collection/TestScene.h"

TestScene::TestScene()
	: SceneBase(SceneType::Test)
{
}

TestScene::~TestScene()
{
}

void TestScene::Update(double frameTime,double deltaTime)
{
	SceneBase::Update(frameTime, deltaTime);
}