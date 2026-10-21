#include "Boss2StateDeath.h"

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
}

void Boss2StateDeath::Teardown()
{
}
