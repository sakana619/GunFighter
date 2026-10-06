#pragma once
#include"../GameObject/Character/Enemy/Boss1StateBase.h"

struct Vector3;

class Boss1StateShoot :public Boss1StateBase
{

public:

	Boss1StateShoot(EnemyBoss1& owner, Boss1StateMachine& stateMachine);
	~Boss1StateShoot()override = default;

	void Update(float deltaTime)override;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const GameObject::CollisionData& myData,
		const GameObject::CollisionData& otherData)override;

	/// <summary>
	/// 開始時の処理
	/// </summary>
	void Setup()override;

	/// <summary>
	/// 終了時の処理
	/// </summary>
	void Teardown()override;

	/// <summary>
	/// ステートの取得
	/// </summary>
	/// <returns></returns>
	Action::Boss1Action GetState()override { return Action::Boss1Action::Shoot; }

private:

	/// <summary>
	/// 移動更新処理
	/// </summary>
	/// <param name="deltaTime"></param>
	/// <param name="ownerPos"></param>
	void UpdateMove(float deltaTime, const Vector3& ownerPos);

	/// <summary>
	/// 射撃更新処理
	/// </summary>
	/// <param name="deltaTime"></param>
	/// <param name="ownerPos"></param>
	void UpdateShoot(float deltaTime, const Vector3& ownerPos);

	/// <summary>
	/// 次に向かう地点に着いているか取得
	/// </summary>
	/// <param name="ownerPos"></param>
	/// <returns></returns>
	bool IsArrivedNextPoint(const Vector3& ownerPos);

private:

	/// <summary>
	/// 射撃間隔のタイマー
	/// </summary>
	float m_IntervalTimerSec;

	/// <summary>
	/// 次に移動する地点
	/// </summary>
	int m_nextMovePointIndex;

};
