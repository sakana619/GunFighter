#pragma once
#include"../GameObject/GameObject.h"

#include<type_traits>
#include"../GameObject/Character/Character.h"

/// <summary>
/// ƒoƒŠƒA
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

private:

	Character::Type m_owner;

};
