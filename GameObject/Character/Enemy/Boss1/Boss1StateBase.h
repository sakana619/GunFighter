#pragma once
#include"../GameObject/Animation/Animation.h"
#include"../GameObject/GameObject.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1State.h"

#include<vector>

class EnemyBoss1;
class Boss1StateMachine;

namespace Collision {
	struct Result;
}

/// <summary>
/// ボス1のステートの基底クラス
/// </summary>
class Boss1StateBase
{

public:

	Boss1StateBase(EnemyBoss1& owner, Boss1StateMachine& stateMachine);
	virtual ~Boss1StateBase() = default;

	virtual void Update(float deltaTime) = 0;
	virtual void OnDraw() {};
	virtual void End() {};

	/// <summary>
	/// 衝突判定の解消を行う
	/// </summary>
	/// <param name="other"></param>
	/// <param name="result"></param>
	/// <param name="myData"></param>
	/// <param name="otherData"></param>
	virtual void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const GameObject::CollisionData& myData,
		const GameObject::CollisionData& otherData) = 0;

	/// <summary>
	/// 開始時の処理
	/// </summary>
	virtual void Setup() = 0;

	/// <summary>
	/// 終了時の処理
	/// </summary>
	virtual void Teardown() = 0;

	/// <summary>
	/// ステートの取得
	/// </summary>
	/// <returns></returns>
	virtual Boss1State GetState() = 0;

	void UpdateMoveEffect(float deltaTime);

	void ResetElapsedTime() { m_elapsedTimeSec = 0.0f; }

protected:

	/// <summary>
	/// 使用者
	/// </summary>
	EnemyBoss1& m_owner;

	/// <summary>
	/// 
	/// </summary>
	Boss1StateMachine& m_stateMachine;

	/// <summary>
	/// 経過時間
	/// </summary>
	float m_elapsedTimeSec;

	static std::vector<int>m_moveEffect;

	float m_effectMotionCounter;

	int m_effectMotionFrame;

};
