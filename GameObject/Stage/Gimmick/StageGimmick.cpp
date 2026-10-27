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

StageGimmick::StageGimmick() :
	m_pGimmickDataList(),
	m_pObjects()
{
	m_pGimmickDataList.emplace_back([]() {return std::make_unique<PassableFloor_00>(); });
	m_pGimmickDataList.emplace_back([]() {return std::make_unique<RotateStageGimmick_01>(); });

}

StageGimmick::~StageGimmick() = default;

void StageGimmick::Update(float deltaTIme)
{
	for (const auto& object : m_pObjects) {
		if (!object->IsActive())continue;
		object->Update(deltaTIme);

	}

}

void StageGimmick::Draw()
{
	for (const auto& object : m_pObjects) {
		if (!object->IsActive())continue;
		object->Draw();

	}

}

void StageGimmick::End()
{

	for (const auto& object : m_pObjects) {

		object->End();

	}

}

void StageGimmick::CheckCollision(GameObjectManager* pGameObjectMgr)
{

}

void StageGimmick::BuildGimmick(int id)
{

	auto masterData = DataLoader::LoadMasterData<GimmickData>(std::string(GIMMICK_DATA_FILE_PATH + std::to_string(id) + ".csv"));

	int gimmickCount = masterData.size();

	m_pObjects.reserve(gimmickCount);

	for (int i = 0; i < gimmickCount; i++) {

		GimmickData data = masterData[i];

		auto gimmick = m_pGimmickDataList[data.ID]();

		gimmick->Init();
		gimmick->SetPosition(Vector3(data.posX, data.posY, 0));

		m_pObjects.push_back(std::move(gimmick));

	}

}
