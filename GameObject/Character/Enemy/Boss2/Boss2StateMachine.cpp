#include "Boss2StateMachine.h"
#include"../GameObject/Animation/Animation.h"
#include<array>
#include<memory>

#include<DxLib.h>
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateShoot.h"

Boss2StateMachine::Boss2StateMachine(EnemyBoss2& owner) :
	m_owner(owner),
	m_stateList(),
	m_currentState(nullptr),
	m_isFinishedDeathEffect(false)
{
}

Boss2StateMachine::~Boss2StateMachine() = default;

void Boss2StateMachine::Init()
{

	m_stateList[static_cast<int>(Boss2State::Shoot)] = std::make_unique<Boss2StateShoot>(m_owner, *this);

	m_currentState = m_stateList[static_cast<int>(Boss2State::Shoot)].get();

}

void Boss2StateMachine::Update(float deltaTime)
{
	m_currentState->Update(deltaTime);
}

void Boss2StateMachine::Draw()
{

}

void Boss2StateMachine::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

}

void Boss2StateMachine::End()
{

}

void Boss2StateMachine::ChangeState(Boss2State nextState)
{

}

void Boss2StateMachine::ChangeRandomAttackState()
{

}

bool Boss2StateMachine::IsFinishedDeathEffect()
{
	return m_isFinishedDeathEffect;
}
