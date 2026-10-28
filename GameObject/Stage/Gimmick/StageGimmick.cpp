#include "StageGimmick.h"
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

#include"../GameObject/Stage/Gimmick/GimmickData.h"
#include"../GameObject/Stage/Gimmick/PassableFloor_00.h"
#include"../GameObject/Stage/Gimmick/RotateStageGimmick_01.h"
#include"../GameObject/Stage/Gimmick/BarrierGeneratorGimmick_02.h"

#include<cassert>
#include<string>
#include"../GameObject/GameObjectManager.h"
#include"../Utility/Loader/DataLoader.h"

namespace {

	const char* const GIMMICK_DATA_FILE_PATH = ".\\Data\\Stage\\Gimmick\\Gimmick_";

}

StageGimmick::StageGimmick() :
	m_pObjects()
{
	m_createGimmick.emplace_back([](GameObjectManager* pGameObjectManager) {return pGameObjectManager->CreateObject<PassableFloor_00>(); });
	m_createGimmick.emplace_back([](GameObjectManager* pGameObjectManager) {return pGameObjectManager->CreateObject<RotateStageGimmick_01>(); });
	m_createGimmick.emplace_back([](GameObjectManager* pGameObjectManager) {return pGameObjectManager->CreateObject<BarrierGeneratorGimmick_02>(); });
}

StageGimmick::~StageGimmick() = default;

void StageGimmick::BuildGimmick(int stageID, GameObjectManager* pGameObjectManager)
{
	//csvのデータを取得
	auto masterData = DataLoader::LoadMasterData<GimmickData>(std::string(GIMMICK_DATA_FILE_PATH + std::to_string(stageID) + ".csv"));
	//ギミックの数を取得
	int gimmickCount = masterData.size();
	//要素の確保
	m_pObjects.reserve(gimmickCount);

	for (int i = 0; i < gimmickCount; i++) {

		GimmickData data = masterData[i];

		//範囲外チェック
		if (data.ID >= m_createGimmick.size()) {
			assert(false && "ギミックのIDが不正");
			continue;
		}

		//ギミックの生成
		GimmickBase* gimmick = m_createGimmick[data.ID](pGameObjectManager);

		//座標を設定
		gimmick->SetPosition(Vector3(data.posX, data.posY, 0));
		//管理下に追加
		m_pObjects.push_back(std::move(gimmick));

	}

}
