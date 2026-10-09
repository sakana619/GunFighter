#pragma once

class GameObjectManager;
class BulletManager;
class EnemyBase;

/// <summary>
/// “G‚Ì¶¬‚ğs‚¤ƒNƒ‰ƒX
/// </summary>
class EnemyManager
{

public:

	EnemyManager();
	~EnemyManager() = default;

	void GenerateEnemy(int id, GameObjectManager* pGameObjectManager, BulletManager* pBulletManager);

	bool IsFinishedDeathEffect()const;

private:

	EnemyBase* m_generateEnemy;

};
