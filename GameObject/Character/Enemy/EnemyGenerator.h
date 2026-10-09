#pragma once

class GameObjectManager;
class BulletManager;

/// <summary>
/// “G‚Ì¶¬‚ğs‚¤ƒNƒ‰ƒX
/// </summary>
class EnemyGenerator
{

public:

	EnemyGenerator();
	~EnemyGenerator() = default;

	void GenerateEnemy(int id, GameObjectManager* pGameObjectManager, BulletManager* pBulletManager);

};
