#pragma once
#include<memory>
#include<vector>

class MapObject;

class Map
{

public:

	Map();
	~Map() = default;

private:

	/// <summary>
	/// 管理するマップオブジェクト
	/// </summary>
	std::vector<std::unique_ptr<MapObject>>m_pObjects;

};
