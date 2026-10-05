#include "BulletBase.h"
#include"../GameObject/GameObject.h"
#include"../GameObject/Character/Character.h"
#include"../GameObject/Animation/AnimationController.h"

#include<DxLib.h>
#include<math.h>
#include"../GameObject/Bullet/BulletResourceManager.h"
#include"../GameObject/Character/CharacterBase.h"

namespace {

	constexpr float MAX_ACTIVE_DURATION = 10.0f;

}

BulletBase::BulletBase() :
	m_state(State::Normal),
	m_owner(Character::Type::Invalid),
	m_graphHandle(),
	m_animController(nullptr),
	m_animData(),
	m_elapsedTimeSec(0.0f),
	m_moveSpeed(100.0f),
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
	int hitAnimID = static_cast<int>(Animation::BulletAnimation::Hit);
	m_animData[hitAnimID].index = hitAnimID;
	m_animData[hitAnimID].isForcePlay = false;
	m_animData[hitAnimID].afterEndPlayAnimIndex = hitAnimID;

	m_animController = std::make_unique<AnimationController>(m_graphHandle, m_animData, &m_transform.position);

	AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, 90), CollisionType::Body);
	//コリジョンのタグを設定
	m_collisionTag = CollisionTag::Bullet;

}

void BulletBase::Update(float deltaTime)
{

	//m_animController->Update(deltaTime);

	float speed = m_moveSpeed * deltaTime;

	m_transform.position.x += cosf(m_moveAngleRad) * speed;
	m_transform.position.y += sinf(m_moveAngleRad) * speed;

	for (const auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}

	//経過時間を加算
	m_elapsedTimeSec += deltaTime;
	//アクティブの最大時間を超えていたら
	if (m_elapsedTimeSec > MAX_ACTIVE_DURATION) {

		m_state = State::Hit;

	}

}

void BulletBase::Draw()
{

	//弾の進行角度によって反転するか設定
	bool isReverseX = MyMath::Abs(m_moveAngleRad) > DX_PI_F / 2 ? true : false;

	m_animController->Draw(10.0f, isReverseX);

	for (const auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

}

void BulletBase::End()
{
}

void BulletBase::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
	//衝突相手と自身のタイプが一致しているか判定
	if (other->GetCharacterType() != m_owner) {
		other->Damage(m_attackPower);
		//m_animController->PlayAnimation(m_animData[static_cast<int>(Animation::BulletAnimation::Hit)]);
	}

}

void BulletBase::Shoot(const CharacterBase* ownerCharacter, float moveAngleRad)
{

	Character::Type ownerType = ownerCharacter->GetCharacterType();

	//設定
	m_owner = ownerType;
	m_transform.position = ownerCharacter->GetPosition();
	m_moveAngleRad = moveAngleRad;
	//画像の読み込み
	m_graphHandle = BulletResourceManager::GetInstance().GetGraphHandle(ownerType);
	m_animController->SetModelHandle(m_graphHandle);
	m_animController->PlayAnimation(static_cast<int>(Animation::BulletAnimation::Normal));

	m_state = State::Normal;

	m_isActive = true;

	m_elapsedTimeSec = 0.0f;

}
