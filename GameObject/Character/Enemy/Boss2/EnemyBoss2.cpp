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

	m_stateMachine->ChangeState(Boss2State::Shoot);

	//UIのHPを設定
	m_pGameMainMenu->SetBossMaxHP(MAX_HP);
	m_pGameMainMenu->SetBossHP(m_hp);

}

void EnemyBoss2::Update(float deltaTime)
{
	m_stateMachine->Update(deltaTime);
}

void EnemyBoss2::Draw()
{

	for (const auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

}

void EnemyBoss2::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
}

void EnemyBoss2::Damage(int damage, Vector3 knockDirection)
{
}

bool EnemyBoss2::IsFinishedDeathEffect()
{
    return false;
}

void EnemyBoss2::Shoot(const BulletData& bulletData, const Vector3& spawnPos, float moveAngleRad)
{
	m_pBulletMgr->Shoot(bulletData, spawnPos, moveAngleRad);
}
