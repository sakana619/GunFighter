#include "StageSelectMenu.h"
#include"../UI/Menu/UIMenu.h"

#include<DxLib.h>
#include<string>
#include"../UI/BossImageUI.h"
#include"../Utility/Vector3.h"

namespace {

	//ボスのイメージ画像
	const char* const BOSS1_IMAGE_FILE_PATH = ".\\Resource\\Enemy\\Boss1\\Idle.png";
	const char* const BOSS2_IMAGE_FILE_PATH = ".\\Resource\\Enemy\\Boss2\\Idle.png";

	//ボスのイメージ画像の数
	constexpr int BOSS_IMAGE_COUNT = 8;
	//ボスのイメージ画像の座標
	constexpr Vector3 BOSS_IMAGE_POS{ 400,200,0 };
	//ボスのイメージ画像の拡大率
	constexpr float BOSS_IMAGE_SCALE = 2.5f;

}

StageSelectMenu::StageSelectMenu() :
	m_currentSelectID(1),
	m_stageFont(-1),
	m_pBossImage(nullptr),
	m_bossesImageList()
{
}

void StageSelectMenu::Init()
{

	m_stageFont = CreateFontToHandle(NULL, 50, 10);

	m_pBossImage = AddUI<BossImageUI>();
	m_pBossImage->SetPosition(BOSS_IMAGE_POS);
	m_pBossImage->SetScale(BOSS_IMAGE_SCALE);

	m_bossesImageList[0].resize(BOSS_IMAGE_COUNT);
	m_bossesImageList[1].resize(BOSS_IMAGE_COUNT);

	LoadDivGraph(BOSS1_IMAGE_FILE_PATH, BOSS_IMAGE_COUNT, 8, 1, 150, 150, m_bossesImageList[0].data());
	LoadDivGraph(BOSS2_IMAGE_FILE_PATH, BOSS_IMAGE_COUNT, 8, 1, 250, 250, m_bossesImageList[1].data());

	//最初のステージのボスに初期設定する
	m_currentSelectID = 1;
	m_pBossImage->SetImage(m_bossesImageList[m_currentSelectID - 1]);

}

void StageSelectMenu::Draw()
{

	if (!m_isActive)return;

	UIMenu::Draw();

	DrawStringToHandle(400, 400, std::to_string(m_currentSelectID).c_str(), 0xffffff, m_stageFont);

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

	if (m_currentSelectID < 1) {
		m_currentSelectID = STAGE_MAX_COUNT;
	}
	else if (m_currentSelectID > STAGE_MAX_COUNT) {
		m_currentSelectID = 1;
	}

	m_pBossImage->SetImage(m_bossesImageList[m_currentSelectID - 1]);

}
