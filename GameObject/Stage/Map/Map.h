#pragma once
#include<memory>
#include<vector>

class MapObject;
class GameObjectManager;

class Map
{

public:

	Map();
	~Map();
	
	void Draw();

	void CheckCollision(GameObjectManager* pGameObjectMgr);

	void BuildMap(int id);

private:

	/// <summary>
	/// 管理するマップオブジェクト
	/// </summary>
	std::vector<std::unique_ptr<MapObject>>m_pObjects;

};
