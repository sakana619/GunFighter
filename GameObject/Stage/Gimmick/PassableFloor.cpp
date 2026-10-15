#include "PassableFloor.h"
#include"../GameObject/Stage/Gimmick/GimmickBase.h"
#include"../GameObject/Character/CharacterBase.h"

#include"../GameObject/Animation/AnimationController.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Component/Collision.h"
#include"../GameObject/Component/CollisionJudge.h"

namespace {

	const char* const GRAPH_FILE_PATH = ".\\Resource\\Gimmick\\PassableFloor.png";

}

PassableFloor::PassableFloor()
{
}

void PassableFloor::Init()
{
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(100, 20, 0)), CollisionType::Body);

	m_graphHandle.resize(1);

	m_graphHandle[0].resize(8);

	LoadDivGraph(GRAPH_FILE_PATH, 
		8, 8, 1, 
		32, 8, 
		m_graphHandle[0].data());

	std::vector<Animation::Data>animData;

	animData.push_back({ 0,0,true });

	m_animController = std::make_unique<AnimationController>(m_graphHandle, animData, &m_transform.position);
	m_animController->PlayAnimation(0);

	m_collisionTag = CollisionTag::Gimmick;

}

void PassableFloor::Update(float deltaTime)
{
	m_animController->Update(deltaTime);
	CheckHitToIgnoreCollision();
}

void PassableFloor::Draw()
{
	m_animController->Draw(3.5f, 0);
}

void PassableFloor::End()
{
}

void PassableFloor::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{

	if (other->GetCollisionTag() == GameObject::CollisionTag::Player) {
		CharacterBase* pHitCharacter = dynamic_cast<CharacterBase*>(other);
		HitToCharacter(pHitCharacter, otherData, myData);
	}

}

void PassableFloor::OnHitPlayer(Player* pPlayer, const CollisionData& playerCollisionData, const CollisionData& myData)
{

	HitToCharacter(pPlayer, playerCollisionData, myData);

}

void PassableFloor::HitToCharacter(CharacterBase* pHitCharacter, const CollisionData& characterCollisionData, const CollisionData& myData)
{

	if (!pHitCharacter)return;
	//キャラクターのコリジョンの一番高い位置
	float characterHighestPoint = characterCollisionData.shape->GetCenterPos().y - characterCollisionData.shape->GetHalfSize().y;
	//自分のコリジョンの中心の高さ
	float myCenterHeight = myData.shape->GetCenterPos().y;
	//法線が下方向か判定
	bool isDownNormal = characterHighestPoint >= myCenterHeight;

	//下方向への入力がなければ処理しない
	if (!pHitCharacter->GetIsDownwardInput() && !isDownNormal)return;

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

	if (m_ignoreCollisionList.empty())return;

	int myCollisionCount = m_collisions.size();

	for (auto it = m_ignoreCollisionList.begin(); it != m_ignoreCollisionList.end();) {
		//衝突したか判定
		bool isNotHit = true;
		//調べるコリジョン
		auto ignoreCollision = *it;

		for (int i = 0; i < myCollisionCount; i++) {
			//自身のコリジョン
			const auto myColllision = m_collisions[i].shape.get();

			//判定のために一時的にコリジョンを有効
			myColllision->SetActive(true);
			//当たっているかチェック
			bool isHit = CollisionJudge::CheckCollision(*myColllision, *ignoreCollision).isHit;
			//コリジョンを無効に戻す
			myColllision->SetActive(false);

			//当たっていなれば処理しない
			if (!isHit) continue;
			//ここまで来たら当たっている
			isNotHit = false;
			//一つでも当たっていたらループ終了
			break;

		}

		if (isNotHit) {
			//衝突しているコリジョンがなければ要素から消す
			it = m_ignoreCollisionList.erase(it);
		}
		else {
			it++;
		}

	}

	//無効コリジョンリストが空かチェック
	if (m_ignoreCollisionList.empty()) {
		//自身の全てのコリジョンを有効にする
		for (int i = 0; i < myCollisionCount; i++) {
			m_collisions[i].shape->SetActive(true);
		}

	}

}
