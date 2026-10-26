#include "BossImageUI.h"
#include"../UI/UIImage.h"

#include<DxLib.h>
#include<vector>

namespace {
	//フレーム変更までの時間
	constexpr float FRAME_CHANGE_TIME_SEC = 0.2f;

}

BossImageUI::BossImageUI() :
	m_imageList(),
	m_imageFrame(0),
	m_frameChangeTimerSec(0.0f)
{
}

BossImageUI::BossImageUI(std::vector<int> imageList) :
	m_imageList(imageList),
	m_imageFrame(0),
	m_frameChangeTimerSec(0.0f)
{
}

void BossImageUI::Init()
{
}

void BossImageUI::Update(float deltaTime)
{

	if (m_imageList.empty())return;

	m_frameChangeTimerSec += deltaTime;
	//変更時間でないなら処理しない
	if (m_frameChangeTimerSec < FRAME_CHANGE_TIME_SEC)return;

	//次のフレームに変更
	m_imageFrame++;
	m_frameChangeTimerSec = 0.0f;

	if (m_imageFrame <= m_imageList.size() - 1)return;

	//最初のフレームに戻す
	m_imageFrame = 0;

}

void BossImageUI::Draw()
{
	if (m_imageList.empty())return;

	DrawRotaGraph(m_position.x, m_position.y, m_scale, m_angleRad, m_imageList[m_imageFrame], TRUE);

}

void BossImageUI::End()
{

	for (auto& image : m_imageList) {
		DeleteGraph(image);
	}

}
