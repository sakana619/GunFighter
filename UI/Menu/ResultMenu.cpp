#include "ResultMenu.h"
#include"../UI/Menu/UIMenu.h"

#include<DxLib.h>
#include"../UI/UIMessage.h"
#include"../Utility/Vector3.h"

namespace {

	const char* const TO_GAME_MESSAGE = "もう一度プレイ";
	constexpr Vector3 TO_GAME_MESSAGE_POS{ 230,400,0 };

	const char* const TO_TITLE_MESSAGE = "タイトルへ";
	constexpr Vector3 TO_TITLE_MESSAGE_POS{ 230,500,0 };

}

ResultMenu::ResultMenu():
	m_currentSelectIndex(0),
	m_toGameMessage(nullptr),
	m_toTitleMessage(nullptr)
{
}

void ResultMenu::Init()
{

	int messageFont = CreateFontToHandle(NULL, 50, 10);

	m_toGameMessage = AddUI<UIMessage>(messageFont);
	m_toGameMessage->SetMessage(TO_GAME_MESSAGE);
	m_toGameMessage->SetPosition(TO_GAME_MESSAGE_POS);

	m_toTitleMessage = AddUI<UIMessage>(messageFont);
	m_toTitleMessage->SetMessage(TO_TITLE_MESSAGE);
	m_toTitleMessage->SetPosition(TO_TITLE_MESSAGE_POS);

}

void ResultMenu::OnInputUp()
{
	m_currentSelectIndex++;
	ClampSelectIndex();
}

void ResultMenu::OnInputDown()
{
	m_currentSelectIndex--;
	ClampSelectIndex();
}

ResultMenu::SelectEffect ResultMenu::GetCurrentSelect()
{
	return static_cast<SelectEffect>(m_currentSelectIndex);
}

void ResultMenu::ClampSelectIndex()
{

	int effectMax = static_cast<int>(SelectEffect::Max);

	if (m_currentSelectIndex < 0) {
		m_currentSelectIndex = effectMax - 1;
	}
	else if (m_currentSelectIndex >= effectMax) {
		m_currentSelectIndex = 0;
	}

}
