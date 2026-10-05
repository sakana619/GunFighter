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
	Animation::Boss1Action GetState()override { return Animation::Boss1Action::Shoot; }

private:

	float m_IntervalTimerSec;

};
