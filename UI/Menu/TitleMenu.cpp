#include "TitleMenu.h"
#include"../UI/Menu/UIMenu.h"

#include<DxLib.h>
#include"../UI/UIImage.h"
#include"../UI/UIMessage.h"
#include"../Utility/Vector3.h"

namespace {

	const char* const START_MESSAGE = "ゲームスタート";
	constexpr Vector3 START_MESSAGE_POS{ 230,400,0 };

	const char* const END_MESSAGE = "ゲーム終了";
	constexpr Vector3 END_MESSAGE_POS{ 230,500,0 };

	const char* const TITLE_LOGO_FILE_PATH = ".\\Resource\\UI\\TitleLogo.png";

	constexpr float TITLE_LOGO_SCALE = 0.3f;

	constexpr Vector3 TITLE_LOGO_POS{ 400,170,0 };

}

TitleMenu::TitleMenu() :
	m_currentSelectIndex(0),
	m_pStartMessage(nullptr),
	m_pEndMessage(nullptr),
	m_pTitleLogo(nullptr)
{
}

void TitleMenu::Init()
{

	int messageFont = CreateFontToHandle(NULL, 50, 10);

	m_pStartMessage = AddUI<UIMessage>(messageFont);

	m_pStartMessage->SetPosition(START_MESSAGE_POS);
	m_pStartMessage->SetMessage(START_MESSAGE);

	m_pEndMessage = AddUI<UIMessage>(messageFont);

	m_pEndMessage->SetPosition(END_MESSAGE_POS);
	m_pEndMessage->SetMessage(END_MESSAGE);

	m_pTitleLogo = AddUI<UIImage>(LoadGraph(TITLE_LOGO_FILE_PATH));

	m_pTitleLogo->SetScale(TITLE_LOGO_SCALE);
	m_pTitleLogo->SetPosition(TITLE_LOGO_POS);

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
