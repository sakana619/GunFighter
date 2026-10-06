#include "Boss1StateBase.h"

Boss1StateBase::Boss1StateBase(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	m_owner(owner),
	m_stateMachine(stateMachine),
	m_elapsedTimeSec(0.0f)
{
}
