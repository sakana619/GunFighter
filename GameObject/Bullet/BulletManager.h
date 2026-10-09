#pragma once
#include"../GameObject/Bullet/BulletBase.h"

class CharacterBase;
class GameObjectManager;

/// <summary>
/// 弾の管理クラス
/// </summary>
class BulletManager
{

public:

	BulletManager();
	~BulletManager() = default;

	void Init(GameObjectManager* pGameObjectManager);
	void End();

	/// <summary>
	/// 弾の発射処理
	/// </summary>
	/// <param name="bulletData"></param>
	/// <param name="spawnPos"></param>
	/// <param name="moveAngleRad"></param>
	/// <returns></returns>
	BulletBase* Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad);

	/// <summary>
	/// 弾の発射処理
	/// </summary>
	/// <param name="bulletData"></param>
	/// <param name="spawnPos"></param>
	/// <param name="moveAngleRad"></param>
	/// <returns></returns>
	BulletBase* Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad, BulletBase::Type type);

	/// <summary>
	/// アクティブ状態の弾の数を取得
	/// </summary>
	/// <returns></returns>
	int GetActiveCount();

private:

	/// <summary>
	/// 管理している弾
	/// </summary>
	std::vector<BulletBase*>m_pBullts;

};
