#include "EnemyBoss2.h"

#include<DxLib.h>
#include"../GameObject/GameObjectManager.h"
#include"../GameObject/Animation/Animation.h"
#include"../GameObject/Barrier/Barrier.h"
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2State.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"
#include"../GameObject/Stage/Gimmick/BarrierGeneratorGimmick_02.h"
#include"../UI/Menu/GameMainMenu.h"
#include"../System/SoundManager.h"

namespace {

	const char* const DEATH_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss2\\Death.png";
	const char* const IDLE_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss2\\Idle.png";
	const char* const RUN_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss2\\Run.png";
	const char* const JUMP_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss2\\Jump.png";
	const char* const FALL_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss2\\Fall.png";

	//最大体力
	constexpr int MAX_HP = 150;

	//当たった時に与えるダメージ
	constexpr int ON_HIT_DAMAGE = 10;

	constexpr float DAMAGE_BLINK_DURATION = 0.5f;

	//コリジョンのサイズ
	constexpr Vector3 COLLISION_SIZE{ 80, 100, 0 };

	//表示拡大率
	constexpr float DRAW_SCALE = 2.0f;

	//初期座標
	constexpr Vector3 INIT_POS{ 700.0f,300.0f,0.0f };

	constexpr float BARRIER_RADIUS = 75;

}

EnemyBoss2::EnemyBoss2(Player* pPlayer, BulletManager* pBulletMgr, GameMainMenu* pGameMainMenu) :
    EnemyBase(pPlayer, pBulletMgr, pGameMainMenu),
	m_pBarrierGeneratorList(),
	m_pBarrier(nullptr)
{
}

void EnemyBoss2::Init()
{

    //コリジョンの追加
    AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, COLLISION_SIZE), CollisionType::Body);
	//アニメーションの初期化
	InitAnimation();

	//HPを最大値に設定
	m_hp = MAX_HP;

	m_transform.position = INIT_POS;

	m_stateMachine = std::make_unique<Boss2StateMachine>(*this);
	//初期化
	m_stateMachine->Init();

	m_stateMachine->ChangeState(Boss2State::Rush);

	//UIのHPを設定
	m_pGameMainMenu->SetBossMaxHP(MAX_HP);
	m_pGameMainMenu->SetBossHP(m_hp);

	for (auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}

}

void EnemyBoss2::Update(float deltaTime)
{
	m_stateMachine->Update(deltaTime);
	m_animController->Update(deltaTime);

	UpdateBarrier(deltaTime);

}

void EnemyBoss2::Draw()
{

	m_animController->Draw(1.0f, 0.0f, m_direction);

	m_stateMachine->Draw();

	DrawBarrier();

}

void EnemyBoss2::End()
{
	EnemyBase::End();

	m_stateMachine->End();

	for (auto& graphHandle : m_graphHandle) {
		graphHandle.clear();
	}

	m_graphHandle.clear();

}

void EnemyBoss2::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{

	//相手がプレイヤーで、死亡状態でないなら
	if (other->GetCollisionTag() == CollisionTag::Player && !m_isDead && myData.type == CollisionType::Body) {
		//プレイヤーにダメージを与える
		other->Damage(ON_HIT_DAMAGE, -result.normal);
	}

	if (other->GetCollisionTag() != CollisionTag::Map) return;

	if (result.penetration <= 0)return;

	if (myData.type == CollisionType::Body) {
		Vector3 push = result.normal * result.penetration;

		m_transform.position += push;

		myData.shape->SetCenterPos(m_transform.position);
	}

	//各ステート毎の衝突判定を処理
	m_stateMachine->ResolveCollision(other, result, myData, otherData);

}

void EnemyBoss2::Damage(int damage, Vector3 knockDirection)
{
	m_hp -= damage;

	//点滅開始
	m_animController->StartBlink(DAMAGE_BLINK_DURATION);

	SoundManager::GetInstance().PlaySe(Sound::SE::Damage);

	if (m_hp <= 0) {
		//体力を0にする
		m_hp = 0;
		//アニメーションのストップ
		m_animController->StopAnimation();
		
		//死亡状態に変更
		m_stateMachine->ChangeState(Boss2State::Death);

		//死亡フラグをtrue
		m_isDead = true;
	}

	//UIの更新
	m_pGameMainMenu->SetBossHP(m_hp);

}

bool EnemyBoss2::IsFinishedDeathEffect()
{
	//死亡状態で、アニメーションの再生が終わっていたらtrue
	return m_stateMachine->GetState() == Boss2State::Death && !m_animController->GetIsPlaying();
}

void EnemyBoss2::GenerateBarrier(GameObjectManager* pGameObjectManager, std::vector<BarrierGeneratorGimmick_02*> pBarrierGeneratorList)
{

	if (pBarrierGeneratorList.empty())return;

	//バリア生成ギミックの設定
	m_pBarrierGeneratorList = pBarrierGeneratorList;

	//バリアの作成
	m_pBarrier = pGameObjectManager->CreateObject<Barrier>(Character::Type::Enemy, BARRIER_RADIUS);

}

void EnemyBoss2::PlayAnimation(Animation::Boss2Animation playAnim)
{
	m_animController->PlayAnimation(static_cast<int>(playAnim));
}

void EnemyBoss2::Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad)
{
	m_pBulletMgr->Shoot(bulletData, spawnPos, moveAngleRad);
}

void EnemyBoss2::InitAnimation()
{
	const int animCount = static_cast<int>(Animation::Boss2Animation::Max);

	//要素の確保
	m_graphHandle.resize(animCount);

	//切り分けるサイズ
	const int divideSize = 250;

	const int idleID = static_cast<int>(Animation::Boss2Animation::Idle);

	const int idleFrameCount = 8;

	m_graphHandle[idleID].resize(idleFrameCount);

	LoadDivGraph(
		IDLE_ANIMATION_FILE_PATH, idleFrameCount, 8, 1, 
		divideSize, divideSize, 
		m_graphHandle[idleID].data());

	const int runID = static_cast<int>(Animation::Boss2Animation::Run);

	const int runFrameCount = 8;

	m_graphHandle[runID].resize(runFrameCount);

	LoadDivGraph(RUN_ANIMATION_FILE_PATH,
		runFrameCount, 8, 1,
		divideSize, divideSize,
		m_graphHandle[runID].data());

	const int jumpID = static_cast<int>(Animation::Boss2Animation::Jump);

	const int jumpFrameCount = 2;

	m_graphHandle[jumpID].resize(jumpFrameCount);

	LoadDivGraph(JUMP_ANIMATION_FILE_PATH,
		jumpFrameCount, 8, 1,
		divideSize, divideSize,
		m_graphHandle[jumpID].data());

	const int fallID = static_cast<int>(Animation::Boss2Animation::Fall);

	const int fallFrameCount = 2;

	m_graphHandle[fallID].resize(fallFrameCount);

	LoadDivGraph(FALL_ANIMATION_FILE_PATH,
		fallFrameCount, 8, 1,
		divideSize, divideSize,
		m_graphHandle[fallID].data());

	const int deathID = static_cast<int>(Animation::Boss2Animation::Death);

	const int deathFrameCount = 7;

	m_graphHandle[deathID].resize(deathFrameCount);

	LoadDivGraph(DEATH_ANIMATION_FILE_PATH,
		deathFrameCount, 8, 1,
		divideSize, divideSize,
		m_graphHandle[deathID].data());

	m_animData.resize(animCount);

	for (int i = 0; i < animCount; i++) {
		m_animData[i].index = i;
		//ループ回数と死亡アニメーションのIDが同じならtrue
		bool isDeathIndex = i == deathID;

		m_animData[i].afterEndPlayAnimIndex = isDeathIndex ? -1 : i;
		m_animData[i].isForcePlay = isDeathIndex ? true : false;
	}

	m_animController = std::make_unique<AnimationController>(m_graphHandle, m_animData, &m_transform.position);

	m_animController->PlayAnimation(idleID);


}

void EnemyBoss2::UpdateBarrier(float deltaTime)
{

	if (!m_pBarrier || m_isDead)return;

	int effectiveGeneratorCount = 0;

	for (int i = 0; i < m_pBarrierGeneratorList.size(); i++) {

		auto barrierGenerator = m_pBarrierGeneratorList[i];
		if (!barrierGenerator->IsActive())continue;

		//有効でなければ処理しない
		if (!barrierGenerator->IsEffective())continue;
		effectiveGeneratorCount++;

	}

	//一つでも有効なギミックがあればバリアの起動、そうでなければ無効
	effectiveGeneratorCount > 0 ? m_pBarrier->Activate() : m_pBarrier->Deactivate();

	if (!m_pBarrier->IsActive())return;

	m_pBarrier->Update(deltaTime);
	//座標の更新
	m_pBarrier->SetPosition(m_transform.position);

}

void EnemyBoss2::DrawBarrier()
{

	if (!m_pBarrier)return;

}
