#include "CharacterBase.h"

#include<DxLib.h>

CharacterBase::CharacterBase() :
	m_graphHandle(),
	m_animController(),
	m_animData(),
	m_direction(),
	m_fallSpeed(0.0f),
	m_hp(0),
	m_isDead(false)
{
}

void CharacterBase::End()
{
}
