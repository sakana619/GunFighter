#pragma once
#include"../UI/Menu/UIMenu.h"

class UIMessage;

class TitleMenu :public UIMenu
{

public:

	/// <summary>
	/// 選択時の実行内容
	/// </summary>
	enum class SelectEffect {
		ToInGame,
		ToEnd,
		Max,
	};

public:

	TitleMenu();
	~TitleMenu() = default;

	void Init()override;

	/// <summary>
	/// プレイヤーが上入力した時の処理
	/// </summary>
	void OnInputUp();

	/// <summary>
	/// プレイヤーが下入力した時の処理
	/// </summary>
	void OnInputDown();

	/// <summary>
	/// 現在選択中のSelectEffectを取得
	/// </summary>
	/// <returns></returns>
	SelectEffect GetCurrentSelect();

private:

	/// <summary>
	/// m_currentSelectIndexを範囲内に納める
	/// </summary>
	void ClampSelectIndex();

private:

	/// <summary>
	/// 現在の選択中のSelectEffect
	/// </summary>
	int m_currentSelectIndex;

	/// <summary>
	/// スタートメッセージ
	/// </summary>
	UIMessage* m_startMessage;

	/// <summary>
	/// 終了のメッセージ
	/// </summary>
	UIMessage* m_endMessage;

};
