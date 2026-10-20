#include "GameMainMenu.h"
#include"../UI/Menu/UIMenu.h"
#include"../UI/UIGauge.h"
#include"../UI/UIImage.h"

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

	//カーソルの画像のファイルパス
	const char* const CURSOR_FILE_PATH = ".\\Resource\\UI\\crosshair.png";

}

GameMainMenu::GameMainMenu() :
	m_pPlayerHP(nullptr),
	m_pTargetCursor(nullptr),
	m_pBossHP(nullptr)
{
}

void GameMainMenu::Init()
{
	//プレイヤーのHPゲージを追加
	m_pPlayerHP = AddUI<UIGauge>(LoadGraph(HP_GAUGE_FILE_PATH), LoadGraph(BG_GAUGE_FILE_PATH));
	//プレイヤーのHPゲージのサイズ調整
	m_pPlayerHP->SetScaleX(HP_GAUGE_SCALE_X);
	m_pPlayerHP->SetScaleY(HP_GAUGE_SCALE_Y);
	//プレイヤーのHPゲージの座標を設定
	m_pPlayerHP->SetPosition(HP_GAUGE_POS);

	//ターゲットカーソル追加
	m_pTargetCursor = AddUI<UIImage>(LoadGraph(CURSOR_FILE_PATH));

	//ボスのHPゲージ追加
	//m_pBossHP = AddUI<UIGauge>(LoadGraph(""), LoadGraph(""));

}

void GameMainMenu::SetPlayerHP(int hp)
{
	m_pPlayerHP->SetValue(hp);
}

void GameMainMenu::SetPlayerMaxHP(int maxHp)
{
	m_pPlayerHP->SetMaxValue(maxHp);
}

void GameMainMenu::SetCursorPos(const Vector3& position)
{
	m_pTargetCursor->SetPosition(position);
}

void GameMainMenu::SetBossHP(int hp)
{
	//m_pBossHP->SetValue(hp);
}

void GameMainMenu::SetBossMaxHP(int maxHp)
{
	//m_pBossHP->SetMaxValue(maxHp);
}
