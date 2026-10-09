#pragma once
#include"../GameObject/Bullet/BulletBase.h"

#include<vector>
#include"../Utility/Vector3.h"

/// <summary>
/// ステージの決められた地点を回る弾
/// </summary>
class StageSpinBullet :public BulletBase
{

public:

	StageSpinBullet();
	~StageSpinBullet()override = default;

	void Init()override;
	void Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override;

	Type GetType()const { return Type::StageSpin; }

private:

	int m_nextWaypoint;

	/// <summary>
	/// 回る地点
	/// </summary>
	std::vector<Vector3>m_waypoints;

};
