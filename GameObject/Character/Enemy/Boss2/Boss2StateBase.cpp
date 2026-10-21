#include "Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"

Boss2StateBase::Boss2StateBase(EnemyBoss2& owner, Boss2StateMachine& stateMachine) :
	m_owner(owner),
	m_stateMachine(stateMachine),
	m_elapsedTimeSec(0.0f)
{
}
