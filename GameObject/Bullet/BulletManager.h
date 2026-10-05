#pragma once
#include"../GameObject/Bullet/BulletBase.h"

class CharacterBase;
class GameObjectManager;

/// <summary>
/// ’e‚ÌŠÇ—ƒNƒ‰ƒX
/// </summary>
class BulletManager
{

public:

	BulletManager();
	~BulletManager() = default;

	void Init(GameObjectManager* pGameObjectManager);
	void End();

	BulletBase* Shoot(const CharacterBase* ownerCharacter, const Vector3& spawnPos, float moveAngleRad);

	int GetActiveCount();

private:

	std::vector<BulletBase*>m_pBullts;

};
