#pragma once
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"

struct Vector3;

/// <summary>
/// 1番目の敵のジャンプ攻撃
/// </summary>
class Boss1StateJump :public Boss1StateBase
{

public:

	Boss1StateJump(EnemyBoss1& owner, Boss1StateMachine& stateMachine);
	~Boss1StateJump()override = default;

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
	Boss1State GetState()override { return Boss1State::Jump; }

private:

	void UpdateAimForPlayer(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos);

	void UpdateAttack(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos);


private:

	enum class State {
		AimForPlayer,
		Attack,
	};

	State m_state;

	float m_attackWaitTimer;

};
