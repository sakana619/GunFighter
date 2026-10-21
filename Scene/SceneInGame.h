#pragma once
#include"../Scene/SceneBase.h"

#include<memory>

class GameObjectManager;
class Player;
class BulletManager;
class Camera;
class Stage;
class GameMainMenu;
class EnemyGenerator;
class EnemyBase;

class SceneInGame :public SceneBase
{

public:

	SceneInGame();
	~SceneInGame() = default;

	void Init()override;
	SceneBase* Update(float deltaTime)override;
	void Draw()override;
	void End()override;

private:

	void BuildWorld(int id);

private:

	std::unique_ptr<GameObjectManager>m_pGameObjectMgr;

	Player* m_pPlayer;

	std::unique_ptr<BulletManager>m_pBulletMgr;

	std::unique_ptr<Stage>m_pStage;

	std::unique_ptr<GameMainMenu>m_pMainMenu;

	std::unique_ptr<EnemyGenerator>m_pEnemyGenerator;

	EnemyBase* m_pEnemy;

};
