#pragma once
#include"../UI/Menu/UIMenu.h"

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

	int GetSelectID()const { return m_currentSelectID + 1; }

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

	int m_stageFont;

};
