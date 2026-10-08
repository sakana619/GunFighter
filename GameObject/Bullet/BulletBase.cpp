#include "BulletBase.h"
#include"../GameObject/GameObject.h"
#include"../GameObject/Character/Character.h"
#include"../GameObject/Animation/AnimationController.h"

#include<DxLib.h>
#include<math.h>
#include"../GameObject/Bullet/BulletResourceManager.h"
#include"../GameObject/Character/CharacterBase.h"

namespace {
	//最大のアクティブ時間
	constexpr float MAX_ACTIVE_DURATION = 5.0f;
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

	AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, 90), CollisionType::Body);
	//コリジョンのタグを設定
	m_collisionTag = CollisionTag::Bullet;

}

void BulletBase::Update(float deltaTime)
{

	if (!m_animController->GetIsPlaying())m_isActive = false;

	m_animController->Update(deltaTime);

	if (m_isHit)return;

	float speed = m_data.speed * deltaTime;

	m_transform.position.x += cosf(m_moveAngleRad) * speed;
	m_transform.position.y += sinf(m_moveAngleRad) * speed;

	for (const auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}

	//経過時間を加算
	m_elapsedTimeSec += deltaTime;
	//アクティブの最大時間を超えていたら
	if (m_elapsedTimeSec > MAX_ACTIVE_DURATION && !IsPlayingHitAnim()) {
		m_animController->PlayAnimation(static_cast<int>(Animation::BulletAnimation::Hit));
	}

}

void BulletBase::Draw()
{
	//ヒットの場合真っ直ぐ表示する、そうでないなら角度を合わせる
	float angle = IsPlayingHitAnim() ? 0.0f : m_moveAngleRad;

	m_animController->Draw(3.0f, angle);

	for (const auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

}

void BulletBase::End()
{
}

void BulletBase::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{

	auto otherCharacterType = other->GetCharacterType();
	//自身と異なるキャラクタータグならtrue
	bool isDifferent = otherCharacterType != m_data.owner && otherCharacterType != Character::Type::Invalid;

	//自身と違うタイプ、ヒット状態か判定
	if (isDifferent && !m_isHit) {
		//相手にダメージを与える
		other->Damage(m_data.damage, -result.normal);
		//アニメーションの再生
		m_animController->PlayAnimation(HIT_ANIMATION_ID);
		//ヒット状態に設定
		m_isHit = true;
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

void BulletBase::SetCollisionSize()
{

	for (auto& collision : m_collisions) {
		collision.shape->SetSize(m_data.radius);
	}

}

bool BulletBase::IsPlayingHitAnim() const
{
	//現在の再生中のアニメーションIDとヒットアニメーションのIDが一致していればtrue
	return m_animController->GetPlayingAnimIndex() == HIT_ANIMATION_ID;
}
