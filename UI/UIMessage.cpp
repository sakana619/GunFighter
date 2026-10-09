#include "UIMessage.h"

#include<DxLib.h>
#include"../Utility/Color.h"

UIMessage::UIMessage(int fontHandle) :
	UIBase(fontHandle),
	m_message(""),
	m_color(Color::kWhite),
	m_edgeColor(m_color)
{
}

void UIMessage::Init()
{
}

void UIMessage::Update(float deltaTime)
{
}

void UIMessage::Draw()
{

	DrawStringToHandle(m_position.x, m_position.y, m_message.c_str(), m_color, m_handle, m_edgeColor);

}

void UIMessage::End()
{
	DeleteFontToHandle(m_handle);
}
