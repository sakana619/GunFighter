#pragma once
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

/// <summary>
/// ボスのバリアを生成するギミック
/// </summary>
class BarrierGeneratorGimmick_02: public GimmickBase
{

public:

	BarrierGeneratorGimmick_02();
	~BarrierGeneratorGimmick_02()override = default;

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

	void OnHitPlayer(Player* pPlayer, const CollisionData& playerCollisionData, const CollisionData& myData)override {};

	void HitToCharacter(CharacterBase* pHitCharacter, const CollisionData& characterCollisionData, const CollisionData& myData)override {};

private:

	int m_hp;

};
