#include "Stage.h"

#include<vector>
#include"../GameObject/Stage/Map/Map.h"

namespace {



}

Stage::Stage() :
	m_pMap(nullptr)
{
}

Stage::~Stage() = default;

void Stage::Draw()
{
	m_pMap->Draw();
}

void Stage::CheckCollision(GameObjectManager* pGameObjectMgr)
{
	m_pMap->CheckCollision(pGameObjectMgr);
}

void Stage::BuildStage(int id, GameObjectManager* pGameObjectManager)
{
	if (!m_pMap)m_pMap = std::make_unique<Map>();

	m_pMap->BuildMap(id);

}

void Stage::End()
{

}

bool Stage::IsFinishedStage()
{
	return false;
}
