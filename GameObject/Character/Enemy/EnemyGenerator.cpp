#include "EnemyGenerator.h"

#include<cassert>
#include"../GameObject/GameObjectManager.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Player/Player.h"

EnemyGenerator::EnemyGenerator()
{
}

EnemyBase* EnemyGenerator::GenerateEnemy(int id, GameObjectManager* pGameObjectManager, BulletManager* pBulletManager, GameMainMenu* pGameMainMenu)
{

	switch (id)
	{

	case 1:
		return pGameObjectManager->CreateObject<EnemyBoss1>(pGameObjectManager->SearchObject<Player>(), pBulletManager, pGameMainMenu);

	case 2:
		return pGameObjectManager->CreateObject<EnemyBoss2>(pGameObjectManager->SearchObject<Player>(), pBulletManager, pGameMainMenu);

	default:

		assert(false && "ID‚ÌŽw’è‚ª•s³");
		return pGameObjectManager->CreateObject<EnemyBoss1>(pGameObjectManager->SearchObject<Player>(), pBulletManager, pGameMainMenu);

	}

}
