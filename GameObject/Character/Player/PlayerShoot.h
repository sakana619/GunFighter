#pragma once

#include"../Utility/Vector3.h"

class Player;
class BulletManager;
class PlayerUIMenu;

/// <summary>
/// プレイヤーの射撃を管理するクラス
/// </summary>
class PlayerShoot
{

public:

	PlayerShoot(BulletManager* pBullletManager, PlayerUIMenu* pPlayerUIMenu);
	~PlayerShoot() = default;

	/// <summary>
	/// 弾の発射処理を行う
	/// </summary>
	/// <param name="deltaTime"></param>
	/// <param name="pPlayer"></param>
	void Update(float deltaTime, Player* pPlayer);

private:

	/// <summary>
	/// 弾の管理クラス
	/// </summary>
	BulletManager* m_pBulletManager;

	/// <summary>
	/// カーソルの表示で使用する
	/// </summary>
	PlayerUIMenu* m_pUIMenu;

	/// <summary>
	/// 射撃間隔
	/// </summary>
	float m_shootTimerSec;

};
