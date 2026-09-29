#include "BulletManager.h"
#include"BulletBase.h"

#include"../GameObject/GameObjectManager.h"

namespace {

	constexpr int MAX_BULLET_COUNT = 100;

}

BulletManager::BulletManager()
{
}

void BulletManager::Init(GameObjectManager* pGameObjectManager)
{

	//—v‘f‚ÌŠm•Û
	m_pBullts.reserve(MAX_BULLET_COUNT);

	for (int i = 0; i < MAX_BULLET_COUNT; i++) {
		//’e‚Ì¶¬
		auto bullet = pGameObjectManager->CreateObject<BulletBase>();
		//’Ç‰Á
		m_pBullts.push_back(bullet);

	}

}

void BulletManager::Shoot(const CharacterBase* ownerCharacter, float moveAngleRad)
{

	for (auto& bullet : m_pBullts) {

		if (bullet->IsActive())continue;

		bullet->Shoot(ownerCharacter, moveAngleRad);

	}

}

int BulletManager::GetActiveCount()
{

	int count = 0;

	for (auto& bullet : m_pBullts) {

		if (bullet->IsActive())count++;

	}

	return count;

}
