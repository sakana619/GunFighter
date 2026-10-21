#include "Boss2StateShoot.h"
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"


#include<DxLib.h>
#include"../GameObject/Bullet/BulletData.h"
#include"../GameObject/Character/Player/Player.h"

Boss2StateShoot::Boss2StateShoot(EnemyBoss2& owner, Boss2StateMachine& stateMachine) :
	Boss2StateBase(owner, stateMachine),
	m_shootTimer(0.0f),
	m_shootCount(0)
{
}

void Boss2StateShoot::Update(float deltaTime)
{

	if (m_shootCount >= 3)return;

	m_shootTimer += deltaTime;

	if (m_shootTimer < 0.7f)return;

	m_shootTimer = 0;

	m_shootCount++;

	m_owner.Shoot({10,300.0f,2.0f,Character::Type::Enemy }, m_owner.GetPosition(), MyMath::ToTargetAngleRad(m_owner.GetPosition(), m_owner.GetPlayer()->GetPosition()));

}

void Boss2StateShoot::OnDraw()
{
}

void Boss2StateShoot::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

}

void Boss2StateShoot::Setup()
{
}

void Boss2StateShoot::Teardown()
{
}
