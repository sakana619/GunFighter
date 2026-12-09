#pragma once
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"

/// <summary>
/// 射撃攻撃 3回発射を複数回行う
/// </summary>
class Boss2StateShoot:public Boss2StateBase
{

public:

	Boss2StateShoot(EnemyBoss2& owner, Boss2StateMachine& stateMachine);
	~Boss2StateShoot()override = default;

	void Update(float deltaTime)override;
	void OnDraw()override;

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
	Boss2State GetState()override { return Boss2State::Shoot; }

private:

	/// <summary>
	/// 射撃のタイマー
	/// </summary>
	float m_shootTimer;

	/// <summary>
	/// 射撃回数
	/// </summary>
	int m_shootCount;

};
