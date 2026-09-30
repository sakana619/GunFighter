#include "PassableFloor.h"
#include"../GameObject/Gimmick/GimmickBase.h"
#include"../GameObject/Character/CharacterBase.h"

#include"../GameObject/Component/Collision.h"
#include"../GameObject/Component/CollisionJudge.h"

PassableFloor::PassableFloor()
{
}

void PassableFloor::Init()
{
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(100, 100, 0)), CollisionType::Body);

	m_collisionTag = CollisionTag::Floor;

}

void PassableFloor::Update(float deltaTime)
{

	CheckHitToIgnoreCollision();

}

void PassableFloor::Draw()
{
	m_collisions[0].shape->DrawCollisionShape();
}

void PassableFloor::End()
{
}

void PassableFloor::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{

	if (other->GetCollisionTag() == GameObject::CollisionTag::Player) {
		CharacterBase* pHitCharacter = dynamic_cast<CharacterBase*>(other);
		HitToCharacter(pHitCharacter);
	}

}

void PassableFloor::HitToCharacter(CharacterBase* pHitCharacter)
{

	if (!pHitCharacter)return;

	//下方向への入力がなければ処理しない
	if (!pHitCharacter->GetIsDownwradInput())return;

	//自身のコリジョンを無効化
	for (auto& collision : m_collisions) {
		collision.shape->SetActive(false);
	}

	//キャラクターのコリジョンを取得
	const std::vector<GameObject::CollisionData>&characterCollisions = pHitCharacter->GetCollisionData();
	//無効コリジョンリストに追加
	for (const auto& characterCollision : characterCollisions) {
		m_ignoreCollisionList.push_back(characterCollision.shape.get());
	}

}

void PassableFloor::CheckHitToIgnoreCollision()
{

	int myCollisionCount = m_collisions.size();

	for (auto it = m_ignoreCollisionList.begin(); it != m_ignoreCollisionList.end();) {
		//衝突したか判定
		bool isHit = true;
		//調べるコリジョン
		auto checkCollision = *it;

		for (int i = 0; i < myCollisionCount; i++) {
			//当たっていれば処理しない
			if (CollisionJudge::CheckCollision(*m_collisions[i].shape, *checkCollision).isHit);
			//ここまで来たら当たっている
			isHit = false;

		}

		if (!isHit) {
			//衝突しているコリジョンがなければ要素から消す
			it = m_ignoreCollisionList.erase(it);
		}
		else {
			it++;
		}

	}

}
