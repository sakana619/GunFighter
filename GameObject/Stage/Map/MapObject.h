#pragma once
#include"../GameObject/GameObject.h"

class MapObject:public GameObject
{

public:

	MapObject(int graphHandle);
	~MapObject()override = default;

	void Init()override;
	void Update(float deltaTime)override {};
	void Draw()override;
	void End()override;

	void ResolveCollision(
		GameObject* other,
		const Collision::Result result,
		const CollisionData& myData,
		const CollisionData& otherData) 
	{};

private:

	/// <summary>
	/// ‰æ‘œ
	/// </summary>
	int m_graphHandle;

};
