#include "EnemyBase.h"

#include<DxLib.h>

EnemyBase::EnemyBase(Player* pPlayer, BulletManager* pBulletMgr, GameMainMenu* pGameMainMenu) :
	m_data(),
	m_pPlayer(pPlayer),
	m_pBulletMgr(pBulletMgr),
	m_pGameMainMenu(pGameMainMenu)
{
	m_collisionTag = CollisionTag::Enemy;
}

void EnemyBase::End()
{
	for (int state = 0; state < m_graphHandle.size(); state++) {
		for (int animNumber = 0; animNumber < m_graphHandle[state].size(); animNumber++) {
			//‰æ‘œ‚Ì”jŠü
			DeleteGraph(m_graphHandle[state][animNumber]);

		}
	}

}
