#include "Boss1StateTeleportAttack.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateMachine.h"

#include<DxLib.h>
#include"../Utility/Vector3.h"

namespace {



}

Boss1StateTeleportAttack::Boss1StateTeleportAttack(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_state(State::Charge),
	m_teleportPos(Vector3::Zero),
	m_chargeElapsedSec(0.0f)
{
}

void Boss1StateTeleportAttack::Update(float deltaTime)
{

	Vector3 ownerPos = m_owner.GetPosition();

	switch (m_state)
	{
	case Boss1StateTeleportAttack::State::Charge:



		break;
	case Boss1StateTeleportAttack::State::Attack:

		break;
	}

}

void Boss1StateTeleportAttack::OnDraw()
{
}

void Boss1StateTeleportAttack::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{
}

void Boss1StateTeleportAttack::Setup()
{
}

void Boss1StateTeleportAttack::Teardown()
{
	//経過時間をリセット
	m_elapsedTimeSec = 0;
}
