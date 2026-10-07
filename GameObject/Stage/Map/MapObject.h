#pragma once
#include"../GameObject/GameObject.h"

#include"../GameObject/Stage/Map/MapTile.h"

class MapObject:public GameObject
{

public:

	MapObject(MapTile tile, int graphHandle);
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
	/// ©g‚Ìƒ^ƒCƒ‹
	/// </summary>
	MapTile m_tile;

	/// <summary>
	/// ‰æ‘œ
	/// </summary>
	int m_graphHandle;

};
