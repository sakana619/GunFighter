#pragma once
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

/// <summary>
/// 通り抜け可能な床
/// </summary>
class PassableFloor_00 :public GimmickBase
{

public:

	PassableFloor_00();
	~PassableFloor_00()override = default;

	void Init()override;
	void Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override;

	void OnHitPlayer(Player* pPlayer, const CollisionData& playerCollisionData, const CollisionData& myData)override;

private:

	void HitToCharacter(CharacterBase* pHitCharacter, const CollisionData& characterCollisionData, const CollisionData& myData)override;

	/// <summary>
	/// 無効コリジョンリストと自身のコリジョンのが当たっているかチェック
	/// </summary>
	void CheckHitToIgnoreCollision();

private:

	/// <summary>
	/// 無効にするコリジョンリスト
	/// </summary>
	std::vector<Collision::Shape*>m_ignoreCollisionList;

};
