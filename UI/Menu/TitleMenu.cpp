#include "TitleMenu.h"
#include"../UI/Menu/UIMenu.h"

#include<DxLib.h>
#include"../System/SoundManager.h"
#include"../UI/UIImage.h"
#include"../UI/UIMessage.h"
#include"../Utility/MyMath.h"
#include"../Utility/Vector3.h"

namespace {

	const char* const STAGE_SELECT_MESSAGE = "ステージを選択";
	constexpr Vector3 STAGE_SELECT_MESSAGE_POS{ 230,400,0 };

	const char* const END_MESSAGE = "ゲーム終了";
	constexpr Vector3 END_MESSAGE_POS{ 230,500,0 };

	const char* const TITLE_LOGO_FILE_PATH = ".\\Resource\\UI\\TitleLogo.png";

	constexpr float TITLE_LOGO_SCALE = 0.3f;

	constexpr Vector3 TITLE_LOGO_POS{ 400,170,0 };

	const char* const SELECT_IMAGE_FILE_PATH = ".\\Resource\\UI\\RubyArrow_preview.png";

	constexpr Vector3 SELECT_IMAGE_OFFSET_POS{ -40,10,0 };

	constexpr float SELECT_IMAGE_ANGLE = 120 * MyMath::ToRadian;

	constexpr float SELECT_IMAGE_SCALE = 2.0f;

}

TitleMenu::TitleMenu() :
	m_currentSelectIndex(0),
	m_pStageSelectMessage(nullptr),
	m_pEndMessage(nullptr),
	m_pTitleLogo(nullptr),
	m_pSelectImage(nullptr)
{
}

void TitleMenu::Init()
{

	int messageFont = CreateFontToHandle(NULL, 50, 10);

	m_pStageSelectMessage = AddUI<UIMessage>(messageFont);

	m_pStageSelectMessage->SetPosition(STAGE_SELECT_MESSAGE_POS);
	m_pStageSelectMessage->SetMessage(STAGE_SELECT_MESSAGE);

	m_pEndMessage = AddUI<UIMessage>(messageFont);

	m_pEndMessage->SetPosition(END_MESSAGE_POS);
	m_pEndMessage->SetMessage(END_MESSAGE);

	m_pTitleLogo = AddUI<UIImage>(LoadGraph(TITLE_LOGO_FILE_PATH));

	m_pTitleLogo->SetScale(TITLE_LOGO_SCALE);
	m_pTitleLogo->SetPosition(TITLE_LOGO_POS);

	m_pSelectImage = AddUI<UIImage>(LoadGraph(SELECT_IMAGE_FILE_PATH));
	m_pSelectImage->SetAngle(SELECT_IMAGE_ANGLE);
	m_pSelectImage->SetScale(SELECT_IMAGE_SCALE);

	m_currentSelectIndex = 0;
	SetSelectImagePos(m_currentSelectIndex);

}

void TitleMenu::OnInputUp()
{
	m_currentSelectIndex++;
	SoundManager::GetInstance().PlaySe(Sound::SE::CursorMove);
	ClampSelectIndex();
}

void TitleMenu::OnInputDown()
{
	m_currentSelectIndex--;
	SoundManager::GetInstance().PlaySe(Sound::SE::CursorMove);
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

	SetSelectImagePos(m_currentSelectIndex);

}

void TitleMenu::SetSelectImagePos(int index)
{

	SelectEffect indexEffect = static_cast<SelectEffect>(index);

	//座標の設定
	if (indexEffect == SelectEffect::ToStageSelect) {
		m_pSelectImage->SetPosition(STAGE_SELECT_MESSAGE_POS + SELECT_IMAGE_OFFSET_POS);
	}
	if (indexEffect == SelectEffect::ToEnd) {
		m_pSelectImage->SetPosition(END_MESSAGE_POS + SELECT_IMAGE_OFFSET_POS);
	}

}
