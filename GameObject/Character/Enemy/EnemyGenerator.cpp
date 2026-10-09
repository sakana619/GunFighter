#include "EnemyGenerator.h"

#include"../GameObject/GameObjectManager.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Player/Player.h"

EnemyGenerator::EnemyGenerator()
{
}

void EnemyGenerator::GenerateEnemy(int id, GameObjectManager* pGameObjectManager, BulletManager* pBulletManager)
{

	switch (id)
	{

	case 1:
		pGameObjectManager->CreateObject<EnemyBoss1>(pGameObjectManager->SearchObject<Player>(), pBulletManager);
		break;

	default:
		break;
	}

}
