#include "UIMenu.h"
#include"../UI/UIBase.h"

UIMenu::UIMenu() :
	m_isActive(false),
	m_uiList()
{
}

UIMenu::~UIMenu() = default;

void UIMenu::Update(float deltaTime)
{
	for (auto& ui : m_uiList) {
		ui->Update(deltaTime);
	}
}

void UIMenu::Draw()
{

	if (!m_isActive)return;

	for (auto& ui : m_uiList) {
		if (!ui->GetIsVisible())continue;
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
	m_isActive = false;
	for (auto& ui : m_uiList) {
		ui->SetVisible(false);
	}
}
