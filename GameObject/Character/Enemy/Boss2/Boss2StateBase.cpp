#include "Boss2StateBase.h"

Boss2StateBase::Boss2StateBase(EnemyBoss2& owner, Boss2StateMachine& stateMachine) :
	m_owner(owner),
	m_stateMachine(stateMachine),
	m_elapsedTimeSec(0.0f)
{
}
