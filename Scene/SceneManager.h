#pragma once

class SceneBase;

/// <summary>
/// シーンの処理・遷移を管理するクラス
/// </summary>
class SceneManager
{

public:

	/// <summary>
	/// コンストラクタ
	/// </summary>
	SceneManager();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~SceneManager();

	/// <summary>
	/// 初期化
	/// </summary>
	void Init();

	/// <summary>
	/// 更新処理
	/// </summary>
	void Update();

	/// <summary>
	/// 描画処理
	/// </summary>
	void Draw();

	/// <summary>
	/// 終了処理
	/// </summary>
	void End();

	/// <summary>
	/// 終了判定を受け取る
	/// </summary>
	/// <returns></returns>
	bool GetIsEnd()const { return m_isEnd; }

private:

	/// <summary>
	/// 現在のシーン
	/// </summary>
	SceneBase* m_pScene;

	/// <summary>
	/// 次のシーン
	/// </summary>
	SceneBase* m_pNextScene;

	/// <summary>
	/// 終了か判定
	/// </summary>
	bool m_isEnd;

};
