#include "Boss2StateMachine.h"
#include"../GameObject/Animation/Animation.h"
#include<array>
#include<memory>

#include<DxLib.h>
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateShoot.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateRush.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateHipDrop.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateDeath.h"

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
	m_stateList[static_cast<int>(Boss2State::Rush)] = std::make_unique<Boss2StateRush>(m_owner, *this);
	m_stateList[static_cast<int>(Boss2State::HipDrop)] = std::make_unique<Boss2StateHipDrop>(m_owner, *this);
	m_stateList[static_cast<int>(Boss2State::Death)] = std::make_unique<Boss2StateDeath>(m_owner, *this);

	m_currentState = m_stateList[static_cast<int>(Boss2State::Shoot)].get();

}

void Boss2StateMachine::Update(float deltaTime)
{
	m_currentState->Update(deltaTime);
}

void Boss2StateMachine::Draw()
{
	m_currentState->OnDraw();
}

void Boss2StateMachine::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{
	m_currentState->ResolveCollision(other, result, myData, otherData);
}

void Boss2StateMachine::End()
{

	for (auto& state : m_stateList) {
		state->End();
	}

	m_currentState = nullptr;

}

void Boss2StateMachine::ChangeState(Boss2State nextState)
{

	//指定されたステートと現在のステートが同じなら処理しない
	if (m_currentState->GetState() == nextState)return;
	//終了時の処理を実行
	m_currentState->Teardown();
	//タイマーのリセット
	m_currentState->ResetElapsedTime();
	//ステートの変更
	m_currentState = m_stateList[static_cast<int>(nextState)].get();
	//開始時の処理を実行
	m_currentState->Setup();

}

void Boss2StateMachine::ChangeRandomAttackState()
{

	//現在のステートID
	int currentStateIndex = static_cast<int>(m_currentState->GetState());

	while (true) {
		//新しいステートを取得
		int newStateIndex = GetRand(static_cast<int>(Boss2State::Max) - 1);
		//同じステートなら処理しない
		if (newStateIndex == currentStateIndex)continue;
		//Boss2Stateにキャスト
		Boss2State newState = static_cast<Boss2State>(newStateIndex);
		//攻撃のステートならtrue
		bool isAttackState = newState != Boss2State::Death && newState != Boss2State::Max;
		//攻撃ステートでなければ処理しない
		if (!isAttackState)continue;
		//ステートの変更
		ChangeState(newState);
		//処理を終了
		break;
	}


}

bool Boss2StateMachine::IsFinishedDeathEffect()
{
	return m_isFinishedDeathEffect;
}
