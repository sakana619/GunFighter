#pragma once
#include"../UI/UIImage.h"

class UIGauge :public UIImage
{

public:

	UIGauge();
	UIGauge(int gaugeGraphHandle,int bgGraphHandle);
	~UIGauge()override = default;

	virtual void Init();
	virtual void Update(float deltaTime);
	virtual void Draw();
	virtual void End();

	/// <summary>
	/// 最大量を設定
	/// </summary>
	/// <param name="maxValue"></param>
	void SetMaxValue(float maxValue) { m_maxValue = maxValue; }

	/// <summary>
	/// 現在量を設定
	/// </summary>
	/// <param name="value"></param>
	void SetValue(float value);

	/// <summary>
	/// 表示するXサイズを設定
	/// </summary>
	/// <param name="scale"></param>
	void SetScaleX(float scale);

	/// <summary>
	/// 表示するYサイズを設定
	/// </summary>
	/// <param name="scale"></param>
	void SetScaleY(float scale);

private:

	/// <summary>
	/// ゲージの背景画像
	/// </summary>
	int m_bgGraphHandle;

	/// <summary>
	/// 最大量
	/// </summary>
	float m_maxValue;

	/// <summary>
	/// 現在の量
	/// </summary>
	float m_currentValue;

	/// <summary>
	/// 割合
	/// </summary>
	float m_rate;

	/// <summary>
	/// 表示するXサイズ
	/// </summary>
	float m_sizeX;

	/// <summary>
	/// 表示するYサイズ
	/// </summary>
	float m_sizeY;

};
