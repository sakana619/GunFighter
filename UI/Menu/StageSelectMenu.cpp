#include "StageSelectMenu.h"
#include"../UI/Menu/UIMenu.h"

#include<DxLib.h>
#include<string>

StageSelectMenu::StageSelectMenu() :
	m_currentSelectID(0),
	m_stageFont(-1)
{
}

void StageSelectMenu::Init()
{

	m_stageFont = CreateFontToHandle(NULL, 50, 10);

}

void StageSelectMenu::Draw()
{

	if (!m_isActive)return;

	UIMenu::Draw();

	DrawStringToHandle(400, 400, std::to_string(m_currentSelectID + 1).c_str(), 0xffffff, m_stageFont);

}

void StageSelectMenu::OnInputUp()
{
	m_currentSelectID++;
	ClampSelectID();
}

void StageSelectMenu::OnInputDown()
{
	m_currentSelectID--;
	ClampSelectID();
}

void StageSelectMenu::ClampSelectID()
{
}
