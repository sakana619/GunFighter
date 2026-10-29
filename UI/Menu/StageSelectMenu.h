#pragma once
#include"../UI/Menu/UIMenu.h"

#include<array>
#include<vector>

class UIAnimationImage;
class UIImage;
class UIMessage;

/// <summary>
/// ステージ選択メニュー
/// </summary>
class StageSelectMenu :public UIMenu
{

public:

	StageSelectMenu();
	~StageSelectMenu() = default;

	void Init()override;
	void Draw()override;

	/// <summary>
	/// プレイヤーが上入力した時の処理
	/// </summary>
	void OnInputUp();

	/// <summary>
	/// プレイヤーが下入力した時の処理
	/// </summary>
	void OnInputDown();

	int GetSelectID()const { return m_currentSelectID; }

private:

	/// <summary>
	/// m_currentSelectIDを範囲内に納める
	/// </summary>
	void ClampSelectID();

private:

	/// <summary>
	/// 現在の選択中のステージID
	/// </summary>
	int m_currentSelectID;

	/// <summary>
	/// ステージの表示フォント
	/// </summary>
	int m_stageFont;

	/// <summary>
	/// ステージ選択のメッセージ
	/// </summary>
	UIMessage* m_pSelectMessage;

	/// <summary>
	/// ボスのイメージ画像
	/// </summary>
	UIAnimationImage* m_pBossImage;

	//ステージの最大数
	static constexpr int STAGE_MAX_COUNT = 2;

	/// <summary>
	/// ボス達のイメージリスト
	/// </summary>
	std::array<std::vector<int>, STAGE_MAX_COUNT>m_bossesImageList;

	/// <summary>
	/// 矢印の画像
	/// </summary>
	std::array<UIImage*, 2> m_arrows;

};
