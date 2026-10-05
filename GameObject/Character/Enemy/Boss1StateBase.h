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
	virtual void Load() = 0;

	/// <summary>
	/// 終了時の処理
	/// </summary>
	virtual void Clear() = 0;

	/// <summary>
	/// ステートの取得
	/// </summary>
	/// <returns></returns>
	virtual Animation::Boss1Action GetState() = 0;

protected:

	/// <summary>
	/// 使用者
	/// </summary>
	EnemyBoss1& m_owner;

	Boss1StateMachine& m_stateMachine;

};
