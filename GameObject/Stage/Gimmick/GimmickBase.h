#pragma once
#include"../GameObject/GameObject.h"

class CharacterBase;
class Player;

/// <summary>
/// ステージギミックの基底クラス
/// </summary>
class GimmickBase :public GameObject
{

public:

	GimmickBase();
	virtual ~GimmickBase()override = default;

	virtual void Init()override = 0;
	virtual void Update(float deltaTime)override = 0;
	virtual void Draw()override = 0;
	virtual void End()override = 0;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override = 0;

	virtual void OnHitPlayer(Player* pPlayer, const CollisionData& playerCollisionData, const CollisionData& myData)override = 0;

protected:

	/// <summary>
	/// キャラクターとの衝突時の処理
	/// </summary>
	/// <param name="pHitCharacter"></param>
	virtual void HitToCharacter(CharacterBase* pHitCharacter, const CollisionData& characterCollisionData, const CollisionData& myData) = 0;

protected:

	/// <summary>
	/// 画像
	/// </summary>
	int m_graphHandle;

};
