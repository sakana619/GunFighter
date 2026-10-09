#pragma once
#include"../GameObject/Character/CharacterBase.h"

#include"../GameObject/Character/Enemy/EnemyData.h"

class Player;
class BulletManager;

/// <summary>
/// 敵の規定クラス
/// </summary>
class EnemyBase :public CharacterBase
{

public:

	EnemyBase(Player* pPlayer, BulletManager* pBulletMgr);
	virtual ~EnemyBase()override = default;

	virtual void Init()override = 0;
	virtual void Update(float deltaTime)override = 0;
	virtual void Draw()override = 0;
	virtual void End()override;

	/// <summary>
	/// 衝突結果の解決を行う
	/// </summary>
	/// <param name="result"></param>
	/// <param name="myData"></param>
	/// <param name="otherData"></param>
	/// <param name="other"></param>
	virtual void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override = 0;

	virtual void Damage(int damage, Vector3 knockDirection = Vector3::Zero) = 0;

	Character::Type GetCharacterType()const override { return Character::Type::Enemy; }

	virtual bool IsFinishedDeathEffect() = 0;

	/// <summary>
	/// 敵のデータを取得
	/// </summary>
	/// <returns></returns>
	const EnemyData& GetEnemyData()const { return m_data; }

protected:

	EnemyData m_data;

	Player* m_pPlayer;

	BulletManager* m_pBulletMgr;

};
