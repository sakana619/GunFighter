#pragma once
#include<memory>
#include<vector>
#include<array>
#include"../GameObject/Stage/Map/MapTile.h"

class MapObject;
class GameObjectManager;

class Map
{

public:

	Map();
	~Map();
	
	void Draw();
	void End();

	/// <summary>
	/// 画像の読み込みを行う
	/// </summary>
	void LoadMapGraph();

	/// <summary>
	/// マップの作成
	/// </summary>
	/// <param name="id"></param>
	void BuildMap(int id);

	const std::vector<std::unique_ptr<MapObject>>& GetObjects()const { return m_pObjects; }

private:

	/// <summary>
	/// 管理するマップオブジェクト
	/// </summary>
	std::vector<std::unique_ptr<MapObject>>m_pObjects;

	/// <summary>
	/// マップタイルの画像の配列
	/// </summary>
	std::array<int, static_cast<int>(MapTile::Max)>m_graphHandles;

	/// <summary>
	/// 背景の画像
	/// </summary>
	int m_bgGraphHandle;

};
