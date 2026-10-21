#pragma once
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"

/// <summary>
/// 死亡状態
/// </summary>
class Boss2StateDeath :public Boss2StateBase
{

public:


	Boss2StateDeath(EnemyBoss2& owner, Boss2StateMachine& stateMachine);
	~Boss2StateDeath()override = default;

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
	Boss2State GetState()override { return Boss2State::Death; }


};
