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

void Stage::Update(float deltaTIme)
{
	m_pStageGimmick->Update(deltaTIme);
}

void Stage::Draw()
{
	m_pMap->Draw();
	m_pStageGimmick->Draw();
}

void Stage::CheckCollision(GameObjectManager* pGameObjectMgr)
{
	//‹ó‚È‚çˆ—‚µ‚È‚¢
	if (pGameObjectMgr->GetObjcts().empty())return;

	for (const auto& obj : pGameObjectMgr->GetObjcts()) {

		for (const auto& objCollision : obj->GetCollisionData()) {

			if (!objCollision.shape)continue;

			for (const auto& mapObj : m_pMap->GetObjects()) {

				for (const auto& mapObjCollision : mapObj->GetCollisionData()) {

					if (!mapObjCollision.shape)continue;

					//Õ“Ë‚Ì”»’è
					auto result = objCollision.shape->CheckCollision(*mapObjCollision.shape);
					//Õ“Ë‚µ‚Ä‚¢‚È‚©‚Á‚½‚çˆ—‚µ‚È‚¢
					if (!result.isHit)continue;
					//Õ“ËŒ‹‰Ê‚ð“n‚·
					obj->ResolveCollision(mapObj.get(), result, objCollision, mapObjCollision);

				}

			}

			for (const auto& stageObj : m_pStageGimmick->GetObjects()) {

				for (const auto& stageObjCollision : stageObj->GetCollisionData()) {

					if (!stageObjCollision.shape)continue;

					//Õ“Ë‚Ì”»’è
					auto result = objCollision.shape->CheckCollision(*stageObjCollision.shape);
					//Õ“Ë‚µ‚Ä‚¢‚È‚©‚Á‚½‚çˆ—‚µ‚È‚¢
					if (!result.isHit)continue;
					//Õ“ËŒ‹‰Ê‚ð“n‚·
					obj->ResolveCollision(stageObj.get(), result, objCollision, stageObjCollision);

					//Õ“ËŒ‹‰Ê‚ð”½“]
					result.normal = -result.normal;
					//Õ“ËŒ‹‰Ê‚ð“n‚·
					stageObj->ResolveCollision(obj.get(), result, stageObjCollision, objCollision);

				}

			}

		}

	}

}

void Stage::BuildStage(int id, GameObjectManager* pGameObjectManager)
{
	if (!m_pMap)m_pMap = std::make_unique<Map>();
	m_pMap->BuildMap(id);

	if (!m_pStageGimmick)m_pStageGimmick = std::make_unique<StageGimmick>();
	m_pStageGimmick->BuildGimmick(id);

}

void Stage::End()
{
	m_pMap->End();
}
