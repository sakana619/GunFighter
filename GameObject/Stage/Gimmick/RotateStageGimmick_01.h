#pragma once
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

#include<vector>
#include"../Utility/Vector3.h"

/// <summary>
/// ステージの決められた地点を回る弾
/// </summary>
class RotateStageGimmick_01 :public GimmickBase
{

public:

	RotateStageGimmick_01();
	RotateStageGimmick_01(std::vector<Vector3> waypoints);
	~RotateStageGimmick_01()override = default;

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
	/// State::Normalに変更
	/// </summary>
	void ChangeStateNormal();

	/// <summary>
	/// State::SpeedUpに変更
	/// </summary>
	void ChangeStateSpeedUp();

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

	Vector3 m_moveDirection;

	enum class State {
		Normal,
		SpeedUp,
		Max
	};

	State m_state;

	float m_elapsedSpeedUpSec;

};
