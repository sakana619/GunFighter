#pragma once
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

#include<vector>
#include"../Utility/Vector3.h"

/// <summary>
/// ステージの決められた地点を回る弾
/// </summary>
class RotateStateGimmick :public GimmickBase
{

public:

	RotateStateGimmick();
	RotateStateGimmick(std::vector<Vector3> waypoints);
	~RotateStateGimmick()override = default;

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

private:

	int m_nextWaypoint;

	/// <summary>
	/// 回る地点
	/// </summary>
	std::vector<Vector3>m_waypoints;

	/// <summary>
	/// 移動速度
	/// </summary>
	float m_speed;

};
