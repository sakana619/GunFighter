#include "BulletBase.h"
#include"../GameObject/GameObject.h"
#include"../GameObject/Character/Character.h"
#include"../GameObject/Character/AnimationController.h"

#include<DxLib.h>
#include<math.h>
#include"../GameObject/Character/CharacterBase.h"

namespace {

	constexpr float MAX_ACTIVE_DURATION = 10.0f;

}

BulletBase::BulletBase() :
	m_state(State::Normal),
	m_owner(Character::Type::Invalid),
	m_graphHandle(),
	m_animController(nullptr),
	m_elapsedTimeSec(0.0f),
	m_moveSpeed(100.0f),
	m_moveAngleRad(0.0f)
{
}

void BulletBase::Init()
{

	m_animController = std::make_unique<AnimationController>(m_graphHandle, &m_transform.position);

}

void BulletBase::Update(float deltaTime)
{

	float speed = m_moveSpeed * deltaTime;

	m_transform.position.x += cosf(m_moveAngleRad) * speed;
	m_transform.position.y += sinf(m_moveAngleRad) * speed;

	//経過時間を加算
	m_elapsedTimeSec += deltaTime;
	//アクティブの最大時間を超えていたら
	if (m_elapsedTimeSec > MAX_ACTIVE_DURATION) {

		m_state = State::Hit;

	}

}

void BulletBase::Draw()
{

	DrawCircle(m_transform.position.x, m_transform.position.y, 10, 0xffffff, true);

}

void BulletBase::End()
{
}

void BulletBase::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
}

void BulletBase::Shoot(const CharacterBase* ownerCharacter, float moveAngleRad)
{
	//設定
	m_owner = ownerCharacter->GetType();
	m_transform.position = ownerCharacter->GetPosition();
	m_moveAngleRad = moveAngleRad;

	m_state = State::Normal;

	m_isActive = true;

	m_elapsedTimeSec = 0.0f;

}
