#include "Map.h"
#include"../GameObject/Stage/Map/MapObject.h"

#include"../Utility/Loader/LoadData.h"
#include"../Utility/Loader/DataConvert.h"

namespace {

	const char* const MAP_DATA_FILE_PATH = ".\\Data\\Stage\\Map_";

}

Map::Map()
{
}

Map::~Map() = default;

void Map::BuildMap(int id)
{
	//ファイルパスの作成
	std::string filePath = MAP_DATA_FILE_PATH + std::to_string(id) + ".csv";
	//データの読み込み
	auto mapCsv = Data::LoadRaw(filePath);
	//Xのマップサイズ
	int mapSizeX = mapCsv.size();
	//要素数の確保
	m_pObjects.reserve(mapSizeX * mapCsv[mapSizeX - 1].size());

	for (int x = 0; x < mapCsv.size(); x++) {
		for (int y = 0; y < mapCsv[x].size(); y++) {
			//マップオブジェクトの追加
			m_pObjects.push_back(std::make_unique<MapObject>(Data::Convert<MapTile>(mapCsv[x][y])));

		}
	}

}
