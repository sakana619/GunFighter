#include "EnemyBoss2.h"

EnemyBoss2::EnemyBoss2(Player* pPlayer, BulletManager* pBulletMgr, GameMainMenu* pGameMainMenu) :
    EnemyBase(pPlayer, pBulletMgr, pGameMainMenu)
{
}

void EnemyBoss2::Init()
{
}

void EnemyBoss2::Update(float deltaTime)
{
}

void EnemyBoss2::Draw()
{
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
