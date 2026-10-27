#include "SceneInGame.h"

#include<DxLib.h>
#include"../GameObject/GameObjectManager.h"
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Enemy/EnemyBase.h"
#include"../GameObject/Character/Enemy/EnemyGenerator.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Stage/Stage.h"
#include"../Scene/ResultScene.h"
#include"../System/SoundManager.h"
#include"../System/Time.h"
#include"../UI/Menu/GameMainMenu.h"

#include"../GameObject/Stage/Gimmick/PassableFloor_00.h"
#include"../GameObject/Stage/Gimmick/RotateStageGimmick_01.h"

//テスト用
PassableFloor_00* passableFloor;
RotateStageGimmick_01* rotateStateGimmick;

SceneInGame::SceneInGame(int stageID) :
	m_stageID(stageID),
	m_pGameObjectMgr(nullptr),
	m_pPlayer(nullptr),
	m_pBulletMgr(nullptr),
	m_pStage(nullptr),
	m_pMainMenu(nullptr),
	m_pEnemyGenerator(nullptr),
	m_pEnemy(nullptr)

{
}

void SceneInGame::Init()
{

	m_pGameObjectMgr = std::make_unique<GameObjectManager>();
	m_pBulletMgr = std::make_unique<BulletManager>();

	m_pMainMenu = std::make_unique<GameMainMenu>();

	m_pMainMenu->Init();

	m_pPlayer = m_pGameObjectMgr->CreateObject<Player>(m_pBulletMgr.get(), m_pMainMenu.get());

	passableFloor = m_pGameObjectMgr->CreateObject<PassableFloor_00>();
	passableFloor->SetPosition(Vector3(400, 400, 0));

	//rotateStateGimmick = m_pGameObjectMgr->CreateObject<RotateStageGimmick>();

	m_pBulletMgr->Init(m_pGameObjectMgr.get());

	BuildStage(m_stageID);

	SoundManager::GetInstance().PlayBGM(Sound::BGM::GameScene);

}

SceneBase* SceneInGame::Update(float deltaTime)
{

	m_pGameObjectMgr->Update(deltaTime);

	m_pGameObjectMgr->CheckCollision();
	m_pStage->CheckCollision(m_pGameObjectMgr.get());

	//ゲームオーバー判定
	if (m_pPlayer->IsFinishedDeathAction()) {
		return new ResultScene(ResultScene::Reason::GameOver, m_stageID);
	}
	//ゲームクリア判定
	if (m_pEnemy->IsFinishedDeathEffect()) {
		return new ResultScene(ResultScene::Reason::Clear, m_stageID);
	}

	return nullptr;
}

void SceneInGame::Draw()
{

	m_pStage->Draw();

	m_pGameObjectMgr->Draw();

	m_pMainMenu->Draw();

}

void SceneInGame::End()
{
	//タイムスケールのリセット
	Time::SetTimeScale(1.0f);

	m_pGameObjectMgr->End();
	m_pStage->End();
	m_pBulletMgr->End();
	m_pMainMenu->End();

}

void SceneInGame::BuildStage(int id)
{

	m_pStage = std::make_unique<Stage>();
	//ステージの生成
	m_pStage->BuildStage(id, m_pGameObjectMgr.get());

	m_pEnemyGenerator = std::make_unique<EnemyGenerator>();
	//敵の生成
	m_pEnemy = m_pEnemyGenerator->GenerateEnemy(id, m_pGameObjectMgr.get(), m_pBulletMgr.get(), m_pMainMenu.get());

}
