#include "Boss2StateRush.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateBase.h"
#include"../GameObject/Character/Enemy/Boss2/EnemyBoss2.h"
#include"../GameObject/Character/Enemy/Boss2/Boss2StateMachine.h"

#include<DxLib.h>
#include<math.h>
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/GameObject.h"
#include"../Utility/MyMath.h"

namespace {
	//次のステートに変更するまでの時間
	constexpr float CHANGE_NEXTSTATE_TIME_SEC = 10.0f;
	//チャージの完了時間
	constexpr float CHARGE_COMPLETE_TIME_SEC = 0.9f;

	//突進の速度
	constexpr float RUSH_MOVE_SPEED = 400.0f;

	//攻撃角度のセンサーの半径
	constexpr float RUSH_SENSOR_RADIUS = 40;

	//攻撃角度のセンサーのオフセット
	constexpr float RUSH_SENSOR_OFFSET_X = 15;
	constexpr float RUSH_SENSOR_OFFSET_Y = 30;

}

Boss2StateRush::Boss2StateRush(EnemyBoss2& owner, Boss2StateMachine& stateMachine) :
	Boss2StateBase(owner, stateMachine),
	m_isCharging(false),
	m_chargeTimerSec(0.0f),
	m_rushAngleRad(0.0f),
	m_rushAngleSensor(nullptr)
{
	//攻撃角度の衝突検知用のコリジョンの作成
	auto rushAngleSensor = std::make_unique<Collision::Sphere>(Vector3::Zero, RUSH_SENSOR_RADIUS);
	m_rushAngleSensor = rushAngleSensor.get();

	//コリジョンの追加
	m_owner.AddCollision(std::move(rushAngleSensor), GameObject::CollisionType::Sensor);

	//センサーの無効化
	m_rushAngleSensor->SetActive(false);

}

void Boss2StateRush::Update(float deltaTime)
{

	//経過時間の加算
	m_elapsedTimeSec += deltaTime;

	//チャージ状態か判定
	if (m_isCharging) {
		//チャージの更新
		UpdateCharge(deltaTime);
	}
	else {
		//突進の更新
		UpdateRush(deltaTime);
	}

}

void Boss2StateRush::OnDraw()
{

	if (m_isCharging)return;

	for (const auto& collision : m_owner.GetCollisionData()) {
		if (collision.type != GameObject::CollisionType::Body)continue;
		collision.shape->DrawCollisionShape();
	}

	m_rushAngleSensor->DrawCollisionShape(0xff0000);

}

void Boss2StateRush::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

	if (myData.type != GameObject::CollisionType::Sensor)return;

	if (m_isCharging)return;

	StartCharge();

}

void Boss2StateRush::Setup()
{

	StartCharge();

}

void Boss2StateRush::Teardown()
{
	//センサーの無効化
	m_rushAngleSensor->SetActive(false);

}

void Boss2StateRush::UpdateCharge(float deltaTime)
{

	m_chargeTimerSec += deltaTime;

	//プレイヤーの方向に攻撃角度を合わせる
	m_rushAngleRad = MyMath::ToTargetAngleRad(m_owner.GetPosition(), m_owner.GetPlayer()->GetPosition());
	//画像角度を調整
	m_owner.SetDirectionFromAngle(m_rushAngleRad);

	//チャージ完了していなければ処理しない
	if (m_chargeTimerSec <= CHARGE_COMPLETE_TIME_SEC) return;

	//チャージ終了
	m_isCharging = false;
	//センサーの有効
	m_rushAngleSensor->SetActive(true);

	Vector3 ownerPos = m_owner.GetPosition();

	//攻撃角度のセンサーの位置を計算
	Vector3 rushAngleSensorPos{
		ownerPos.x + cosf(m_rushAngleRad) * RUSH_SENSOR_OFFSET_X,
		ownerPos.y + sinf(m_rushAngleRad) * RUSH_SENSOR_OFFSET_Y,
		0.0f
	};

	m_rushAngleSensor->SetCenterPos(rushAngleSensorPos);

	//アニメーションの再生
	m_owner.PlayAnimation(Animation::Boss2Animation::Run);

}

void Boss2StateRush::UpdateRush(float deltaTime)
{

	Vector3 ownerPos = m_owner.GetPosition();

	float speed = RUSH_MOVE_SPEED * deltaTime;
	//移動
	ownerPos.x += cosf(m_rushAngleRad) * speed;
	ownerPos.y += sinf(m_rushAngleRad) * speed;

	m_owner.SetPosition(ownerPos);

	//攻撃角度のセンサーの位置を計算
	Vector3 rushAngleSensorPos{
		ownerPos.x + cosf(m_rushAngleRad) * RUSH_SENSOR_OFFSET_X,
		ownerPos.y + sinf(m_rushAngleRad) * RUSH_SENSOR_OFFSET_Y,
		0.0f
	};

	m_rushAngleSensor->SetCenterPos(rushAngleSensorPos);

}

void Boss2StateRush::StartCharge()
{
	//経過時間がステートの変更時間を超えているか判定
	if (m_elapsedTimeSec >= CHANGE_NEXTSTATE_TIME_SEC) {
		//ランダムな攻撃ステートに変更
		m_stateMachine.ChangeRandomAttackState();
		return;
	}

	//アニメーションの再生
	m_owner.PlayAnimation(Animation::Boss2Animation::Idle);
	
	m_rushAngleSensor->SetActive(false);

	m_isCharging = true;
	m_chargeTimerSec = 0.0f;

}
