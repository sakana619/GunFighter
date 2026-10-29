#include "SceneManager.h"
#include<cassert>

#include<DxLib.h>
#include<functional>

#include"SceneBase.h"
#include"../Scene/SceneInGame.h"
#include"../Scene/SceneTitle.h"
#include"../Scene/ResultScene.h"

#include"../System/Game.h"
#include"../System/SoundManager.h"
#include"../System/Time.h"
#include"../Utility/Color.h"
#include"../Utility/FadeManager.h"
#include"../Utility/Input.h"

SceneManager::SceneManager() :
	m_pScene(nullptr),
	m_pNextScene(nullptr),
	m_isEnd(false)
{
}

SceneManager::~SceneManager()
{
	delete m_pScene;
}

void SceneManager::Init()
{

	//m_pScene = new SceneTitle();
	//m_pScene = new SceneInGame();
	m_pScene = new ResultScene(ResultScene::Reason::GameOver, 1);

	SceneTitle::SetExecuteEnd([this]() {m_isEnd = true; });

	SoundManager::GetInstance().Init();

	assert(m_pScene);
	//シーンの初期化
	m_pScene->Init();

}

void SceneManager::Update()
{
	//経過時間を取得
	float deltaTime = Time::GetDeltaTime();

	Input::Update();

	//シーンの切り替え、更新
	SceneBase* pScene = m_pScene->Update(deltaTime);

	//現在のシーンと違って次のシーンがなかったらtrue
	bool isSceneChange = m_pScene != pScene && pScene != nullptr && m_pNextScene == nullptr;

	//シーンが切り替わっていたら
	if (isSceneChange) {
		//次のシーンを設定
   		m_pNextScene = pScene;
		//フェードアウトの開始
		FadeManager::GetInstance().StartFadeOut(1.0f, Color::kBlack);

	}
	//フェード処理の更新
	FadeManager::GetInstance().Update(deltaTime);
	//BGMのフェード処理
	SoundManager::GetInstance().UpdateFade(deltaTime);

	//次のシーンがあってフェードアウトが終わっていれば
	if (m_pNextScene && !FadeManager::GetInstance().IsFadingOut()) {

		assert(m_pNextScene);

		//終了
 		m_pScene->End();
		delete m_pScene;
		//シーンの切り替え
		m_pScene = m_pNextScene;
		//リセット
		m_pNextScene = nullptr;
		//初期化
		m_pScene->Init();

	}

}

void SceneManager::Draw()
{
	//シーンの描画
	m_pScene->Draw();
	//フェードの描画
	FadeManager::GetInstance().Draw();
}

void SceneManager::End()
{
	//シーンの破棄
	m_pScene->End();
	delete m_pScene;
	m_pScene = nullptr;

	if (m_pNextScene) {
		m_pNextScene->End();
		m_pNextScene = nullptr;
	}

	delete m_pNextScene;

}
