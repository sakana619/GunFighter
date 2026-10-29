#include "SceneTitle.h"

#include<DxLib.h>
#include"../Scene/SceneInGame.h"
#include"../System/SoundManager.h"
#include"../UI/Menu/StageSelectMenu.h"
#include"../UI/Menu/TitleMenu.h"
#include"../Utility/FadeManager.h"
#include"../Utility/Input.h"

std::function<void()> SceneTitle::m_executeEnd = []() {};

SceneTitle::SceneTitle() :
	m_pMenu(nullptr),
	m_pStageSelectMenu(nullptr),
	m_selectState(SelectState::Mode)
{
}

void SceneTitle::Init()
{

	m_pMenu = std::make_unique<TitleMenu>();
	m_pMenu->Init();
	m_pMenu->Open();

	m_pStageSelectMenu = std::make_unique<StageSelectMenu>();
	m_pStageSelectMenu->Init();
	m_pStageSelectMenu->Close();

	SetMainWindowText("Title");

	SoundManager::GetInstance().PlayBGM(Sound::BGM::TitleScene);

}

SceneBase* SceneTitle::Update(float deltaTime)
{

	//フェード中ならシーン遷移中なので処理しない
	if (FadeManager::GetInstance().IsFading())return nullptr;


	switch (m_selectState)
	{
	case SceneTitle::SelectState::Mode:
		return UpdateSelectMode(deltaTime);
	case SceneTitle::SelectState::Stage:
		return UpdateSelectStage(deltaTime);
	}

	return nullptr;

}

void SceneTitle::Draw()
{
	m_pMenu->Draw();
	m_pStageSelectMenu->Draw();
}

void SceneTitle::End()
{
	m_pMenu->End();
}

SceneBase* SceneTitle::UpdateSelectMode(float deltaTime)
{
	m_pMenu->Update(deltaTime);

	if (Input::IsPressed(PAD_INPUT_UP)) {
		m_pMenu->OnInputUp();
	}
	if (Input::IsPressed(PAD_INPUT_DOWN)) {
		m_pMenu->OnInputDown();
	}

	//PAD_INPUT_10 = スペースキー
	if (!Input::IsPressed(PAD_INPUT_10)) return nullptr;

	//決定音の再生
	SoundManager::GetInstance().PlaySe(Sound::SE::Decide);

	switch (m_pMenu->GetCurrentSelect()) {
	case TitleMenu::SelectEffect::ToStageSelect:
		//ステージセレクトメニューを開く
		m_pStageSelectMenu->Open();
		//モードのメニューを閉じる
		m_pMenu->Close();

		m_selectState = SelectState::Stage;

		return nullptr;
	case TitleMenu::SelectEffect::ToEnd:
		//ゲームの終了
		m_executeEnd();
	default:
		//不正な値が来たら終了
		m_executeEnd();
		break;
	}

	return nullptr;
}

SceneBase* SceneTitle::UpdateSelectStage(float deltaTime)
{
	m_pStageSelectMenu->Update(deltaTime);

	if (Input::IsPressed(PAD_INPUT_UP)) {
		m_pStageSelectMenu->OnInputUp();
	}
	if (Input::IsPressed(PAD_INPUT_DOWN)) {
		m_pStageSelectMenu->OnInputDown();
	}

	//PAD_INPUT_10 = スペースキー
	if (!Input::IsPressed(PAD_INPUT_10)) return nullptr;

	//決定音の再生
	SoundManager::GetInstance().PlaySe(Sound::SE::Decide);

	return new SceneInGame(m_pStageSelectMenu->GetSelectID());

	return nullptr;
}
