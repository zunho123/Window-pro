#pragma once
class TestScene : public SceneBase
{
public:
	TestScene();
	~TestScene();

	//
	virtual void Update(double frameTime, double deltaTime) override;
};
