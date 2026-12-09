#include "StageSelectMenu.h"
#include"../UI/Menu/UIMenu.h"

#include<DxLib.h>
#include<string>
#include"../System/SoundManager.h"
#include"../UI/UIAnimationImage.h"
#include"../UI/UIImage.h"
#include"../UI/UIMessage.h"
#include"../Utility/MyMath.h"
#include"../Utility/Vector3.h"

namespace {

	constexpr int STAGE_MESSAGE_FONT_SiZE = 50;

	constexpr int STAGE_MESSAGE_FONT_THICK = 10;

	const char* const STAGE_SELECT_MESSAGE = "ボスを選択";

	constexpr Vector3 STAGE_SELECT_MESSAGE_POS{ 290.0f, 20.0f, 0.0f };

	//ボスのイメージ画像
	const char* const BOSS1_IMAGE_FILE_PATH = ".\\Resource\\Enemy\\Boss1\\Idle.png";
	const char* const BOSS2_IMAGE_FILE_PATH = ".\\Resource\\Enemy\\Boss2\\Idle.png";

	//ボスのイメージ画像の数
	constexpr int BOSS_IMAGE_COUNT = 8;
	//ボスのイメージ画像の座標
	constexpr Vector3 BOSS_IMAGE_POS{ 400,200,0 };
	//ボスのイメージ画像の拡大率
	constexpr float BOSS_IMAGE_SCALE = 2.5f;

	const char* const ARROW_IMAGE_FILE_PATH = ".\\Resource\\UI\\arrowSilver_right.png";

	constexpr float ARROW_OFF_SETS[2]{ -90 * MyMath::ToRadian,90 * MyMath::ToRadian };

	constexpr Vector3 ARROW_POSITIONS[2]{ Vector3(400,350,0),Vector3(400,500,0) };

}

StageSelectMenu::StageSelectMenu() :
	m_currentSelectID(1),
	m_stageFont(-1),
	m_pSelectMessage(nullptr),
	m_pBossImage(nullptr),
	m_bossesImageList(),
	m_arrows()
{
}

void StageSelectMenu::Init()
{

	m_stageFont = CreateFontToHandle(NULL, STAGE_MESSAGE_FONT_SiZE, STAGE_MESSAGE_FONT_THICK);

	//ステージ選択のメッセージの設定
	m_pSelectMessage = AddUI<UIMessage>(m_stageFont);
	m_pSelectMessage->SetMessage(STAGE_SELECT_MESSAGE);
	m_pSelectMessage->SetPosition(STAGE_SELECT_MESSAGE_POS);

	//ボスイメージ画像の設定
	m_pBossImage = AddUI<UIAnimationImage>();
	m_pBossImage->SetPosition(BOSS_IMAGE_POS);
	m_pBossImage->SetScale(BOSS_IMAGE_SCALE);

	m_bossesImageList[0].resize(BOSS_IMAGE_COUNT);
	m_bossesImageList[1].resize(BOSS_IMAGE_COUNT);

	LoadDivGraph(BOSS1_IMAGE_FILE_PATH, BOSS_IMAGE_COUNT, 8, 1, 150, 150, m_bossesImageList[0].data());
	LoadDivGraph(BOSS2_IMAGE_FILE_PATH, BOSS_IMAGE_COUNT, 8, 1, 250, 250, m_bossesImageList[1].data());

	//最初のステージのボスに初期設定する
	m_currentSelectID = 1;
	m_pBossImage->SetImage(m_bossesImageList[m_currentSelectID - 1]);

	int arrowImage = LoadGraph(ARROW_IMAGE_FILE_PATH);

	for (int i = 0; i < m_arrows.size(); i++) {

		m_arrows[i] = AddUI<UIImage>(arrowImage);
		m_arrows[i]->SetAngle(ARROW_OFF_SETS[i]);
		m_arrows[i]->SetPosition(ARROW_POSITIONS[i]);

	}

}

void StageSelectMenu::Draw()
{

	if (!m_isActive)return;

	UIMenu::Draw();

	DrawStringToHandle(390, 400, std::to_string(m_currentSelectID).c_str(), 0xffffff, m_stageFont);

}

void StageSelectMenu::OnInputUp()
{
	m_currentSelectID++;
	SoundManager::GetInstance().PlaySe(Sound::SE::CursorMove);
	ClampSelectID();
}

void StageSelectMenu::OnInputDown()
{
	m_currentSelectID--;
	SoundManager::GetInstance().PlaySe(Sound::SE::CursorMove);
	ClampSelectID();
}

void StageSelectMenu::ClampSelectID()
{

	if (m_currentSelectID < 1) {
		m_currentSelectID = STAGE_MAX_COUNT;
	}
	else if (m_currentSelectID > STAGE_MAX_COUNT) {
		m_currentSelectID = 1;
	}

	m_pBossImage->SetImage(m_bossesImageList[m_currentSelectID - 1]);

}
