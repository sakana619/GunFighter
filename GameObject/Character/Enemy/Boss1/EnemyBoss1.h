#pragma once
#include"../GameObject/Character/Enemy/EnemyBase.h"

class Boss1StateMachine;
struct BulletData;

class EnemyBoss1 :public EnemyBase
{

public:

	EnemyBoss1(Player* pPlayer, BulletManager* pBulletMgr);
	~EnemyBoss1()override = default;

	void Init()override;
	void Update(float deltaTime)override;
	void Draw()override;

	/// <summary>
	/// 衝突結果の解決を行う
	/// </summary>
	/// <param name="result"></param>
	/// <param name="myData"></param>
	/// <param name="otherData"></param>
	/// <param name="other"></param>
	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override;

	void Damage(int damage)override;

	/// <summary>
	/// アニメーションの再生
	/// </summary>
	/// <param name="playAnim"></param>
	void PlayAnimation(Animation::Boss1Animation playAnim);

	/// <summary>
	/// プレイヤーの取得
	/// </summary>
	/// <returns></returns>
	const Player* GetPlayer()const { return m_pPlayer; }

	/// <summary>
	/// 射撃処理
	/// </summary>
	/// <param name="bulletData"></param>
	/// <param name="spawnPos"></param>
	/// <param name="moveAngleRad"></param>
	void Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad);

	/// <summary>
	/// アニメーション再生中か取得
	/// </summary>
	/// <returns></returns>
	bool IsPlayingAnimation()const { return m_animController->GetIsPlaying(); }

	/// <summary>
	/// 再生中のアニメーション番号取得
	/// </summary>
	/// <returns></returns>
	int GetPlayAnimIndex()const { return m_animController->GetPlayingAnimIndex(); }

	/// <summary>
	/// 角度指定で方向を設定
	/// </summary>
	/// <param name="angleRad"></param>
	void SetDirectionFromAngle(float angleRad);

private:

	void InitAnimation();

private:

	std::unique_ptr<Boss1StateMachine>m_stateMachine;

};
