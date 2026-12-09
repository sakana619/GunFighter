#include "Boss1StateMachine.h"
#include"../GameObject/Animation/Animation.h"
#include<array>
#include<memory>

#include<DxLib.h>
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateShoot.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateJump.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateTeleportAttack.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateDeath.h"

Boss1StateMachine::Boss1StateMachine(EnemyBoss1& owner) :
	m_owner(owner),
	m_stateList(),
	m_currentState(nullptr),
	m_isFinishedDeathEffect(false)
{
}

Boss1StateMachine::~Boss1StateMachine()
{
}

void Boss1StateMachine::Init()
{
	//各ステートのインスタンス生成
	m_stateList[static_cast<int>(Boss1State::Shoot)] = std::make_unique<Boss1StateShoot>(m_owner, *this);
	m_stateList[static_cast<int>(Boss1State::Jump)] = std::make_unique<Boss1StateJump>(m_owner, *this);
	m_stateList[static_cast<int>(Boss1State::TeleportAttack)] = std::make_unique<Boss1StateTeleportAttack>(m_owner, *this);
	m_stateList[static_cast<int>(Boss1State::Death)] = std::make_unique<Boss1StateDeath>(m_owner, *this, [this]() {m_isFinishedDeathEffect = true; });
	//最初のステートのセット
	m_currentState = m_stateList[static_cast<int>(Boss1State::Shoot)].get();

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
	
	for (auto& state : m_stateList) {
		state->End();
	}

}

void Boss1StateMachine::ChangeState(Boss1State nextState)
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

void Boss1StateMachine::ChangeRandomAttackState()
{
	//現在のステートID
	int currentStateIndex = static_cast<int>(m_currentState->GetState());

	while (true) {
		//新しいステートを取得
		int newStateIndex = GetRand(static_cast<int>(Boss1State::Max) - 1);
		//同じステートなら処理しない
		if (newStateIndex == currentStateIndex)continue;
		//Boss1Stateにキャスト
		Boss1State newState = static_cast<Boss1State>(newStateIndex);
		//攻撃のステートならtrue
		bool isAttackState = newState != Boss1State::Death && newState != Boss1State::Max;
		//攻撃ステートでなければ処理しない
		if (!isAttackState)continue;
		//ステートの変更
		ChangeState(newState);
		//処理を終了
		break;
	}

}

bool Boss1StateMachine::IsFinishedDeathEffect()
{
	return m_isFinishedDeathEffect;
}
