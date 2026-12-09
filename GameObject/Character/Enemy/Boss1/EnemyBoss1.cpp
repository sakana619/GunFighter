#include "EnemyBoss1.h"

#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Bullet/BulletData.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateMachine.h"
#include"../UI/Menu/GameMainMenu.h"
#include"../System/SoundManager.h"

namespace {

	//アニメーションのファイルパス
	const char* const ATTACK_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss1\\Attack.png";
	const char* const DEATH_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss1\\Death.png";
	const char* const IDLE_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss1\\Idle.png";
	const char* const MOVE_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss1\\Move.png";
	const char* const TAKEHIT_ANIMATION_FILE_PATH = ".\\Resource\\Enemy\\Boss1\\TakeHit.png";

	//最大体力
	constexpr int MAX_HP = 300;

	//当たった時に与えるダメージ
	constexpr int ON_HIT_DAMAGE = 10;

	//被ダメージ時の点滅時間
	constexpr float DAMAGE_BLINK_DURATION = 0.5f;

	//コリジョンのサイズ
	constexpr Vector3 COLLISION_SIZE{ 80, 100, 0 };

	//表示拡大率
	constexpr float DRAW_SCALE = 2.0f;

	//初期座標
	constexpr Vector3 INIT_POS{ 700,300,0 };

	//初期ステート
	constexpr Boss1State INIT_STATE = Boss1State::Shoot;

}

EnemyBoss1::EnemyBoss1(Player* pPlayer, BulletManager* pBulletMgr, GameMainMenu* pGameMainMenu) :
	EnemyBase(pPlayer, pBulletMgr, pGameMainMenu),
	m_stateMachine(nullptr)
{
}

void EnemyBoss1::Init()
{

	InitAnimation();
	//コリジョンの追加
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, COLLISION_SIZE), CollisionType::Body);
	//HPを最大値に設定
	m_hp = MAX_HP;

	m_transform.position = INIT_POS;

	m_stateMachine = std::make_unique<Boss1StateMachine>(*this);
	//初期化
	m_stateMachine->Init();
	//ステートの設定
	m_stateMachine->ChangeState(Boss1State::Jump);

	//UIのHPを設定
	m_pGameMainMenu->SetBossMaxHP(MAX_HP);
	m_pGameMainMenu->SetBossHP(m_hp);

}

void EnemyBoss1::Update(float deltaTime)
{
	m_stateMachine->Update(deltaTime);
	m_animController->Update(deltaTime);
}

void EnemyBoss1::Draw()
{

	m_animController->Draw(DRAW_SCALE, 0.0f, m_direction);

	m_stateMachine->Draw();

}

void EnemyBoss1::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
	//相手がプレイヤーで、死亡状態でないなら
	if (myData.type == CollisionType::Body && other->GetCollisionTag() == CollisionTag::Player && !m_isDead) {
		//プレイヤーにダメージを与える
		other->Damage(ON_HIT_DAMAGE, -result.normal);
	}
	//各ステート毎の衝突判定を処理
	m_stateMachine->ResolveCollision(other, result, myData, otherData);

}

void EnemyBoss1::Damage(int damage, Vector3 knockDirection)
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
		//死亡アニメーションの再生
		m_stateMachine->ChangeState(Boss1State::Death);
		//死亡フラグをtrue
		m_isDead = true;
	}

	//UIの更新
	m_pGameMainMenu->SetBossHP(m_hp);

}

bool EnemyBoss1::IsFinishedDeathEffect()
{
	return m_stateMachine->IsFinishedDeathEffect();
}

void EnemyBoss1::PlayAnimation(Animation::Boss1Animation playAnim)
{
	m_animController->PlayAnimation(static_cast<int>(playAnim));
}

void EnemyBoss1::Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad)
{
	m_pBulletMgr->Shoot(bulletData, spawnPos, moveAngleRad);
}

void EnemyBoss1::InitAnimation()
{
	int animCount = static_cast<int>(Animation::Boss1Animation::Max);

	//要素の確保
	m_graphHandle.resize(animCount);

	//切り分けるサイズ
	int divideSize = 150;

	//攻撃アニメーションのID
	int shootID = static_cast<int>(Animation::Boss1Animation::Shoot);
	//攻撃アニメーションのフレーム数
	int shootFrameCount = 8;
	//要素の確保
	m_graphHandle[shootID].resize(shootFrameCount);
	//攻撃アニメーションの読み込み
	LoadDivGraph(ATTACK_ANIMATION_FILE_PATH,
		shootFrameCount, 8, 1,
		divideSize, divideSize,
		m_graphHandle[shootID].data());


	//死亡アニメーションのID
	int deathID = static_cast<int>(Animation::Boss1Animation::Death);
	//死亡アニメーションのフレーム数
	int deathFrameCount = 5;
	//要素の確保
	m_graphHandle[deathID].resize(deathFrameCount);
	//死亡アニメーションの読み込み
	LoadDivGraph(DEATH_ANIMATION_FILE_PATH,
		deathFrameCount, 5, 1,
		divideSize, divideSize,
		m_graphHandle[deathID].data());


	//待機アニメーションのID
	int idleID = static_cast<int>(Animation::Boss1Animation::Idle);
	//待機アニメーションのフレーム数
	int idleFrameCount = 8;
	//要素の確保
	m_graphHandle[idleID].resize(idleFrameCount);
	//待機アニメーションの読み込み
	LoadDivGraph(IDLE_ANIMATION_FILE_PATH,
		idleFrameCount, 8, 1,
		divideSize, divideSize,
		m_graphHandle[idleID].data());

	//移動アニメーションのID
	int moveID = static_cast<int>(Animation::Boss1Animation::Move);
	//移動アニメーションのフレーム数
	int moveFrameCount = 8;
	//要素の確保
	m_graphHandle[moveID].resize(moveFrameCount);
	//移動アニメーションの読み込み
	LoadDivGraph(MOVE_ANIMATION_FILE_PATH,
		moveFrameCount, 8, 1,
		divideSize, divideSize,
		m_graphHandle[moveID].data());


	m_animData.resize(animCount);

	for (int i = 0; i < animCount; i++) {
		m_animData[i].index = i;
		//ループ回数と死亡アニメーションのIDが同じならtrue
		bool isDeathIndex = i == deathID;
		//死亡アニメーションなら次の再生アニメーションを設定しない
		//　それ以外のアニメーションなら同じアニメーションを設定(ループ)
		m_animData[i].afterPlayAnimIndex = isDeathIndex ? -1 : i;
		//死亡アニメーションなら割り込み不可、それ以外なら割り込み可能
		m_animData[i].isForcePlay = isDeathIndex ? true : false;
	}
	//射撃アニメーション再生後は移動アニメーションを再生する
	m_animData[shootID].afterPlayAnimIndex = moveID;
	//アニメーションコントローラーの生成
	m_animController = std::make_unique<AnimationController>(m_graphHandle, m_animData, &m_transform.position);
	//待機アニメーションの再生
	m_animController->PlayAnimation(idleID);

}
