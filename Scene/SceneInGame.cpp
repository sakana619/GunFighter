#include "SceneInGame.h"

#include<DxLib.h>
#include"../GameObject/GameObjectManager.h"
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Enemy/EnemyManager.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Stage/Stage.h"
#include"../Scene/ResultScene.h"
#include"../System/SoundManager.h"
#include"../System/Time.h"
#include"../UI/Menu/PlayerUIMenu.h"

#include"../GameObject/Stage/Gimmick/PassableFloor.h"
#include"../GameObject/Stage/Gimmick/RotateStageGimmick.h"

//テスト用
PassableFloor* passableFloor;
RotateStageGimmick* rotateStateGimmick;

SceneInGame::SceneInGame() :
	m_pGameObjectMgr(nullptr),
	m_pPlayer(nullptr),
	m_pBulletMgr(nullptr),
	m_pStage(nullptr),
	m_pPlayerMenu(nullptr)
{
}

void SceneInGame::Init()
{

	m_pGameObjectMgr = std::make_unique<GameObjectManager>();
	m_pBulletMgr = std::make_unique<BulletManager>();

	m_pPlayerMenu = std::make_unique<PlayerUIMenu>();

	m_pPlayerMenu->Init();

	m_pPlayer = m_pGameObjectMgr->CreateObject<Player>(m_pBulletMgr.get(), m_pPlayerMenu.get());

	passableFloor = m_pGameObjectMgr->CreateObject<PassableFloor>();
	passableFloor->SetPosition(Vector3(400, 400, 0));

	rotateStateGimmick = m_pGameObjectMgr->CreateObject<RotateStageGimmick>();

	m_pBulletMgr->Init(m_pGameObjectMgr.get());

	BuildWorld(1);

	SoundManager::GetInstance().PlayBGM(Sound::BGM::GameScene);

}

SceneBase* SceneInGame::Update(float deltaTime)
{

	m_pGameObjectMgr->Update(deltaTime);

	m_pGameObjectMgr->CheckCollision();
	m_pStage->CheckCollision(m_pGameObjectMgr.get());

	//ゲームオーバー判定
	if (m_pPlayer->IsFinishedDeathAction()) {
		return new ResultScene(ResultScene::Reason::GameOver);
	}
	//ゲームクリア判定
	if (m_pEnemyManager->IsFinishedDeathEffect()) {
		return new ResultScene(ResultScene::Reason::Clear);
	}

	return nullptr;
}

void SceneInGame::Draw()
{

	m_pStage->Draw();

	m_pGameObjectMgr->Draw();

	m_pPlayerMenu->Draw();

}

void SceneInGame::End()
{
	//タイムスケールのリセット
	Time::SetTimeScale(1.0f);

	m_pGameObjectMgr->End();
	m_pStage->End();
	m_pBulletMgr->End();
	m_pPlayerMenu->End();

}

void SceneInGame::BuildWorld(int id)
{

	m_pStage = std::make_unique<Stage>();

	m_pStage->BuildStage(id, m_pGameObjectMgr.get());

	m_pEnemyManager = std::make_unique<EnemyManager>();

	m_pEnemyManager->GenerateEnemy(id, m_pGameObjectMgr.get(), m_pBulletMgr.get());

}
