#include "UIGauge.h"
#include"../UI/UIImage.h"

#include<DxLib.h>
#include"../Utility/MyMath.h"

UIGauge::UIGauge(int gaugeGraphHandle, int bgGraphHandle):
	UIImage(gaugeGraphHandle),
	m_bgGraphHandle(bgGraphHandle),
	m_maxValue(0.0f),
	m_currentValue(0.0f),
	m_rate(0.0f),
	m_sizeX(0.0f),
	m_sizeY(0.0f)
{
}

void UIGauge::Init()
{
}

void UIGauge::Update(float deltaTime)
{
}

void UIGauge::Draw()
{
	//ゲージの端の座標
	float gaugeLeftMost = m_position.x - m_sizeX;
	//ゲージのサイズ
	float gaugeWidth = m_sizeX * 2;
	//背景の描画
	DrawExtendGraph(gaugeLeftMost, m_position.y - m_sizeY, m_position.x + m_sizeX, m_position.y + m_sizeY, m_bgGraphHandle, TRUE);
	//ゲージの表示
	DrawExtendGraph(gaugeLeftMost, m_position.y - m_sizeY, gaugeLeftMost + (gaugeWidth * m_rate), m_position.y + m_sizeY, m_handle, TRUE);
}

void UIGauge::End()
{
	DeleteGraph(m_handle);
}

void UIGauge::SetValue(float value)
{
	//設定
	m_currentValue = value;
	//割合を求める
	m_rate = MyMath::Rate(m_currentValue, m_maxValue);

}

void UIGauge::SetScaleX(float scale)
{
	//半分のサイズを使う
	m_sizeX = scale / 2;
}

void UIGauge::SetScaleY(float scale)
{
	//半分のサイズを使う
	m_sizeY = scale / 2;
}
