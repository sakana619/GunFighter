#pragma once
#include"../UI/Menu/UIMenu.h"

class UIImage;
class UIGauge;

struct Vector3;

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

	/// <summary>
	/// カーソルの位置を設定
	/// </summary>
	/// <param name="posistion"></param>
	void SetCursorPos(const Vector3& posistion);

private:

	/// <summary>
	/// プレイヤーのHPゲージ
	/// </summary>
	UIGauge* m_pHPGauge;

	/// <summary>
	/// プレイヤーのカーソル
	/// </summary>
	UIImage* m_pTargetCursor;

};
