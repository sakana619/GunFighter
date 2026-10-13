#include "SceneTitle.h"

#include<DxLib.h>
#include"../Scene/SceneInGame.h"
#include"../System/SoundManager.h"
#include"../UI/Menu/TitleMenu.h"
#include"../Utility/FadeManager.h"
#include"../Utility/Input.h"

std::function<void()> SceneTitle::m_executeEnd = []() {};

SceneTitle::SceneTitle() :
	m_pMenu(nullptr)
{
}

void SceneTitle::Init()
{

	m_pMenu = std::make_unique<TitleMenu>();
	m_pMenu->Init();

	SetMainWindowText("Title");

	SoundManager::GetInstance().PlayBGM(Sound::BGM::TitleScene);

}

SceneBase* SceneTitle::Update(float deltaTime)
{

	//フェード中ならシーン遷移中なので処理しない
	if (FadeManager::GetInstance().IsFading())return nullptr;

	if (Input::IsPressed(PAD_INPUT_UP)) {
		m_pMenu->OnInputUp();
	}
	if (Input::IsPressed(PAD_INPUT_DOWN)) {
		m_pMenu->OnInputDown();
	}

	//PAD_INPUT_10 = スペースキー
	if (Input::IsPressed(PAD_INPUT_10)) {

		switch (m_pMenu->GetCurrentSelect()) {
		case TitleMenu::SelectEffect::ToInGame:
			//ゲームスタート
			return new SceneInGame();
		case TitleMenu::SelectEffect::ToEnd:
			//ゲームの終了
			m_executeEnd();
		default:
			//不正な値が来たら終了
			m_executeEnd();
			break;
		}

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
