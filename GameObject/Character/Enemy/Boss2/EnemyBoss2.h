#pragma once
#include"../GameObject/Character/Enemy/EnemyBase.h"

struct BulletData;

class EnemyBoss2 :public EnemyBase
{

public:

	EnemyBoss2(Player* pPlayer, BulletManager* pBulletMgr, GameMainMenu* pGameMainMenu);
	~EnemyBoss2()override = default;

	void Init()override;
	void Update(float deltaTime)override;
	void Draw()override;

	/// <summary>
	/// Õ“ËŒ‹‰Ê‚Ì‰ğŒˆ‚ğs‚¤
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

	void Damage(int damage, Vector3 knockDirection = Vector3::Zero)override;

	bool IsFinishedDeathEffect()override;


};
