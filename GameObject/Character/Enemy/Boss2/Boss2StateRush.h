#pragma once
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"

/// <summary>
/// 突進の攻撃
/// </summary>
class Boss2StateRush :public Boss2StateBase
{

public:

	Boss2StateRush(EnemyBoss2& owner, Boss2StateMachine& stateMachine);
	~Boss2StateRush()override = default;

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
	Boss2State GetState()override { return Boss2State::Rush; }

private:

	void UpdateCharge(float deltaTime);

	void UpdateRush(float deltaTime);

	void StartCharge();

private:

	bool m_isCharging;

	float m_chargeTimerSec;

	/// <summary>
	/// 突進角度
	/// </summary>
	float m_rushAngleRad;

	/// <summary>
	/// 突進角度の衝突検知用 (当たっていたらチャージに変更)
	/// </summary>
	Collision::Shape* m_rushAngleSensor;

};
