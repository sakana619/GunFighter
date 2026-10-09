#include "EnemyManager.h"

#include"../GameObject/GameObjectManager.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Player/Player.h"

EnemyManager::EnemyManager() :
	m_generateEnemy(nullptr)
{
}

void EnemyManager::GenerateEnemy(int id, GameObjectManager* pGameObjectManager, BulletManager* pBulletManager)
{

	switch (id)
	{

	case 1:
		m_generateEnemy = pGameObjectManager->CreateObject<EnemyBoss1>(pGameObjectManager->SearchObject<Player>(), pBulletManager);
		break;

	default:
		break;
	}

}

bool EnemyManager::IsFinishedDeathEffect() const
{
	return m_generateEnemy->IsFinishedDeathEffect();
}
