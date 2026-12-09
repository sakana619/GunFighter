#include "ResultMenu.h"
#include"../UI/Menu/UIMenu.h"

#include<DxLib.h>
#include"../System/SoundManager.h"
#include"../UI/UIImage.h"
#include"../UI/UIMessage.h"
#include"../Utility/Color.h"
#include"../Utility/MyMath.h"
#include"../Utility/Vector3.h"

namespace {

	constexpr Vector3 RESULT_MESSAGE_POS{ 140,200,0 };

	constexpr int RESULT_MESSAGE_FONT_SIZE = 130;

	constexpr int RESULT_MESSAGE_FONT_THICK = 20;

	constexpr int SCENE_CHANGE_MESSAGE_FONT_SiZE = 50;

	constexpr int SCENE_CHANGE_MESSAGE_FONT_THICK = 10;

	const char* const GAMECLEAR_MESSAGE = "VICTORY";
	const char* const GAMEOVER_MESSAGE = "YOU DIED";

	//ゲームシーンへのメッセージ
	const char* const TO_GAME_MESSAGE = "もう一度プレイ";
	constexpr Vector3 TO_GAME_MESSAGE_POS{ 230,400,0 };

	//タイトルシーンへのメッセージ
	const char* const TO_TITLE_MESSAGE = "タイトルへ";
	constexpr Vector3 TO_TITLE_MESSAGE_POS{ 230,500,0 };

	//ゲームオーバーのロゴ
	const char* const GAMEOVER_LOGO_FILE_PATH = ".\\Resource\\UI\\GameOverLogo.png";
	constexpr float GAMEOVER_LOGO_SCALE = 0.25f;

	//ゲームクリアのロゴ
	const char* const GAMECLEAR_LOGO_FILE_PATH = ".\\Resource\\UI\\GameClearLogo.png";
	constexpr float GAMECLEAR_LOGO_SCALE = 0.6f;

	//リザルトロゴ座標
	constexpr Vector3 RESULT_LOGO_POS{ 400,100,0 };

	const char* const SELECT_IMAGE_FILE_PATH = ".\\Resource\\UI\\RubyArrow_preview.png";

	constexpr Vector3 SELECT_IMAGE_OFFSET_POS{ -40,10,0 };

	constexpr float SELECT_IMAGE_ANGLE = 120 * MyMath::ToRadian;

	constexpr float SELECT_IMAGE_SCALE = 2.0f;

}

ResultMenu::ResultMenu() :
	m_currentSelectIndex(0),
	m_pResultMessage(nullptr),
	m_toGameMessage(nullptr),
	m_toTitleMessage(nullptr),
	m_pResultLogo(nullptr),
	m_pSelectImage(nullptr)
{
}

void ResultMenu::Init()
{

	int resultMessageFont = CreateFontToHandle(NULL, RESULT_MESSAGE_FONT_SIZE, RESULT_MESSAGE_FONT_THICK, DX_FONTTYPE_EDGE);

	m_pResultMessage = AddUI<UIMessage>(resultMessageFont);
	m_pResultMessage->SetPosition(RESULT_MESSAGE_POS);

	//
	int sceneChangeFont = CreateFontToHandle(NULL, SCENE_CHANGE_MESSAGE_FONT_SiZE, SCENE_CHANGE_MESSAGE_FONT_THICK);

	//ゲーム開始メッセージの設定
	m_toGameMessage = AddUI<UIMessage>(sceneChangeFont);
	m_toGameMessage->SetMessage(TO_GAME_MESSAGE);
	m_toGameMessage->SetPosition(TO_GAME_MESSAGE_POS);

	//ゲーム終了メッセージの設定
	m_toTitleMessage = AddUI<UIMessage>(sceneChangeFont);
	m_toTitleMessage->SetMessage(TO_TITLE_MESSAGE);
	m_toTitleMessage->SetPosition(TO_TITLE_MESSAGE_POS);

	//リザルトのロゴの設定
	m_pResultLogo = AddUI<UIImage>();
	m_pResultLogo->SetPosition(RESULT_LOGO_POS);

	//選択中の画像の設定
	m_pSelectImage = AddUI<UIImage>(LoadGraph(SELECT_IMAGE_FILE_PATH));
	m_pSelectImage->SetAngle(SELECT_IMAGE_ANGLE);
	m_pSelectImage->SetScale(SELECT_IMAGE_SCALE);

	m_currentSelectIndex = 0;
	SetSelectImagePos(m_currentSelectIndex);

}

void ResultMenu::LoadResultLogo(ResultScene::Reason reason)
{

	int graphHandle = -1;

	switch (reason)
	{
	case ResultScene::Reason::Clear:
		//メッセージの設定
		m_pResultMessage->SetMessage(GAMECLEAR_MESSAGE);
		m_pResultMessage->SetColor(Color::kYellow);

		//画像の読み込み
		graphHandle = LoadGraph(GAMECLEAR_LOGO_FILE_PATH);
		//拡大率の設定
		m_pResultLogo->SetScale(GAMECLEAR_LOGO_SCALE);
		break;
	case ResultScene::Reason::GameOver:
		//メッセージの設定
		m_pResultMessage->SetMessage(GAMEOVER_MESSAGE);
		m_pResultMessage->SetColor(Color::kMidnightBlue);

		//画像の読み込み
		graphHandle = LoadGraph(GAMEOVER_LOGO_FILE_PATH);
		//拡大率の設定
		m_pResultLogo->SetScale(GAMEOVER_LOGO_SCALE);
		break;
	}
	//画像の設定
	m_pResultLogo->SetHandle(graphHandle);

}

void ResultMenu::OnInputUp()
{
	m_currentSelectIndex++;
	SoundManager::GetInstance().PlaySe(Sound::SE::CursorMove);
	ClampSelectIndex();
}

void ResultMenu::OnInputDown()
{
	m_currentSelectIndex--;
	SoundManager::GetInstance().PlaySe(Sound::SE::CursorMove);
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

	SetSelectImagePos(m_currentSelectIndex);

}

void ResultMenu::SetSelectImagePos(int index)
{

	SelectEffect indexEffect = static_cast<SelectEffect>(index);

	//座標の設定
	if (indexEffect == SelectEffect::ToInGame) {
		m_pSelectImage->SetPosition(TO_GAME_MESSAGE_POS + SELECT_IMAGE_OFFSET_POS);
	}
	if (indexEffect == SelectEffect::ToTitle) {
		m_pSelectImage->SetPosition(TO_TITLE_MESSAGE_POS + SELECT_IMAGE_OFFSET_POS);
	}

}
