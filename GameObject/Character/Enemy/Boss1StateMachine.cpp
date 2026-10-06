#include "Boss1StateMachine.h"
#include"../GameObject/Animation/Animation.h"
#include<array>
#include<memory>

#include"../GameObject/Character/Enemy/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1StateShoot.h"
#include"../GameObject/Character/Enemy/Boss1StateJump.h"

Boss1StateMachine::Boss1StateMachine(EnemyBoss1& owner) :
	m_owner(owner),
	m_stateList(),
	m_currentState(nullptr)
{
}

Boss1StateMachine::~Boss1StateMachine()
{
}

void Boss1StateMachine::Init()
{

	m_stateList[static_cast<int>(Action::Boss1Action::Shoot)] = std::make_unique<Boss1StateShoot>(m_owner, *this);
	m_stateList[static_cast<int>(Action::Boss1Action::Jump)] = std::make_unique<Boss1StateJump>(m_owner, *this);

	m_currentState = m_stateList[static_cast<int>(Action::Boss1Action::Shoot)].get();

}

void Boss1StateMachine::Update(float deltaTime)
{
	m_currentState->Update(deltaTime);
}

void Boss1StateMachine::Draw()
{
	m_currentState->OnDraw();
}

void Boss1StateMachine::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{
	m_currentState->ResolveCollision(other, result, myData, otherData);
}

void Boss1StateMachine::End()
{

}

void Boss1StateMachine::ChangeState(Action::Boss1Action nextState)
{
	//指定されたステートと現在のステートが同じなら処理しない
	if (m_currentState->GetState() == nextState)return;
	//終了時の処理を実行
	m_currentState->Teardown();
	//ステートの変更
	m_currentState = m_stateList[static_cast<int>(nextState)].get();
	//開始時の処理を実行
	m_currentState->Setup();

}
