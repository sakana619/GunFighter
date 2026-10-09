#include "TitleMenu.h"
#include"../UI/Menu/UIMenu.h"

#include<DxLib.h>
#include"../UI/UIMessage.h"
#include"../Utility/Vector3.h"

namespace {

	const char* const START_MESSAGE = "ゲームスタート";
	constexpr Vector3 START_MESSAGE_POS{ 230,400,0 };

	const char* const END_MESSAGE = "ゲーム終了";
	constexpr Vector3 END_MESSAGE_POS{ 230,500,0 };

}

TitleMenu::TitleMenu() :
	m_currentSelectIndex(0),
	m_startMessage(nullptr),
	m_endMessage(nullptr)
{
}

void TitleMenu::Init()
{

	int messageFont = CreateFontToHandle(NULL, 50, 10);

	m_startMessage = AddUI<UIMessage>(messageFont);

	m_startMessage->SetPosition(START_MESSAGE_POS);
	m_startMessage->SetMessage(START_MESSAGE);

	m_endMessage = AddUI<UIMessage>(messageFont);

	m_endMessage->SetPosition(END_MESSAGE_POS);
	m_endMessage->SetMessage(END_MESSAGE);

}

void TitleMenu::OnInputUp()
{
	m_currentSelectIndex++;
	ClampSelectIndex();
}

void TitleMenu::OnInputDown()
{
	m_currentSelectIndex--;
	ClampSelectIndex();
}

TitleMenu::SelectEffect TitleMenu::GetCurrentSelect()
{
	return static_cast<SelectEffect>(m_currentSelectIndex);
}

void TitleMenu::ClampSelectIndex()
{

	int effectMax = static_cast<int>(SelectEffect::Max);

	if (m_currentSelectIndex < 0) {
		m_currentSelectIndex = effectMax - 1;
	}
	else if (m_currentSelectIndex >= effectMax) {
		m_currentSelectIndex = 0;
	}

}
