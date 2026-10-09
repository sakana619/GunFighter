#include "SceneTitle.h"

#include<DxLib.h>
#include"../UI/Menu/TitleMenu.h"

std::function<void()> SceneTitle::m_executeEnd = []() {};

SceneTitle::SceneTitle() :
	m_pMenu(nullptr)
{
}

void SceneTitle::Init()
{

	m_pMenu = std::make_unique<TitleMenu>();
	m_pMenu->Init();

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
	m_pMenu->Draw();
}

void SceneTitle::End()
{
	m_pMenu->End();
}
