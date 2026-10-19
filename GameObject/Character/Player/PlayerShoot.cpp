#include "PlayerShoot.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Bullet/BulletManager.h"

#include"../GameObject/Bullet/BulletData.h"
#include"../UI/Menu/GameMainMenu.h"
#include"../System/SoundManager.h"

namespace {

	//射撃間隔
	constexpr float SHOOT_INTERVAL_SEC = 1.0f;
	//弾のデータ
	constexpr BulletData BULLET_DATA{
		10,		//ダメージ
		200,	//速度
		1.0f,	//弾の拡大率
		Character::Type::Player	//使用者
	};

}

PlayerShoot::PlayerShoot(BulletManager* pBulletMgr, GameMainMenu* pPlayerUIMenu) :
	m_pBulletManager(pBulletMgr),
	m_pUIMenu(pPlayerUIMenu),
	m_shootTimerSec(0.0f)
{
}

void PlayerShoot::Update(float deltaTime, Player* pPlayer)
{
	int mouseX, mouseY;
	//マウスの座標を取得
	GetMousePoint(&mouseX, &mouseY);

	//ターゲットカーソルのUIを更新
	m_pUIMenu->SetCursorPos(Vector3(mouseX, mouseY, 0.0f));

	const Vector3& playerPos = pPlayer->GetPosition();

	//ターゲット座標への角度を求める
	float toTargetAngleRad = atan2f(mouseY - playerPos.y, mouseX - playerPos.x);

	m_shootTimerSec += deltaTime;

	//射撃間隔の判定
	if (m_shootTimerSec > SHOOT_INTERVAL_SEC) {
		//入力判定
		if ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0) {
			//射撃
			Shoot(pPlayer, playerPos, toTargetAngleRad);
		}
	}

}

void PlayerShoot::Shoot(Player* pPlayer, const Vector3& playerPos, float shootAngle)
{
	//タイマーのリセット
	m_shootTimerSec = 0;
	//射撃
	m_pBulletManager->Shoot(BULLET_DATA, playerPos, shootAngle);
	//アクションの実行
	pPlayer->PlayAction(Animation::PlayerAction::RunShoot);
	//向きの設定
	pPlayer->SetDirectionFromAngle(shootAngle);
	//SEの再生
	SoundManager::GetInstance().PlaySe(Sound::SE::Shoot);

}
