#pragma once
#include"../GameObject/Character/Enemy/EnemyBase.h"

class Boss1StateMachine;

class EnemyBoss1 :public EnemyBase
{

public:

	EnemyBoss1(Player* pPlayer, BulletManager* pBulletMgr);
	~EnemyBoss1()override = default;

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

	void Damage(int damage)override;

	void PlayAnimation(Animation::Boss1Animation playAnim);

	const Player* GetPlayer()const { return m_pPlayer; }

	BulletManager* GetBulletManager()const { return m_pBulletMgr; }

	const AnimationController* GetAnimController()const { return m_animController.get(); }

	void SetDirectionFromAngle(float angleRad);

private:

	void InitAnimation();

private:

	std::unique_ptr<Boss1StateMachine>m_stateMachine;

};
