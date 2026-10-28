#include "Map.h"
#include"../GameObject/Stage/Map/MapObject.h"

#include<DxLib.h>
#include<string>
#include"../GameObject/Stage/Map/MapData.h"
#include"../GameObject/GameObjectManager.h"
#include"../System/Game.h"
#include"../Utility/Loader/LoadData.h"
#include"../Utility/Loader/DataConvert.h"

namespace {

	const char* const MAP_DATA_FILE_PATH = ".\\Data\\Stage\\Map\\Map_";

	const char* const BACKGROUND_FILE_PATH = ".\\Resource\\Map\\BackGround\\BackGround_";

}

Map::Map() :
	m_pObjects(),
	m_graphHandles(),
	m_bgGraphHandle(-1)
{
	//画像の読み込み
	LoadMapGraph();
}

Map::~Map() = default;

void Map::Draw()
{

	if (m_bgGraphHandle != -1) {
		DrawExtendGraph(0, 0, Game::kScreenWidth, Game::kScreenHeight, m_bgGraphHandle, TRUE);
	}

}

void Map::End()
{

	for (auto& graph : m_graphHandles) {
		if (graph == -1)continue;
		DeleteGraph(graph);
	}

	if (m_bgGraphHandle == -1)DeleteGraph(m_bgGraphHandle);

}

void Map::LoadMapGraph()
{
	//画像の読み込み
	m_graphHandles[static_cast<int>(MapTile::Block)] = LoadGraph(".\\Resource\\Map\\Block.png");

}

void Map::BuildMap(int id, GameObjectManager* pGameObjectManager)
{
	//ファイルパスの作成
	std::string filePath = MAP_DATA_FILE_PATH + std::to_string(id) + ".csv";
	//データの読み込み
	auto mapCsv = Data::LoadRaw(filePath);
	//Xのマップサイズ
	int mapSizeY = mapCsv.size();
	//要素数の確保
	m_pObjects.reserve(mapSizeY * mapCsv[mapSizeY - 1].size());

	for (int y = 0; y < mapSizeY; y++) {
		for (int x = 0; x < mapCsv[y].size(); x++) {
			//オブジェクトの生成
			auto createObject = pGameObjectManager->CreateObject<MapObject>(Data::Convert<MapTile>(mapCsv[y][x]), m_graphHandles[static_cast<int>(std::stoi(mapCsv[y][x]))]);

			float mapHarfSize = MapData::MAP_OBJECT_SIZE * 0.5f;

			//オブジェクトの座標を設定
			Vector3 position = { x * MapData::MAP_OBJECT_SIZE + mapHarfSize,y * MapData::MAP_OBJECT_SIZE + mapHarfSize,0.0f };
			//初期化
			createObject->Init();
			//座標の設定
			createObject->SetPosition(position);
			//マップオブジェクトの追加
			m_pObjects.push_back(std::move(createObject));

		}
	}

	//背景の読み込み
	m_bgGraphHandle = LoadGraph(std::string(BACKGROUND_FILE_PATH + std::to_string(id) + ".png").c_str());

}
