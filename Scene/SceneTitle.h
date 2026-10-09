#pragma once
#include"../Scene/SceneBase.h"

#include<functional>

class SceneTitle :public SceneBase
{

public:

	SceneTitle();
	~SceneTitle()override = default;

	void Init()override;
	SceneBase* Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	static void SetEndLoop(std::function<void()>executeEnd) { m_executeEnd = executeEnd; }

private:

	static std::function<void()>m_executeEnd;

};
