#include "ResultScene.h"
#include"../Scene/SceneBase.h"

#include<DxLib.h>
#include"../Scene/SceneInGame.h"
#include"../Scene/SceneTitle.h"
#include"../System/SoundManager.h"
#include"../UI/Menu/ResultMenu.h"
#include"../Utility/FadeManager.h"
#include"../Utility/Input.h"

ResultScene::ResultScene(Reason result, int stageID) :
	m_reason(result),
	m_stageID(stageID),
    m_pMenu(nullptr)
{
}

void ResultScene::Init()
{

	m_pMenu = std::make_unique<ResultMenu>();
	m_pMenu->Init();
	m_pMenu->Open();

	m_pMenu->LoadResultLogo(m_reason);

	switch (m_reason)
	{
	case Reason::Clear:
		SoundManager::GetInstance().PlayBGM(Sound::BGM::ClearScene);
		SoundManager::GetInstance().PlaySe(Sound::SE::StageClear);
		break;
	case Reason::GameOver:
		SoundManager::GetInstance().PlayBGM(Sound::BGM::GameOverScene);
		break;
	}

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
		//決定音の再生
		SoundManager::GetInstance().PlaySe(Sound::SE::Decide);

		switch (m_pMenu->GetCurrentSelect())
		{
		case ResultMenu::SelectEffect::ToInGame:
			return new SceneInGame(m_stageID);
		case ResultMenu::SelectEffect::ToTitle:
			return new SceneTitle();
		default:
			//不正な値が来たらタイトルに飛ばす
			return new SceneTitle();

		}

	}

	return nullptr;

}

void ResultScene::Draw()
{
	m_pMenu->Draw();
}

void ResultScene::End()
{
	m_pMenu->End();
}
