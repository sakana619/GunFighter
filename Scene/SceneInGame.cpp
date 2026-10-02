#include "SceneInGame.h"

#include<DxLib.h>
#include"../GameObject/GameObjectManager.h"
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Player/Player.h"
#include"../Camera/Camera.h"

#include"../GameObject/Stage/Gimmick/PassableFloor.h"
#include"../GameObject/Character/Enemy/EnemyBoss1.h"
#include"../GameObject/Stage/Stage.h"
#include"../UI/Menu/PlayerUIMenu.h"

//テスト用
PassableFloor* passableFloor;
EnemyBoss1* enemy;
Stage* stage;
PlayerUIMenu* playerMenu;

SceneInGame::SceneInGame() :
	m_pGameObjectMgr(nullptr),
	m_pPlayer(nullptr),
	m_pBulletMgr(nullptr),
	m_pCamera(nullptr)
{
}

void SceneInGame::Init()
{

	m_pGameObjectMgr = std::make_unique<GameObjectManager>();
	m_pBulletMgr = std::make_unique<BulletManager>();

	m_pPlayer = m_pGameObjectMgr->CreateObject<Player>(m_pBulletMgr.get());

	passableFloor = m_pGameObjectMgr->CreateObject<PassableFloor>();
	passableFloor->SetPosition(Vector3(400, 300, 0));

	enemy = m_pGameObjectMgr->CreateObject<EnemyBoss1>();

	stage = new Stage();

	stage->BuildStage(1, m_pGameObjectMgr.get());

	playerMenu = new PlayerUIMenu();

	playerMenu->Init();
	playerMenu->Open();

	m_pPlayer->Init();
	m_pBulletMgr->Init(m_pGameObjectMgr.get());

}

SceneBase* SceneInGame::Update(float deltaTime)
{

	m_pGameObjectMgr->Update(deltaTime);

	m_pGameObjectMgr->CheckCollision();
	stage->CheckCollision(m_pGameObjectMgr.get());

	return nullptr;
}

void SceneInGame::Draw()
{

	m_pGameObjectMgr->Draw();
	playerMenu->Draw();
	stage->Draw();
}

void SceneInGame::End()
{
}
