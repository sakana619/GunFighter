#pragma once

class GameObjectManager;
class BulletManager;
class EnemyBase;
class GameMainMenu;

/// <summary>
/// “G‚Ì¶¬‚ğs‚¤ƒNƒ‰ƒX
/// </summary>
class EnemyGenerator
{

public:

	EnemyGenerator();
	~EnemyGenerator() = default;

	EnemyBase* GenerateEnemy(int id, GameObjectManager* pGameObjectManager, BulletManager* pBulletManager, GameMainMenu* pGameMainMenu);

};
