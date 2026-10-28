#include "BulletBase.h"
#include"../GameObject/GameObject.h"
#include"../GameObject/Character/Character.h"
#include"../GameObject/Animation/AnimationController.h"

#include<DxLib.h>
#include<math.h>
#include"../GameObject/Bullet/BulletResourceManager.h"
#include"../GameObject/Character/CharacterBase.h"

namespace {

	constexpr float DEFAULT_RADIUS = 20.0f;

	constexpr float DEFAULT_DRAW_SCALE = 3.0f;
	//ヒットアニメーションのID
	constexpr int HIT_ANIMATION_ID = static_cast<int>(Animation::BulletAnimation::Hit);

}

BulletBase::BulletBase() :
	m_isHit(false),
	m_data(),
	m_graphHandle(),
	m_animController(nullptr),
	m_animData(),
	m_elapsedTimeSec(0.0f),
	m_moveAngleRad(0.0f)
{
}

void BulletBase::Init()
{

	m_animData.resize(static_cast<int>(Animation::BulletAnimation::Max));

	//アニメーションの設定
	int noramlAnimID = static_cast<int>(Animation::BulletAnimation::Normal);
	m_animData[noramlAnimID].index = noramlAnimID;
	m_animData[noramlAnimID].isForcePlay = false;
	m_animData[noramlAnimID].afterEndPlayAnimIndex = noramlAnimID;
	//アニメーションの設定
	m_animData[HIT_ANIMATION_ID].index = HIT_ANIMATION_ID;
	m_animData[HIT_ANIMATION_ID].isForcePlay = false;
	m_animData[HIT_ANIMATION_ID].afterEndPlayAnimIndex = -1;

	m_animController = std::make_unique<AnimationController>(m_graphHandle, m_animData, &m_transform.position);

	AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, DEFAULT_RADIUS), CollisionType::Body);
	//コリジョンのタグを設定
	m_collisionTag = CollisionTag::Bullet;

}

void BulletBase::End()
{
}

void BulletBase::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
	//本体以外の衝突なら処理しない
	if (otherData.type != CollisionType::Body)return;

	auto otherCharacterType = other->GetCharacterType();
	//自身と異なるキャラクタータグならtrue
	bool isDifferent = otherCharacterType != m_data.owner && otherCharacterType != Character::Type::Invalid;

	//自身と違うタイプ、ヒット状態か判定
	if (isDifferent && !m_isHit) {
		//相手にダメージを与える
		other->Damage(m_data.damage, -result.normal);
		//衝突時の処理を実行
		ExecuteOnHit();
	}

}

void BulletBase::Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad)
{

	//設定
	m_data = bulletData;
	m_transform.position = spawnPos;
	m_moveAngleRad = moveAngleRad;
	SetCollisionSize();
	//画像の読み込み
	m_graphHandle = BulletResourceManager::GetInstance().GetGraphHandle(m_data.owner);
	m_animController->SetModelHandle(m_graphHandle);
	m_animController->PlayAnimation(static_cast<int>(Animation::BulletAnimation::Normal));
	//アクティブに変更
	m_isActive = true;
	//タイマーのリセット
	m_elapsedTimeSec = 0.0f;
	//ヒット状態をリセット
	m_isHit = false;

}

void BulletBase::ExecuteOnHit()
{
	//アニメーションの再生
	m_animController->PlayAnimation(HIT_ANIMATION_ID);
	//ヒット状態に設定
	m_isHit = true;

}

void BulletBase::SetCollisionSize()
{

	for (auto& collision : m_collisions) {
		collision.shape->SetSize(DEFAULT_RADIUS * m_data.scale);
	}

	for (auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}

}
