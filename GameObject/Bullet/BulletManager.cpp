#include "BulletManager.h"
#include"BulletBase.h"

#include"../GameObject/GameObjectManager.h"
#include"../GameObject/Bullet/BulletResourceManager.h"
#include"../GameObject/Bullet/NormalBullet.h"
#include"../GameObject/Bullet/StageSpinBullet.h"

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
		auto bullet = pGameObjectManager->CreateObject<NormalBullet>();
		//非アクティブに設定
		bullet->SetActive(false);
		//追加
		m_pBullts.push_back(bullet);

	}

	for (int i = 0; i < MAX_BULLET_COUNT; i++) {
		//弾の生成
		auto stageSpinBullet = pGameObjectManager->CreateObject<StageSpinBullet>();
		//非アクティブに設定
		stageSpinBullet->SetActive(false);
		//追加
		m_pBullts.push_back(stageSpinBullet);

	}

	BulletResourceManager::GetInstance().LoadGraphHandle();

}

void BulletManager::End()
{
	BulletResourceManager::GetInstance().DeleteGraphHandle();
}

BulletBase* BulletManager::Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad)
{

	for (auto& bullet : m_pBullts) {
		//既にアクティブ状態なら処理しない
		if (bullet->IsActive())continue;
		//弾の発射
		bullet->Shoot(bulletData, spawnPos, moveAngleRad);
		//一つ作ったら処理を終了
		return bullet;

	}

	return nullptr;

}

BulletBase* BulletManager::Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad, BulletBase::Type type)
{

	for (auto& bullet : m_pBullts) {
		//既にアクティブ状態なら処理しない
		if (bullet->IsActive() || type != bullet->GetType())continue;
		//弾の発射
		bullet->Shoot(bulletData, spawnPos, moveAngleRad);
		//一つ作ったら処理を終了
		return bullet;

	}

	return nullptr;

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
