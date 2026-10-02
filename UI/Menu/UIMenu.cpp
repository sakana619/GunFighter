#include "UIMenu.h"
#include"../UI/UIBase.h"

UIMenu::UIMenu() :
	m_isActive(false),
	m_uiList()
{
}

void UIMenu::Update(float deltaTime)
{
	for (auto& ui : m_uiList) {
		ui->Update(deltaTime);
	}
}

void UIMenu::Draw()
{
	for (auto& ui : m_uiList) {
		ui->Draw();
	}
}

void UIMenu::End()
{
	for (auto& ui : m_uiList) {
		ui->End();
	}
}

void UIMenu::Open()
{
	//全てのUIをアクティブ状態にする
	m_isActive = true;
	for (auto& ui : m_uiList) {
		ui->SetVisible(true);
	}
}

void UIMenu::Close()
{
	//全てのUIを非アクティブ状態にする
	for (auto& ui : m_uiList) {
		ui->SetVisible(false);
	}
}
