#include "PlayerUIMenu.h"
#include"../UI/UIGauge.h"

namespace {
	//HPゲージの画像のファイルパス
	const char* const HP_GAUGE_FILE_PATH = ".\\Resource\\UI\\barGreen_horizontalMid.png";
	//HPゲージのサイズ
	constexpr float HP_GAUGE_SCALE_X = 250.0f;
	constexpr float HP_GAUGE_SCALE_Y = 50.0f;
	//HPゲージの座標
	constexpr Vector3 HP_GAUGE_POS = { 150.0f, 35.0f, 0.0f };

	//背景の画像のファイルパス
	const char* const BG_GAUGE_FILE_PATH = ".\\Resource\\UI\\buttonLong_grey_pressed.png";

}

PlayerUIMenu::PlayerUIMenu():
	m_pHPGauge(nullptr)
{
}

void PlayerUIMenu::Init()
{
	//HPゲージを追加
	m_pHPGauge = AddUI<UIGauge>(LoadGraph(HP_GAUGE_FILE_PATH), LoadGraph(BG_GAUGE_FILE_PATH));

	m_pHPGauge->SetScaleX(HP_GAUGE_SCALE_X);
	m_pHPGauge->SetScaleY(HP_GAUGE_SCALE_Y);

	m_pHPGauge->SetPosition(HP_GAUGE_POS);

}

void PlayerUIMenu::SetHP(int hp)
{
	m_pHPGauge->SetValue(hp);
}

void PlayerUIMenu::SetMaxHP(int maxHp)
{
	m_pHPGauge->SetMaxValue(maxHp);
}
