#include "BarrierGeneratorGimmick_02.h"
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

#include<DxLib.h>
#include"../GameObject/Animation/AnimationController.h"
#include"../GameObject/Bullet/BulletBase.h"

namespace {

	const char* const EFFECTIVE_GRAPH_FILE_PATH = ".\\Resource\\Gimmick\\BarrierGenerator_Effective.png";
	const char* const BROKEN_GRAPH_FILE_PATH = ".\\Resource\\Gimmick\\BarrierGenerator_Broken.png";

	constexpr int GRAPH_FRAME_COUNT = 20;

	constexpr int GRAPH_DIVIDE_SIZE = 32;

	//最大HP
	constexpr int MAX_HP = 30;

}

BarrierGeneratorGimmick_02::BarrierGeneratorGimmick_02() :
	m_state(State::Effective),
	m_hp()
{
}

void BarrierGeneratorGimmick_02::Init()
{
	//コリジョンの追加
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(40, 40, 0)), CollisionType::Body);

	//HPの設定
	m_hp = MAX_HP;

	//アニメーションの読み込み

	//ステートの最大数
	int stateMaxCount = static_cast<int>(State::Max);

	//要素数の変更
	m_graphHandle.resize(stateMaxCount);

	for (auto& stateGraph : m_graphHandle) {
		//要素数の変更
		stateGraph.resize(GRAPH_FRAME_COUNT);
	}

	//有効時の画像の読み込み
	LoadDivGraph(
		EFFECTIVE_GRAPH_FILE_PATH, 
		GRAPH_FRAME_COUNT, 20, 1, 
		GRAPH_DIVIDE_SIZE, GRAPH_DIVIDE_SIZE, 
		m_graphHandle[static_cast<int>(State::Effective)].data());

	//無効時の画像の読み込み
	LoadDivGraph(
		BROKEN_GRAPH_FILE_PATH,
		GRAPH_FRAME_COUNT, 20, 1,
		GRAPH_DIVIDE_SIZE, GRAPH_DIVIDE_SIZE,
		m_graphHandle[static_cast<int>(State::Broken)].data());

	std::vector<Animation::Data> animData;
	animData.resize(stateMaxCount);

	//アニメーションのデータの設定
	for (int i = 0; i < stateMaxCount; i++) {
		animData[i].index = i;
		animData[i].afterEndPlayAnimIndex = i;
		animData[i].isForcePlay = false;
	}

	m_animController = std::make_unique<AnimationController>(m_graphHandle, animData, &m_transform.position);

	m_animController->PlayAnimation(static_cast<int>(State::Effective));

}

void BarrierGeneratorGimmick_02::Update(float deltaTime)
{
	m_animController->Update(deltaTime);
}

void BarrierGeneratorGimmick_02::Draw()
{
	m_animController->Draw(1.2f, 0.0f);
}

void BarrierGeneratorGimmick_02::End()
{
}

void BarrierGeneratorGimmick_02::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{

	if (other->GetCollisionTag() != CollisionTag::Bullet)return;

	auto bullet = dynamic_cast<BulletBase*>(other);

	BulletData bulletData = bullet->GetData();
	//プレイヤーの弾以外、既にヒットしていれば処理しない
	if (bulletData.owner != Character::Type::Player || bullet->IsHit())return;

	//ダメージ処理
	Damage(bulletData.damage);

	//弾の衝突時処理を実行
	bullet->ExecuteOnHit();

}

void BarrierGeneratorGimmick_02::Damage(int damage)
{
	//HPの減少
	m_hp -= damage;

	//HPが0より大きければ処理しない
	if (m_hp > 0)return;

	m_hp = 0;

	//無効状態に変更
	m_state = State::Broken;
	//アニメーションを再生
	m_animController->PlayAnimation(static_cast<int>(State::Broken));

}
