#include "ResultScene.h"
#include"../Scene/SceneBase.h"

#include<DxLib.h>
#include"../Scene/SceneInGame.h"
#include"../Scene/SceneTitle.h"
#include"../UI/Menu/ResultMenu.h"
#include"../Utility/FadeManager.h"
#include"../Utility/Input.h"

ResultScene::ResultScene(Type result) :
    m_pMenu(nullptr)
{
}

void ResultScene::Init()
{

	m_pMenu = std::make_unique<ResultMenu>();
	m_pMenu->Init();

}

SceneBase* ResultScene::Update(float deltaTime)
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

		switch (m_pMenu->GetCurrentSelect())
		{
		case ResultMenu::SelectEffect::ToInGame:
			return new SceneInGame();
		case ResultMenu::SelectEffect::ToTitle:
			return new SceneTitle();
		default:
			//不正な値が来たらタイトルに飛ばす
			return new SceneTitle();

		}

	}


}

void ResultScene::Draw()
{
	m_pMenu->Draw();
}

void ResultScene::End()
{
	m_pMenu->End();
}
