#pragma once
#include"../UI/Menu/UIMenu.h"

class UIGauge;

/// <summary>
/// プレイヤーのUIメニュー
/// </summary>
class PlayerUIMenu :public UIMenu
{

public:

	PlayerUIMenu();
	~PlayerUIMenu()override = default;

	void Init()override;

	/// <summary>
	/// HPの設定
	/// </summary>
	/// <param name="hp"></param>
	void SetHP(int hp);

	/// <summary>
	/// 最大体力の設定
	/// </summary>
	/// <param name="maxHp"></param>
	void SetMaxHP(int maxHp);

private:

	/// <summary>
	/// プレイヤーのHPゲージ
	/// </summary>
	UIGauge* m_pHPGauge;

};
