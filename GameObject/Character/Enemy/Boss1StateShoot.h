#pragma once
#include"../GameObject/Character/Enemy/Boss1StateBase.h"

class Boss1StateShoot :public Boss1StateBase
{

public:

	Boss1StateShoot(EnemyBoss1& owner, Boss1StateMachine& stateMachine);
	~Boss1StateShoot()override = default;

	void Update(float deltaTime)override;

	/// <summary>
	/// 開始時の処理
	/// </summary>
	void Load()override;

	/// <summary>
	/// 終了時の処理
	/// </summary>
	void Clear()override;

	/// <summary>
	/// ステートの取得
	/// </summary>
	/// <returns></returns>
	Action::Boss1Action GetState()override { return Action::Boss1Action::Shoot; }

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
