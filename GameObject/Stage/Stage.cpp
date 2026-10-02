#include "Stage.h"

#include<vector>
#include"../GameObject/Stage/Map/Map.h"

namespace {



}

Stage::Stage() :
	m_pMap(nullptr)
{
}

void Stage::BuildStage(int id, GameObjectManager* pGameObjectManager)
{
	if (!m_pMap)m_pMap = std::make_unique<Map>();

	m_pMap->BuildMap(id);

}

void Stage::End()
{

}
