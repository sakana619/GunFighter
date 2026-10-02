#include "PlayerUIMenu.h"
#include"../UI/UIGauge.h"

namespace {

	const char* const HP_GAUGE_FILE_PATH = ".\\Resource\\UI\\barGreen_horizontalMid.png";

}

PlayerUIMenu::PlayerUIMenu():
	m_pHPGauge(nullptr)
{
}

void PlayerUIMenu::Init()
{
	//HPÉQÅ[ÉWÇí«â¡
	m_pHPGauge = AddUI<UIGauge>(LoadGraph(HP_GAUGE_FILE_PATH));

}

void PlayerUIMenu::SetHP(int hp)
{
	m_pHPGauge->SetValue(hp);
}

void PlayerUIMenu::SetMaxHP(int maxHp)
{
	m_pHPGauge->SetMaxValue(maxHp);
}
