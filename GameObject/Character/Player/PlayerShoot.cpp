#include "PlayerShoot.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Bullet/BulletManager.h"

#include"../GameObject/Bullet/BulletData.h"

namespace {

	//射撃間隔
	constexpr float SHOOT_INTERVAL_SEC = 1.0f;
	//弾のデータ
	constexpr BulletData BULLET_DATA{
		100,	//ダメージ
		200,	//速度
		10,		//弾の半径
		Character::Type::Player	//使用者
	};

}

PlayerShoot::PlayerShoot(BulletManager* pBulletMgr) :
	m_pBulletManager(pBulletMgr),
	m_shootTimerSec(0.0f),
	m_targetPoint(Vector3::Zero)
{
}

void PlayerShoot::Update(float deltaTime, Player* pPlayer)
{
	int mouseX, mouseY;
	//マウスの座標を取得
	GetMousePoint(&mouseX, &mouseY);

	m_targetPoint.x = mouseX;
	m_targetPoint.y = mouseY;

	const Vector3& playerPos = pPlayer->GetPosition();

	//ターゲット座標への角度を求める
	float toTargetAngleRad = atan2f(mouseY - playerPos.y, mouseX - playerPos.x);

	m_shootTimerSec += deltaTime;

	if (m_shootTimerSec > SHOOT_INTERVAL_SEC) {
		if ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0) {
			m_shootTimerSec = 0;
			m_pBulletManager->Shoot(BULLET_DATA, playerPos, toTargetAngleRad);
			pPlayer->PlayAction(Animation::PlayerAction::Shoot);
			pPlayer->SetDirectionFromAngle(toTargetAngleRad);
		}
	}

}

void PlayerShoot::Draw(Player* pPlayer)
{

	DrawCircle(m_targetPoint.x, m_targetPoint.y, 10, 0xff0000, TRUE);

}
