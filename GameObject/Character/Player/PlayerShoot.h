#pragma once

#include"../Utility/Vector3.h"

class Player;
class BulletManager;

/// <summary>
/// プレイヤーの射撃を管理するクラス
/// </summary>
class PlayerShoot
{

public:

	PlayerShoot(BulletManager* pBulletMgr);
	~PlayerShoot() = default;

	/// <summary>
	/// 弾の発射処理を行う
	/// </summary>
	/// <param name="deltaTime"></param>
	/// <param name="pPlayer"></param>
	void Update(float deltaTime, Player* pPlayer);

	/// <summary>
	/// 描画を行う
	/// </summary>
	/// <param name="pPlayer"></param>
	void Draw(Player* pPlayer);

private:

	/// <summary>
	/// 弾の管理クラス
	/// </summary>
	BulletManager* m_pBulletManager;

	/// <summary>
	/// 射撃間隔
	/// </summary>
	float m_shootTimerSec;

	/// <summary>
	/// 射撃の目標の座標
	/// </summary>
	Vector3 m_targetPoint;

};
