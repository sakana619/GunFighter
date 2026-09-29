#include "GameObjectManager.h"

GameObjectManager::GameObjectManager()
{
}

GameObjectManager::~GameObjectManager()
{
}

void GameObjectManager::Update(float deltaTime)
{
	//すべてのオブジェクトの更新
	for (auto& obj : m_pObjects) {
		if (!obj->IsActive())continue;
		obj->Update(deltaTime);
	}

}

void GameObjectManager::Draw()
{
	//すべてのオブジェクトの描画
	for (auto& obj : m_pObjects) {
		if (!obj->IsActive())continue;
		obj->Draw();
	}

}

void GameObjectManager::End()
{
	//すべてのオブジェクトの終了
	for (auto& obj : m_pObjects) {
		obj->End();
	}

	m_pObjects.clear();

}

void GameObjectManager::CheckCollision()
{

	size_t objCount = m_pObjects.size();

	for (size_t i = 0; i < objCount; i++) {
		//調べるオブジェクトのA
		GameObject* objA = m_pObjects[i].get();
		//アクティブ状態でないなら処理をしない
		if (!objA->IsActive())continue;
		//調べるオブジェクトのAのコリジョン
		const auto& collisionAData = objA->GetCollisionData();

		for (size_t j = i + 1; j < objCount; j++) {
			//調べるオブジェクトのB
			GameObject* objB = m_pObjects[j].get();
			//アクティブ状態でないなら処理をしない
			if (!objB->IsActive())continue;
			//調べるオブジェクトのBのコリジョン
			const auto& collisionBData = objB->GetCollisionData();

			for (const auto& collisionA : collisionAData) {

				//Shapeがなければ処理しない
				if (!collisionA.shape)continue;

				for (const auto& collisionB : collisionBData) {
					//Shapeがなければ処理しない
					if (!collisionB.shape)continue;

					//衝突判定
					Collision::Result result = collisionA.shape->CheckCollision(*collisionB.shape);

					//当たっていなければ処理しない
					if (!result.isHit)continue;
					//衝突結果を渡す
					objA->ResolveCollision(result, collisionA, collisionB, objB->GetCollisionTag());

					//衝突結果を反転して渡す
					result.normal = -result.normal;
					objB->ResolveCollision(result, collisionB, collisionA, objA->GetCollisionTag());

				}

			}

		}

	}

}
