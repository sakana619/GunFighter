#include "Stage.h"

#include<vector>
#include"../GameObject/GameObjectManager.h"
#include"../GameObject/Stage/Gimmick/StageGimmick.h"
#include"../GameObject/Stage/Gimmick/GimmickBase.h"
#include"../GameObject/Stage/Map/Map.h"
#include"../GameObject/Stage/Map/MapObject.h"

namespace {



}

Stage::Stage() :
	m_pMap(nullptr),
	m_pStageGimmick(nullptr)
{
}

Stage::~Stage() = default;

void Stage::Draw()
{
	m_pMap->Draw();
}

void Stage::BuildStage(int id, GameObjectManager* pGameObjectManager)
{
	if (!m_pMap)m_pMap = std::make_unique<Map>();
	m_pMap->BuildMap(id, pGameObjectManager);

	if (!m_pStageGimmick)m_pStageGimmick = std::make_unique<StageGimmick>();
	m_pStageGimmick->BuildGimmick(id, pGameObjectManager);

}

void Stage::End()
{
	m_pMap->End();
}
