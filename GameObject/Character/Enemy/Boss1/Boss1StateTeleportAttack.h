#pragma once
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"

#include<vector>
#include<memory>

class AnimationController;

/// <summary>
/// 瞬間移動の攻撃
/// </summary>
class Boss1StateTeleportAttack :public Boss1StateBase
{

public:

	Boss1StateTeleportAttack(EnemyBoss1& owner, Boss1StateMachine& stateMachine);
	~Boss1StateTeleportAttack()override = default;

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
	Boss1State GetState()override { return Boss1State::TeleportAttack; }

private:

	void UpdateCharge(float deltaTime);

	void UpdateAttack(float deltaTime);

	void UpdateAnimation(float deltaTime);

	void ChangeStateCharge();

private:

	enum class State {
		Charge,
		Attack,
	};

	State m_state;

	/// <summary>
	/// 移動先の座標
	/// </summary>
	Vector3 m_teleportPos;

	/// <summary>
	/// チャージの経過時間
	/// </summary>
	float m_chargeElapsedSec;

	std::vector<int>m_moveEffect;

	float m_effectMotionCounter;

	int m_effectMotionFrame;

};
