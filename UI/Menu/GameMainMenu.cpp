#include "GameMainMenu.h"
#include"../UI/Menu/UIMenu.h"
#include"../UI/UIGauge.h"
#include"../UI/UIImage.h"

namespace {
	//プレイヤーHPゲージの画像のファイルパス
	const char* const PLAYER_HP_GAUGE_FILE_PATH = ".\\Resource\\UI\\barGreen_horizontalMid.png";
	//プレイヤーHPゲージのサイズ
	constexpr float PLAYER_HP_GAUGE_SCALE_X = 250.0f;
	constexpr float PLAYER_HP_GAUGE_SCALE_Y = 40.0f;
	//プレイヤーHPゲージの座標
	constexpr Vector3 PLAYER_HP_GAUGE_POS = { 150.0f, 20.0f, 0.0f };
	//プレイヤーHPゲージの背景の画像のファイルパス
	const char* const PLAYER_BG_GAUGE_FILE_PATH = ".\\Resource\\UI\\buttonLong_grey_pressed.png";

	//カーソルの画像のファイルパス
	const char* const CURSOR_FILE_PATH = ".\\Resource\\UI\\crosshair.png";

	//ボスHPゲージの画像のファイルパス
	const char* const BOSS_HP_GAUGE_FILE_PATH = ".\\Resource\\UI\\enemy_health_bar_000.png";
	//ボスHPゲージのサイズ
	constexpr float BOSS_HP_GAUGE_SCALE_X = 250.0f;
	constexpr float BOSS_HP_GAUGE_SCALE_Y = 60.0f;
	//ボスHPゲージの座標
	constexpr Vector3 BOSS_HP_GAUGE_POS = { 650.0f, 20.0f, 0.0f };
	//ボスHPゲージの背景の画像のファイルパス
	const char* const BOSS_BG_GAUGE_FILE_PATH = ".\\Resource\\UI\\enemy_health_bar_background_000.png";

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
	m_pPlayerHP = AddUI<UIGauge>(LoadGraph(PLAYER_HP_GAUGE_FILE_PATH), LoadGraph(PLAYER_BG_GAUGE_FILE_PATH));
	//プレイヤーのHPゲージのサイズ調整
	m_pPlayerHP->SetScaleX(PLAYER_HP_GAUGE_SCALE_X);
	m_pPlayerHP->SetScaleY(PLAYER_HP_GAUGE_SCALE_Y);
	//プレイヤーのHPゲージの座標を設定
	m_pPlayerHP->SetPosition(PLAYER_HP_GAUGE_POS);

	//ターゲットカーソル追加
	m_pTargetCursor = AddUI<UIImage>(LoadGraph(CURSOR_FILE_PATH));

	//ボスのHPゲージ追加
	m_pBossHP = AddUI<UIGauge>(LoadGraph(BOSS_HP_GAUGE_FILE_PATH), LoadGraph(BOSS_BG_GAUGE_FILE_PATH));
	//ボスのHPゲージのサイズ調整
	m_pBossHP->SetScaleX(BOSS_HP_GAUGE_SCALE_X);
	m_pBossHP->SetScaleY(BOSS_HP_GAUGE_SCALE_Y);
	//ボスのHPゲージの座標を設定
	m_pBossHP->SetPosition(BOSS_HP_GAUGE_POS);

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
	m_pBossHP->SetValue(hp);
}

void GameMainMenu::SetBossMaxHP(int maxHp)
{
	m_pBossHP->SetMaxValue(maxHp);
}
