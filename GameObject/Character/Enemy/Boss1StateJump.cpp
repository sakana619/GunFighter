#include "Boss1StateJump.h"
#include"../GameObject/Character/Enemy/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1StateMachine.h"

#include"../GameObject/Character/Player/Player.h"

Boss1StateJump::Boss1StateJump(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_state(State::AimForPlayer)
{
}

void Boss1StateJump::Update(float deltaTime)
{
	//経過時間を加算
	m_elapsedTimeSec += deltaTime;

	//座標を取得
	const Vector3 playerPos = m_owner.GetPlayer()->GetPosition();
	const Vector3 ownerPos = m_owner.GetPosition();

	if (m_state == State::AimForPlayer) {
		
		Vector3 distance = playerPos - ownerPos;

		//Y座標を考慮しない
		distance.y = 0;

		if (distance.GetSqLength() < 100) {
			return;
		}

		Vector3 aimPos{ playerPos.x,100,0 };

		float toAimPosAngle = atan2(aimPos.y - ownerPos.y, aimPos.x - ownerPos.x);

		float moveSpeed = 100 * deltaTime;

		float setX = ownerPos.x + cosf(toAimPosAngle) * moveSpeed;
		float setY = ownerPos.y + sinf(toAimPosAngle) * moveSpeed;

		m_owner.SetPosition(Vector3(setX, setY, 0.0f));

	}
	else if (m_state == State::Attack) {



	}

}

void Boss1StateJump::Setup()
{
}

void Boss1StateJump::Teardown()
{
	//タイマーのリセット
	m_elapsedTimeSec = 0.0f;
}
