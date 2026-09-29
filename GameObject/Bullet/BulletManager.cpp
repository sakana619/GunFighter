#include "BulletManager.h"
#include"BulletBase.h"

#include"../GameObject/GameObjectManager.h"

namespace {

	constexpr int kMaxCount = 100;

}

BulletManager::BulletManager()
{
}

void BulletManager::Init(GameObjectManager* pGameObjectManager)
{
}

void BulletManager::Shoot(const CharacterBase* ownerCharacter, float moveAngleRad)
{

	for (auto& bullet : m_pBullts) {

		if (bullet->IsActive())continue;

		bullet->Shoot(ownerCharacter, moveAngleRad);

	}

}
