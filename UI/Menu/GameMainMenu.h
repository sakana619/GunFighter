#pragma once
#include"../UI/Menu/UIMenu.h"

class UIImage;
class UIGauge;

struct Vector3;

/// <summary>
/// ゲームシーンのメインUIメニュー
/// </summary>
class GameMainMenu :public UIMenu
{

public:

	GameMainMenu();
	~GameMainMenu()override = default;

	void Init()override;

	/// <summary>
	/// HPの設定
	/// </summary>
	/// <param name="hp"></param>
	void SetPlayerHP(int hp);

	/// <summary>
	/// 最大体力の設定
	/// </summary>
	/// <param name="maxHp"></param>
	void SetPlayerMaxHP(int maxHp);

	/// <summary>
	/// カーソルの位置を設定
	/// </summary>
	/// <param name="position"></param>
	void SetCursorPos(const Vector3& position);

	/// <summary>
	/// ボスのHP設定
	/// </summary>
	/// <param name="hp"></param>
	void SetBossHP(int hp);

	/// <summary>
	/// ボスの最大HP設定
	/// </summary>
	/// <param name="hp"></param>
	void SetBossMaxHP(int maxHp);

private:

	/// <summary>
	/// プレイヤーのHPゲージ
	/// </summary>
	UIGauge* m_pPlayerHP;

	/// <summary>
	/// プレイヤーのカーソル
	/// </summary>
	UIImage* m_pTargetCursor;

	/// <summary>
	/// ボスのHPゲージ
	/// </summary>
	UIGauge* m_pBossHP;

};
