#pragma once
#include"../GameObject/GameObject.h"

#include<array>
#include"../GameObject/Character/Character.h"

/// <summary>
/// バリア
/// </summary>
class Barrier :public GameObject
{

public:

	Barrier(Character::Type owner, float radius);
	~Barrier()override = default;

	void Init()override;
	void Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData)override;

	void Activate();

	void Deactivate();

private:

	/// <summary>
	/// 使用者
	/// </summary>
	Character::Type m_owner;

	float m_radius;

	static constexpr int GRAPH_FRAME_CONUT = 30;

	/// <summary>
	/// 画像
	/// </summary>
	std::array<int, GRAPH_FRAME_CONUT>m_graphHandleList;

	int m_graphFrame;

	float m_graphChangeTimerSec;

};
