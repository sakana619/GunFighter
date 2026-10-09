#pragma once
#include"../GameObject/Animation/Animation.h"

#include<array>
#include<memory>
#include"../GameObject/GameObject.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1State.h"

class EnemyBoss1;
class Boss1StateBase;

class Boss1StateMachine
{

public:

	Boss1StateMachine(EnemyBoss1& owner);
	~Boss1StateMachine();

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
	void ChangeState(Boss1State nextState);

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
	EnemyBoss1& m_owner;

	/// <summary>
	/// ステートを管理する配列
	/// </summary>
	std::array<std::unique_ptr<Boss1StateBase>, static_cast<int>(Animation::Boss1Animation::Max)>m_stateList;

	/// <summary>
	/// 現在のステート
	/// </summary>
	Boss1StateBase* m_currentState;

	/// <summary>
	/// 死亡処理が終了したか判定
	/// </summary>
	bool m_isFinishedDeathEffect;

};
