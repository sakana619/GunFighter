#pragma once

class GameObjectManager;
class BulletManager;
class EnemyBase;
class GameMainMenu;

/// <summary>
/// 敵の生成を行うクラス
/// </summary>
class EnemyGenerator
{

public:

	EnemyGenerator();
	~EnemyGenerator() = default;

	/// <summary>
	/// ID指定の敵の生成
	/// </summary>
	/// <param name="id"></param>
	/// <param name="pGameObjectManager"></param>
	/// <param name="pBulletManager"></param>
	/// <param name="pGameMainMenu"></param>
	/// <returns></returns>
	EnemyBase* GenerateEnemy(int id, GameObjectManager* pGameObjectManager, BulletManager* pBulletManager, GameMainMenu* pGameMainMenu);

};
