#pragma once

#include<array>
#include<memory>
#include"../GameObject/Animation/Animation.h"
#include"../GameObject/GameObject.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2State.h"

class EnemyBoss2;
class Boss2StateBase;

class Boss2StateMachine
{

public:

	Boss2StateMachine(EnemyBoss2& owner);
	~Boss2StateMachine();

	void Init();
	void Update(float deltaTime);
	void Draw();

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const GameObject::CollisionData& myData,
		const GameObject::CollisionData& otherData);

	void End();

	/// <summary>
	/// ステートの変更
	/// </summary>
	/// <param name="nextState"></param>
	void ChangeState(Boss2State nextState);

	/// <summary>
	/// ランダムで攻撃ステートに変更 (現在のステートは含まれない)
	/// </summary>
	void ChangeRandomAttackState();

	/// <summary>
	/// 
	/// </summary>
	/// <returns></returns>
	bool IsFinishedDeathEffect();

private:

	/// <summary>
	/// 使用者
	/// </summary>
	EnemyBoss2& m_owner;

	/// <summary>
	/// ステートを管理する配列
	/// </summary>
	std::array<std::unique_ptr<Boss2StateBase>, static_cast<int>(Boss2State::Max)>m_stateList;

	/// <summary>
	/// 現在のステート
	/// </summary>
	Boss2StateBase* m_currentState;

	/// <summary>
	/// 死亡処理が終了したか判定
	/// </summary>
	bool m_isFinishedDeathEffect;

};
