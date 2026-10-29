#pragma once
#include"../UI/Menu/UIMenu.h"
#include"../Scene/ResultScene.h"

class UIMessage;
class UIImage;

class ResultMenu :public UIMenu
{

public:

	/// <summary>
	/// 選択時の実行内容
	/// </summary>
	enum class SelectEffect {
		ToInGame,
		ToTitle,
		Max,
	};

public:

	ResultMenu();
	~ResultMenu() = default;

	void Init()override;

	/// <summary>
	/// リザルトロゴの読み込み
	/// </summary>
	/// <param name="reason"></param>
	void LoadResultLogo(ResultScene::Reason reason);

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

	void SetSelectImagePos(int index);

private:

	/// <summary>
	/// 現在の選択中のSelectEffect
	/// </summary>
	int m_currentSelectIndex;

	/// <summary>
	/// リザルトのメッセージ
	/// </summary>
	UIMessage* m_pResultMessage;

	/// <summary>
	/// ゲーム開始メッセージ
	/// </summary>
	UIMessage* m_toGameMessage;

	/// <summary>
	/// タイトルへのメッセージ
	/// </summary>
	UIMessage* m_toTitleMessage;

	/// <summary>
	/// リザルトのロゴ
	/// </summary>
	UIImage* m_pResultLogo;

	/// <summary>
	/// 選択中を表示画像
	/// </summary>
	UIImage* m_pSelectImage;

};
