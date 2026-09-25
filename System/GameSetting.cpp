#include "GameSetting.h"

#include"DxLib.h"
#include"../System/Game.h"

void GameSetting::InitWindow()
{

	// ウィンドウ名を設定
	SetMainWindowText(Game::kWindowText);
	// ウィンドウのサイズを指定
	SetGraphMode(Game::kScreenWidth, Game::kScreenHeight, Game::kColorBit);
	// ウィンドウモードで起動
	ChangeWindowMode(Game::kWindowMode);

}
