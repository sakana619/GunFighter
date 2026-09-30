#pragma once
#include"../GameObject/Gimmick/GimmickBase.h"

/// <summary>
/// 通り抜け可能な床
/// </summary>
class PassableFloor :public GimmickBase
{

public:

	PassableFloor();
	~PassableFloor()override = default;

	void Init()override;
	void Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override;

private:

	void HitToCharacter(CharacterBase* pHitCharacter)override;

	void CheckHitToIgnoreCollision();

private:

	/// <summary>
	/// 無効にするコリジョンリスト
	/// </summary>
	std::vector<Collision::Shape*>m_ignoreCollisionList;

};
