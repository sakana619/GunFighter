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

	void Shoot(const CharacterBase* ownerCharacter, float moveAngleRad);

private:

	std::vector<std::unique_ptr<BulletBase>>m_pBullts;

};
