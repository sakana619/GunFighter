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
	//空なら処理しない
	if (pGameObjectMgr->GetObjcts().empty())return;

	for (const auto& obj : pGameObjectMgr->GetObjcts()) {
		//アクティブ状態でないか、キャラクターでないなら処理しない
		if (!obj->IsActive() || !obj->IsCharacter())continue;

		for (const auto& objCollision : obj->GetCollisionData()) {

			if (!objCollision.shape)continue;

			for (const auto& mapObj : m_pMap->GetObjects()) {

				for (const auto& mapObjCollision : mapObj->GetCollisionData()) {

					if (!mapObjCollision.shape)continue;

					//衝突の判定
					auto result = objCollision.shape->CheckCollision(*mapObjCollision.shape);
					//衝突していなかったら処理しない
					if (!result.isHit)continue;
					//衝突結果を渡す
					obj->ResolveCollision(mapObj.get(), result, objCollision, mapObjCollision);

				}

			}

			for (const auto& stageObj : m_pStageGimmick->GetObjects()) {

				for (const auto& stageObjCollision : stageObj->GetCollisionData()) {

					if (!stageObjCollision.shape)continue;

					//衝突の判定
					auto result = objCollision.shape->CheckCollision(*stageObjCollision.shape);
					//衝突していなかったら処理しない
					if (!result.isHit)continue;
					//衝突結果を渡す
					obj->ResolveCollision(stageObj.get(), result, objCollision, stageObjCollision);

					//衝突結果を反転
					result.normal = -result.normal;
					//衝突結果を渡す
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
	m_pStageGimmick->End();
}
