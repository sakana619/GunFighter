#pragma once
#include"../GameObject/Character/Enemy/Boss2/Boss2State.h"
#include"../GameObject/GameObject.h"

class EnemyBoss2;
class Boss2StateMachine;

class Boss2StateBase 
{

public:

	Boss2StateBase(EnemyBoss2& owner, Boss2StateMachine& stateMachine);
	virtual ~Boss2StateBase() = default;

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
	virtual Boss2State GetState() = 0;

	void UpdateMoveEffect(float deltaTime);

	void ResetElapsedTime() { m_elapsedTimeSec = 0.0f; }

protected:

	/// <summary>
	/// 使用者
	/// </summary>
	EnemyBoss2& m_owner;

	/// <summary>
	/// 
	/// </summary>
	Boss2StateMachine& m_stateMachine;

	/// <summary>
	/// 経過時間
	/// </summary>
	float m_elapsedTimeSec;

};