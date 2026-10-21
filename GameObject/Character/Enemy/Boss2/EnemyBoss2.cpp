#include "EnemyBoss2.h"

#include<DxLib.h>
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2State.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"
#include"../UI/Menu/GameMainMenu.h"

namespace {

	//最大体力
	constexpr int MAX_HP = 300;

	//当たった時に与えるダメージ
	constexpr int ON_HIT_DAMAGE = 10;

	constexpr float DAMAGE_BLINK_DURATION = 0.5f;

	//コリジョンのサイズ
	constexpr Vector3 COLLISION_SIZE{ 80, 100, 0 };

	//表示拡大率
	constexpr float DRAW_SCALE = 2.0f;

	//初期座標
	constexpr Vector3 INIT_POS{ 700,300,0 };

}

EnemyBoss2::EnemyBoss2(Player* pPlayer, BulletManager* pBulletMgr, GameMainMenu* pGameMainMenu) :
    EnemyBase(pPlayer, pBulletMgr, pGameMainMenu)
{
}

void EnemyBoss2::Init()
{

    //コリジョンの追加
    AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, COLLISION_SIZE), CollisionType::Body);

	//HPを最大値に設定
	m_hp = MAX_HP;

	m_transform.position = INIT_POS;

	m_stateMachine = std::make_unique<Boss2StateMachine>(*this);
	//初期化
	m_stateMachine->Init();

	m_stateMachine->ChangeState(Boss2State::HipDrop);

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
}

void EnemyBoss2::Draw()
{

	m_stateMachine->Draw();

	for (const auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

}

void EnemyBoss2::End()
{
	EnemyBase::End();

	m_stateMachine->End();

}

void EnemyBoss2::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{

	if (myData.type != CollisionType::Body)return;

	//相手がプレイヤーで、死亡状態でないなら
	if (other->GetCollisionTag() == CollisionTag::Player && !m_isDead) {
		//プレイヤーにダメージを与える
		other->Damage(ON_HIT_DAMAGE, -result.normal);
	}

	if (other->GetCollisionTag() != CollisionTag::Map) return;

	if (result.penetration <= 0)return;

	Vector3 push = result.normal * result.penetration;

	m_transform.position += push;

	for (auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}

	//各ステート毎の衝突判定を処理
	m_stateMachine->ResolveCollision(other, result, myData, otherData);

}

void EnemyBoss2::Damage(int damage, Vector3 knockDirection)
{
	m_hp -= damage;

	//点滅開始
	//m_animController->StartBlink(DAMAGE_BLINK_DURATION);

	if (m_hp <= 0) {
		//体力を0にする
		m_hp = 0;
		//アニメーションのストップ
		//m_animController->StopAnimation();
		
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
    return false;
}

void EnemyBoss2::Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad)
{
	m_pBulletMgr->Shoot(bulletData, spawnPos, moveAngleRad);
}
