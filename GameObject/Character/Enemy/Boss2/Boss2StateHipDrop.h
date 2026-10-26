#pragma once
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"

/// <summary>
/// 
/// </summary>
class Boss2StateHipDrop :public Boss2StateBase
{

public:

	Boss2StateHipDrop(EnemyBoss2& owner, Boss2StateMachine& stateMachine);
	~Boss2StateHipDrop()override = default;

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
	Boss2State GetState()override { return Boss2State::HipDrop; }

private:

	void ChangeStepJump();

	void GenerateShockwave();

private:

	enum class Step {
		Jump,
		Fall,
	};

	Step m_step;

	/// <summary>
	/// 攻撃回数
	/// </summary>
	int m_attackCount;

	/// <summary>
	/// ジャンプ位置
	/// </summary>
	Vector3 m_jumpPos;

};
