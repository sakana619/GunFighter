#pragma once
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"

namespace Collision {
	class Shape;
}

/// <summary>
/// 1番目の敵のジャンプ攻撃
/// </summary>
class Boss1StateJump :public Boss1StateBase
{

public:

	Boss1StateJump(EnemyBoss1& owner, Boss1StateMachine& stateMachine);
	~Boss1StateJump()override = default;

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
	Boss1State GetState()override { return Boss1State::Jump; }

private:

	/// <summary>
	/// プレイヤー狙い状態の更新処理
	/// </summary>
	/// <param name="deltaTime"></param>
	/// <param name="ownerPos"></param>
	/// <param name="playerPos"></param>
	void UpdateAimForPlayer(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos);

	/// <summary>
	/// 攻撃状態の更新処理
	/// </summary>
	/// <param name="deltaTime"></param>
	/// <param name="ownerPos"></param>
	/// <param name="playerPos"></param>
	void UpdateAttack(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos);

	void UpdateSearchAscent(float deltaTime);

	void UpdateAscent(float deltaTime, const Vector3& ownerPos);

	/// <summary>
	/// 狙い状態に変更
	/// </summary>
	void ChangeStateAim();

	void ChangeStateSearchAscent();

private:

	/// <summary>
	/// 行動の状態
	/// </summary>
	enum class State {
		Aim,			//プレイヤーの位置狙う
		Attack,			//Aimで決めた位置を攻撃
		SearchAscent,	//攻撃位置までの上昇角度を探す
		Ascent,			//攻撃位置に上昇する
	};

	/// <summary>
	/// 現在の行動
	/// </summary>
	State m_state;

	/// <summary>
	/// 攻撃待機時間のタイマー
	/// </summary>
	float m_attackWaitTimer;

	/// <summary>
	/// 攻撃した回数
	/// </summary>
	int m_attackedCount;

	/// <summary>
	/// 上昇角度
	/// </summary>
	float m_ascentAngleRad;

	/// <summary>
	/// 攻撃位置までの上昇角度を探すセンサーコリジョン
	/// </summary>
	Collision::Shape* m_pAscentSearchCollision;

	/// <summary>
	/// 上昇位置
	/// </summary>
	Vector3 m_ascentPos;

};
