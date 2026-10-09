#pragma once
#include"../UI/UIBase.h"

#include<string>

class UIMessage :public UIBase
{

public:

	UIMessage(int fontHandle);
	~UIMessage()override = default;

	virtual void Init();
	virtual void Update(float deltaTime);
	virtual void Draw();
	virtual void End();

	void SetMessage(const std::string message) { m_message = message; }

	void SetColor(int color) { m_color = color; }

	void SetEdgeColor(int color) { m_edgeColor = color; }

private:

	/// <summary>
	/// 表示するメッセージ
	/// </summary>
	std::string m_message;

	/// <summary>
	/// メッセージの色
	/// </summary>
	int m_color;

	/// <summary>
	/// メッセージの端の色
	/// </summary>
	int m_edgeColor;

};
