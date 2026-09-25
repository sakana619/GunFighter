#include "CharacterBase.h"

#include<DxLib.h>

CharacterBase::CharacterBase() :
	m_graphHandle(),
	m_fallSpeed(0.0f),
	m_hp(0),
	m_isDead(false)
{
}

void CharacterBase::End()
{
}
