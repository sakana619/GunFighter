#include "SceneTitle.h"

#include<DxLib.h>

std::function<void()> SceneTitle::m_executeEnd = []() {; };

SceneTitle::SceneTitle()
{
}

void SceneTitle::Init()
{
}

SceneBase* SceneTitle::Update(float deltaTime)
{

	if (CheckHitKey(KEY_INPUT_0)) {
		m_executeEnd();
	}

	return nullptr;
}

void SceneTitle::Draw()
{

}

void SceneTitle::End()
{
}
