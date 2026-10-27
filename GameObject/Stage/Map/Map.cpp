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

	for (const auto& object : m_pObjects) {
		object->Draw();
	}

}

void Map::End()
{
	for (const auto& object : m_pObjects) {
		object->End();
	}

	for (auto& graph : m_graphHandles) {
		DeleteGraph(graph);
	}

}

void Map::CheckCollision(GameObjectManager* pGameObjectMgr)
{

	//空ならリターン
	if (pGameObjectMgr->GetObjcts().empty())return;

	for (const auto& mapObj : m_pObjects) {

		for (const auto& mapCollision : mapObj->GetCollisionData()) {

			if (!mapCollision.shape)continue;

			//オブジェクトとマップの当たり判定を調べる
			for (const auto& obj : pGameObjectMgr->GetObjcts()) {

				for (const auto& objCollision : obj->GetCollisionData()) {

					if (!objCollision.shape)continue;

					//衝突の判定
					auto result = objCollision.shape->CheckCollision(*mapCollision.shape);
					//衝突していなかったら処理しない
					if (!result.isHit)continue;
					//衝突結果を渡す
					obj->ResolveCollision(mapObj.get(), result, objCollision, mapCollision);

				}

			}

		}

	}

}

void Map::LoadMapGraph()
{
	//画像の読み込み
	m_graphHandles[static_cast<int>(MapTile::Block)] = LoadGraph(".\\Resource\\Map\\Block.png");

}

void Map::BuildMap(int id)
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
			auto createObject = std::make_unique<MapObject>(Data::Convert<MapTile>(mapCsv[y][x]), m_graphHandles[static_cast<int>(std::stoi(mapCsv[y][x]))]);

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
