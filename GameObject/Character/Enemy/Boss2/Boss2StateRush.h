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

	void StartCharge();

	enum class Direction {
		Invalid,
		Left,
		Right,
	};

	/// <summary>
	/// 法線ベクトルをDirectionに変換
	/// </summary>
	Direction ToDirectionByNormal(const Vector3 normal);

private:

	bool m_isCharging;

	float m_chargeTimerSec;

	/// <summary>
	/// 攻撃角度
	/// </summary>
	float m_rushAngleRad;


	/// <summary>
	/// 攻撃方向
	/// </summary>
	Direction m_rushDirection;

};
