#pragma once
#include"../Scene/SceneBase.h"

#include<memory>
#include<functional>

class TitleMenu;

class SceneTitle :public SceneBase
{

public:

	SceneTitle();
	~SceneTitle()override = default;

	void Init()override;
	SceneBase* Update(float deltaTime)override;
	void Draw()override;
	void End()override;

	/// <summary>
	/// ゲームの終了処理を設定する
	/// </summary>
	/// <param name="executeEnd"></param>
	static void SetExecuteEnd(std::function<void()>executeEnd) { m_executeEnd = executeEnd; }

private:

	std::unique_ptr<TitleMenu>m_pMenu;

	/// <summary>
	/// ゲームの終了を実行する
	/// </summary>
	static std::function<void()>m_executeEnd;

};
