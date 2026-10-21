#include "Boss2StateHipDrop.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"

#include<DxLib.h>
#include"../GameObject/Bullet/BulletData.h"

namespace {

	constexpr float JUMP_SPEED = 500.0f;

	constexpr float FALL_SPEED = 1000.0f;


	constexpr float FALL_START_HEIGHT = 100.0f;

	constexpr BulletData SHOCKWAVE_DATA{ 10,600.0f,1.5f,Character::Type::Enemy };

}

Boss2StateHipDrop::Boss2StateHipDrop(EnemyBoss2& owner, Boss2StateMachine& stateMachine) :
	Boss2StateBase(owner, stateMachine),
	m_step(Step::Jump)
{
}

void Boss2StateHipDrop::Update(float deltaTime)
{

	Vector3 ownerPos = m_owner.GetPosition();

	switch (m_step)
	{
	case Boss2StateHipDrop::Step::Jump:

		ownerPos += -Vector3::YAxis * JUMP_SPEED * deltaTime;

		m_owner.SetPosition(ownerPos);

		if (ownerPos.y > FALL_START_HEIGHT)break;

		m_step = Step::Fall;

		break;

	case Boss2StateHipDrop::Step::Fall:

		ownerPos += Vector3::YAxis * FALL_SPEED * deltaTime;

		m_owner.SetPosition(ownerPos);

		break;

	}

}

void Boss2StateHipDrop::OnDraw()
{
}

void Boss2StateHipDrop::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

	if (m_step != Step::Fall)return;

	if (other->GetCollisionTag() != GameObject::CollisionTag::Map && result.normal.y < 0)return;

	m_step = Step::Jump;

	GenerateShockwave();

}

void Boss2StateHipDrop::Setup()
{

	m_step = Step::Jump;

}

void Boss2StateHipDrop::Teardown()
{
}

void Boss2StateHipDrop::GenerateShockwave()
{

	Vector3 ownerPos = m_owner.GetPosition();

	m_owner.Shoot(SHOCKWAVE_DATA, ownerPos, 0);
	m_owner.Shoot(SHOCKWAVE_DATA, ownerPos, -DX_PI_F);

}
