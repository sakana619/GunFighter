#include "StageGimmick.h"
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

#include"../GameObject/Stage/Gimmick/GimmickData.h"
#include"../GameObject/Stage/Gimmick/PassableFloor_00.h"
#include"../GameObject/Stage/Gimmick/RotateStageGimmick_01.h"

#include<string>
#include"../Utility/Loader/DataLoader.h"

namespace {

	const char* const GIMMICK_DATA_FILE_PATH = ".\\Data\\Stage\\Gimmick\\Gimmick_";

}

StageGimmick::StageGimmick():
	m_pGimmickDataList(),
	m_pObjects()
{

	m_pGimmickDataList.emplace_back(std::make_unique<PassableFloor_00>());
	m_pGimmickDataList.emplace_back(std::make_unique<RotateStageGimmick_01>());

}

void StageGimmick::Draw()
{

}

void StageGimmick::End()
{

}

void StageGimmick::CheckCollision(GameObjectManager* pGameObjectMgr)
{

}

void StageGimmick::BuildGimmick(int id)
{

	auto data = DataLoader::LoadMasterData<GimmickData>(std::string(GIMMICK_DATA_FILE_PATH + std::to_string(id) + ".csv"));



}
