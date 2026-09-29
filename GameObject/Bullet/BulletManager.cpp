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

	//要素の確保
	m_pBullts.reserve(MAX_BULLET_COUNT);

	for (int i = 0; i < MAX_BULLET_COUNT; i++) {
		//弾の生成
		auto bullet = pGameObjectManager->CreateObject<BulletBase>();
		//追加
		m_pBullts.push_back(bullet);

	}

}

void BulletManager::Shoot(const CharacterBase* ownerCharacter, float moveAngleRad)
{

	for (auto& bullet : m_pBullts) {
		//既にアクティブ状態なら処理しない
		if (bullet->IsActive())continue;
		//弾の発射
		bullet->Shoot(ownerCharacter, moveAngleRad);
		//一つ作ったら処理を終了
		return;

	}

}

int BulletManager::GetActiveCount()
{

	int count = 0;

	for (auto& bullet : m_pBullts) {

		if (bullet->IsActive()) {
			count++;
		}

	}

	return count;

}
