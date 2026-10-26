#include "Boss2StateDeath.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"

#include<DxLib.h>
#include"../GameObject/Character/Player/Player.h"

Boss2StateDeath::Boss2StateDeath(EnemyBoss2& owner, Boss2StateMachine& stateMachine) :
	Boss2StateBase(owner, stateMachine)
{
}

void Boss2StateDeath::Update(float deltaTime)
{
}

void Boss2StateDeath::OnDraw()
{
}

void Boss2StateDeath::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{
}

void Boss2StateDeath::Setup()
{

	m_owner.PlayAnimation(Animation::Boss2Animation::Death);

}

void Boss2StateDeath::Teardown()
{
}
