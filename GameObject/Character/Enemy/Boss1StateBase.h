#pragma once
#include"../GameObject/Animation/Animation.h"

class EnemyBoss1;
class Boss1StateMachine;

/// <summary>
/// ボス1のステートの基底クラス
/// </summary>
class Boss1StateBase
{

public:

	Boss1StateBase(EnemyBoss1& owner, Boss1StateMachine& stateMachine);
	virtual ~Boss1StateBase() = default;

	virtual void Update(float deltaTime) = 0;

	/// <summary>
	/// 開始時の処理
	/// </summary>
	virtual void Setup() = 0;

	/// <summary>
	/// 終了時の処理
	/// </summary>
	virtual void Teardown() = 0;

	/// <summary>
	/// ステートの取得
	/// </summary>
	/// <returns></returns>
	virtual Action::Boss1Action GetState() = 0;

protected:

	/// <summary>
	/// 使用者
	/// </summary>
	EnemyBoss1& m_owner;

	/// <summary>
	/// 
	/// </summary>
	Boss1StateMachine& m_stateMachine;

	/// <summary>
	/// 経過時間
	/// </summary>
	float m_elapsedTimeSec;

};
