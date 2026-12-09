#include "Boss1StateJump.h"
#include"../GameObject/Character/Enemy/Boss1/EnemyBoss1.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateBase.h"
#include"../GameObject/Character/Enemy/Boss1/Boss1StateMachine.h"

#include<DxLib.h>
#include<math.h>
#include"../GameObject/Bullet/BulletManager.h"
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/GameObject.h"

namespace {

	//移動エフェクトの描画拡大率
	constexpr float MOVE_EFFECT_DRAW_SCALE = 0.02f;

	//狙い状態の移動速度
	constexpr float AIM_MOVE_SPEED = 300.0f;

	//攻撃の待機時間
	constexpr float ATTACK_WAIT_TIME = 0.3f;
	//攻撃のスタート開始の高さ
	constexpr float ATTACK_START_HEIGHT = 100.0f;
	//攻撃の方向
	constexpr Vector3 ATTACK_MOVE_DIRECTION{ 0.0f,1.0f,0.0f };
	//攻撃の移動速度
	constexpr float ATTACK_MOVE_SPEED = 500.0f;
	//攻撃回数
	constexpr int ATTACK_COUNT = 4;

	//上昇角度を探すセンサーの速度	
	constexpr float SEARCH_ASCENT_SENSOR_SPEED = 1200.0f;

	//上昇の角度
	constexpr float ASCENT_ANGLE = -20 * MyMath::ToRadian;
	//上昇の速度
	constexpr float ASCENT_SPEED = 1200.0f;

}


Boss1StateJump::Boss1StateJump(EnemyBoss1& owner, Boss1StateMachine& stateMachine) :
	Boss1StateBase(owner, stateMachine),
	m_state(State::Aim),
	m_attackWaitTimer(0.0f),
	m_attackedCount(0),
	m_ascentAngleRad(ASCENT_ANGLE),
	m_pAscentSearchCollision(nullptr),
	m_ascentPos(Vector3::Zero)
{
	//上昇角度を確認する為のセンサーコリジョンの追加
	m_owner.AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, 10), GameObject::CollisionType::Sensor);

	const auto& collisionData = m_owner.GetCollisionData();

	for (int i = 0; i < collisionData.size(); i++) {
		const auto& collision = collisionData[i];
		//センサー以外なら処理しない
		if (collision.type != GameObject::CollisionType::Sensor)continue;
		//センサーコリジョンを取得する
		m_pAscentSearchCollision = collision.shape.get();
		//取得したら終了
		break;

	}
	//コリジョンを無効にする
	m_pAscentSearchCollision->SetActive(false);

}

void Boss1StateJump::Update(float deltaTime)
{
	//経過時間を加算
	m_elapsedTimeSec += deltaTime;

	//座標を取得
	const Vector3 playerPos = m_owner.GetPlayer()->GetPosition();
	const Vector3& ownerPos = m_owner.GetPosition();

	switch (m_state)
	{
	case Boss1StateJump::State::Aim:
		UpdateAimForPlayer(deltaTime, ownerPos, playerPos);
		break;
	case Boss1StateJump::State::Attack:
		UpdateAttack(deltaTime, ownerPos, playerPos);
		break;
	case Boss1StateJump::State::SearchAscent:
		UpdateSearchAscent(deltaTime);
		break;

	case Boss1StateJump::State::Ascent:
		UpdateAscent(deltaTime, ownerPos);
		break;

	default:
		break;
	}

	UpdateMoveEffect(deltaTime);

}

void Boss1StateJump::OnDraw()
{

	if (m_state != State::SearchAscent && m_state != State::Ascent)return;

	Vector3 ownerPos = m_owner.GetPosition();
	//距離の計算
	float distance = (ownerPos - m_ascentPos).GetLength();
	//角度
	float angle = MyMath::ToTargetAngleRad(ownerPos, m_ascentPos);
	//現在地点と目標地点の中心座標
	Vector3 distanceCenter = Vector3::Lerp(ownerPos, m_ascentPos, 0.5f);

	//移動エフェクトの描画
	DrawRotaGraph(distanceCenter.x, distanceCenter.y,
		MOVE_EFFECT_DRAW_SCALE * distance,
		angle + 90 * MyMath::ToRadian,
		m_moveEffect[m_effectMotionFrame], TRUE);

}

void Boss1StateJump::ResolveCollision(GameObject* other, const Collision::Result result, const GameObject::CollisionData& myData, const GameObject::CollisionData& otherData)
{

	if (other->GetCollisionTag() != GameObject::CollisionTag::Map)return;

	//衝突したのが本体なら
	if (myData.type == GameObject::CollisionType::Body) {
		//押し戻し量の計算
		Vector3 push = result.normal * result.penetration;
		//攻撃状態で、Y軸の当たり判定なら
		if (m_state == State::Attack && result.normal.y < 0) {

			m_owner.SetPosition(m_owner.GetPosition() + push);

			ChangeStateSearchAscent();

		}

	}
	//衝突したのがセンサーなら
	else if (myData.type == GameObject::CollisionType::Sensor) {
		//X軸の衝突なら
		if (m_state == State::SearchAscent && MyMath::Abs(result.normal.x) > 0) {
			//上昇状態に設定
			m_state = State::Ascent;
			//上昇する位置を設定
			m_ascentPos = m_pAscentSearchCollision->GetCenterPos();
			//コリジョン位置の更新
			m_pAscentSearchCollision->SetCenterPos(m_owner.GetPosition());

		}
	}

}

void Boss1StateJump::Setup()
{
	//状態に変更
	ChangeStateSearchAscent();
	//アニメーションの再生
	m_owner.PlayAnimation(Animation::Boss1Animation::Move);
	//センサーコリジョンを有効にする
	m_pAscentSearchCollision->SetActive(true);

}

void Boss1StateJump::Teardown()
{
	//リセット
	m_attackedCount = 0;
	//センサーコリジョンを無効にする
	m_pAscentSearchCollision->SetActive(false);

}

void Boss1StateJump::UpdateAimForPlayer(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos)
{
	//距離を求める
	Vector3 distance = playerPos - ownerPos;
	//Y座標を考慮しない
	distance.y = 0;
	//距離の差がほぼなければ
	if (distance.GetSqLength() < MyMath::DISTANCE_NEARY_ZERO_SQ) {
		//状態の変化
		m_state = State::Attack;
		//攻撃回数を加算
		m_attackedCount++;

		m_attackWaitTimer = 0.0f;

		return;
	}
	//目的の座標
	Vector3 aimPos{ playerPos.x,ATTACK_START_HEIGHT,0 };
	//目的の座標へのアングル
	float toAimPosAngle = MyMath::ToTargetAngleRad(ownerPos, aimPos);
	//スピード
	float moveSpeed = AIM_MOVE_SPEED * deltaTime;
	//設定する座標を計算
	float setX = ownerPos.x + cosf(toAimPosAngle) * moveSpeed;
	float setY = ownerPos.y + sinf(toAimPosAngle) * moveSpeed;
	//座標の設定
	m_owner.SetPosition(Vector3(setX, setY, 0.0f));

}

void Boss1StateJump::UpdateAttack(float deltaTime, const Vector3& ownerPos, const Vector3& playerPos)
{
	//タイマーの加算
	m_attackWaitTimer += deltaTime;
	//攻撃の待機時間なら処理しない
	if (m_attackWaitTimer < ATTACK_WAIT_TIME)return;

	//移動
	m_owner.SetPosition(ownerPos + ATTACK_MOVE_DIRECTION * ATTACK_MOVE_SPEED * deltaTime);

}

void Boss1StateJump::UpdateSearchAscent(float deltaTime)
{

	const Vector3& collisionPos = m_pAscentSearchCollision->GetCenterPos();

	//スピード
	float moveSpeed = SEARCH_ASCENT_SENSOR_SPEED * deltaTime;
	//設定する座標を計算
	float setX = collisionPos.x + cosf(m_ascentAngleRad) * moveSpeed;
	float setY = collisionPos.y + sinf(m_ascentAngleRad) * moveSpeed;
	//座標の設定
	m_pAscentSearchCollision->SetCenterPos(Vector3(setX, setY, 0.0f));
	//上昇位置の更新
	m_ascentPos = collisionPos;

}

void Boss1StateJump::UpdateAscent(float deltaTime, const Vector3& ownerPos)
{
	//スピード
	float moveSpeed = ASCENT_SPEED * deltaTime;
	//設定する座標を計算
	float setX = ownerPos.x + cosf(m_ascentAngleRad) * moveSpeed;
	float setY = ownerPos.y + sinf(m_ascentAngleRad) * moveSpeed;
	//座標の設定
	m_owner.SetPosition(Vector3(setX, setY, 0.0f));

	//攻撃開始の高さになっているかチェック
	if (ownerPos.y - ATTACK_START_HEIGHT < MyMath::Epsilon) {
		ChangeStateAim();
	}
	//上昇位置との差が移動距離より小さいか判定
	else if ((ownerPos - m_ascentPos).GetSqLength() < moveSpeed * moveSpeed) {
		ChangeStateSearchAscent();
	}

}

void Boss1StateJump::ChangeStateAim()
{
	//攻撃した回数が攻撃回数より多くなったら
	if (m_attackedCount > ATTACK_COUNT) {
		m_stateMachine.ChangeRandomAttackState();
	}

	//状態の変化
	m_state = State::Aim;

}

void Boss1StateJump::ChangeStateSearchAscent()
{
	//攻撃後なら
	if (m_state==State::Attack) {
		m_ascentAngleRad = GetRand(1) == 0 ? ASCENT_ANGLE : DX_PI_F - ASCENT_ANGLE;
	}
	else {
		//移動角度を反転
		m_ascentAngleRad = DX_PI_F - m_ascentAngleRad;

	}

	m_ascentAngleRad = MyMath::NormalizeRadAngle(m_ascentAngleRad);

	Vector3 ownerPos = m_owner.GetPosition();


	//所持者の座標に合わせると壁にぶつかっているのでコリジョンの位置をずらす
	float offset = 20;
	Vector3 searchCollisionPos{
		ownerPos.x + cosf(m_ascentAngleRad) * offset,
		ownerPos.y,
		0.0f
	};

	//座標を設定
	m_ascentPos = ownerPos;
 	m_pAscentSearchCollision->SetCenterPos(searchCollisionPos);

	//状態の変更
	m_state = State::SearchAscent;

}
