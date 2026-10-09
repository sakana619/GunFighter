#pragma once
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"

#include<vector>
#include<functional>

/// <summary>
/// 死亡の処理
/// </summary>
class Boss1StateDeath :public Boss1StateBase
{

public:

	Boss1StateDeath(EnemyBoss1& owner, Boss1StateMachine& stateMachine, std::function<void()> finishDeathEffect);
	~Boss1StateDeath()override = default;

	void Update(float deltaTime)override;
	void OnDraw()override;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const GameObject::CollisionData& myData,
		const GameObject::CollisionData& otherData)override {
	};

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
	Boss1State GetState()override { return Boss1State::Death; }

private:

	std::vector<int>m_effect;

	float m_effectMotionCounter;

	int m_effectMotionFrame;

	std::function<void()>m_finishDeathEffect;

};
