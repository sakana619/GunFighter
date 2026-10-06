#pragma once
#include"../GameObject/Character/Enemy/Boss1StateBase.h"

/// <summary>
/// 1番目の敵のジャンプ攻撃
/// </summary>
class Boss1StateJump :public Boss1StateBase
{

public:

	Boss1StateJump(EnemyBoss1& owner, Boss1StateMachine& stateMachine);
	~Boss1StateJump()override = default;

	void Update(float deltaTime)override;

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
	Action::Boss1Action GetState()override { return Action::Boss1Action::Jump; }

private:

	enum class State {
		AimForPlayer,
		Attack,
	};

	State m_state;

};
