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
