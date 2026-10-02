#include "UIImage.h"
#include"../UI/UIBase.h"

#include<DxLib.h>

UIImage::UIImage()
{
}

UIImage::UIImage(int graphHandle) :
	UIBase(graphHandle)
{
}

void UIImage::Init()
{
}

void UIImage::Update(float deltaTime)
{
}

void UIImage::Draw()
{
	DrawRotaGraph(m_position.x, m_position.y, m_scale, m_angleRad, m_handle, TRUE);
}

void UIImage::End()
{
	DeleteGraph(m_handle);
}
