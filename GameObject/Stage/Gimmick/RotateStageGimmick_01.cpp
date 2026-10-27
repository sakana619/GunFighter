#include "RotateStageGimmick_01.h"
#include"../GameObject/Bullet/BulletBase.h"

#include<DxLib.h>
#include"../GameObject/Character/Player/Player.h"
#include"../GameObject/Component/Collision.h"

namespace {

	const char* const GARAPH_HANDLE_FILE_PATH = ".\\Resource\\Gimmick\\Bullet 24x24 Free Part 2A.png";

	//通常時の移動速度
	constexpr float NORMAL_MOVE_SPEED = 100.0f;
	//スピードアップ時の移動速度
	constexpr float SPPED_UP_MOVE_SPEED = 800.0f;
	//スピードアップ期間
	constexpr float SPPED_UP_DURATION = 5.0f;

	//与えるダメージ量
	constexpr int DAMAGE = 10;

	//アニメーションの数
	constexpr int ANIMATION_COUNT = 8;

	//読み込む数
	constexpr int LOAD_ANIMATION_COUNT = 16;

	//表示拡大率
	constexpr float DRAW_SCALE = 4.0f;

}

RotateStageGimmick_01::RotateStageGimmick_01() :
	m_nextWaypoint(0),
	m_waypoints(),
	m_speed(NORMAL_MOVE_SPEED),
	m_moveDirection(Vector3::Zero),
	m_state(State::Normal),
	m_elapsedSpeedUpSec(0.0f)
{

	//テスト用
	Vector3 point1{ 50,50,0 };
	Vector3 point2{ 750,50,0 };
	Vector3 point3{ 750,550,0 };
	Vector3 point4{ 50,550,0 };

	m_waypoints.push_back(point4);
	m_waypoints.push_back(point3);
	m_waypoints.push_back(point2);
	m_waypoints.push_back(point1);


}

RotateStageGimmick_01::RotateStageGimmick_01(std::vector<Vector3> waypoints) :
	m_nextWaypoint(0),
	m_waypoints(waypoints),
	m_speed(NORMAL_MOVE_SPEED),
	m_moveDirection(Vector3::Zero),
	m_state(State::Normal),
	m_elapsedSpeedUpSec(0.0f)
{
}

void RotateStageGimmick_01::Init()
{

	AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, 30), CollisionType::Ignore);

	AddCollision(std::make_unique<Collision::AABB>(Vector3(0,20,0), Vector3(1200, 40, 0)), CollisionType::Sensor);
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(70, 600, 0)), CollisionType::Sensor);

	m_graphHandle.resize(static_cast<int>(State::Max));

	for (int i = 0; i < m_graphHandle.size(); i++) {
		m_graphHandle[i].resize(ANIMATION_COUNT);
	}

	std::vector<int>graphHandle;

	//アニメーションの数要素の確保
	graphHandle.resize(LOAD_ANIMATION_COUNT);
	//アニメーション画像の読み込み
	LoadDivGraph(GARAPH_HANDLE_FILE_PATH, LOAD_ANIMATION_COUNT, ANIMATION_COUNT, 2, 24, 24, graphHandle.data());

	for (int i = 0; i < ANIMATION_COUNT; i++) {
		m_graphHandle[static_cast<int>(State::Normal)][i] = graphHandle[i + 8];
	}

	for (int i = 0; i < ANIMATION_COUNT; i++) {
		m_graphHandle[static_cast<int>(State::SpeedUp)][i] = graphHandle[i];
	}

	std::vector<Animation::Data>animData;

	animData.resize(static_cast<int>(State::Max));

	for (int i = 0; i < animData.size(); i++) {
		animData[i].index = i;
		animData[i].isForcePlay = false;
		animData[i].afterEndPlayAnimIndex = i;
	}

	m_animController = std::make_unique<AnimationController>(m_graphHandle, animData, &m_transform.position);
	m_animController->PlayAnimation(0);

}

void RotateStageGimmick_01::Update(float deltaTime)
{

	if (m_state == State::SpeedUp) {

		m_elapsedSpeedUpSec += deltaTime;

		if (m_elapsedSpeedUpSec > SPPED_UP_DURATION)ChangeStateNormal();
	}

	m_animController->Update(deltaTime);

	//目的地点への角度
	float targetAngleRad = MyMath::ToTargetAngleRad(m_transform.position, m_waypoints[m_nextWaypoint]);

	//移動方向を計算
	m_moveDirection = Vector3(cosf(targetAngleRad), sinf(targetAngleRad), 0.0f);
	//移動
	m_transform.position += m_moveDirection * m_speed * deltaTime;

	//目標地点との距離を計算
	float distanceSq = (m_transform.position - m_waypoints[m_nextWaypoint]).GetSqLength();
	//コリジョンの更新
	for (const auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}
	//距離の方が大きければ処理しない
	if (distanceSq > MyMath::DISTANCE_NEARY_ZERO_SQ)return;
	//次の地点に移動
	m_nextWaypoint++;
	//次の地点があれば処理しない
	if (m_nextWaypoint < m_waypoints.size())return;
	//次の地点がないので最初の地点設定する
	m_nextWaypoint = 0;

}

void RotateStageGimmick_01::Draw()
{

	float drawAngle = MyMath::ToTargetAngleRad(m_transform.position, m_waypoints[m_nextWaypoint]);

	m_animController->Draw(DRAW_SCALE, drawAngle);

}

void RotateStageGimmick_01::End()
{

}

void RotateStageGimmick_01::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
}

void RotateStageGimmick_01::OnHitPlayer(Player* pPlayer, const CollisionData& playerCollisionData, const CollisionData& myData)
{

	if (myData.type == CollisionType::Ignore) {
		Vector3 knockbackDirection = Vector3::Zero;
		//X軸の移動成分を計算
		float moveXAxis = cosf(MyMath::ToTargetAngleRad(m_transform.position, m_waypoints[m_nextWaypoint]));
		//進行方向にノックバックを設定する
		knockbackDirection.x = moveXAxis > 0 ? 1 : -1;

 		pPlayer->Damage(DAMAGE, knockbackDirection);
	}

	else if (myData.type == CollisionType::Sensor) {
		//既にスピードアップ状態なら処理しない
		if (m_state == State::SpeedUp)return;
		//プレイヤーへの方向
		Vector3 toPlayer = pPlayer->GetPosition() - m_transform.position;
		toPlayer = toPlayer.GetNormalize();
		//内積を求める
		float dot = Vector3::Dot(toPlayer, m_moveDirection);
		//進行角度とほぼ一致していなければ処理しない
		if (dot < cosf(10 * MyMath::ToRadian))return;
		//ステートの変更
		ChangeStateSpeedUp();

	}

}

void RotateStageGimmick_01::HitToCharacter(CharacterBase* pHitCharacter, const CollisionData& characterCollisionData, const CollisionData& myData)
{
}

void RotateStageGimmick_01::ChangeStateNormal()
{
	//パラメータの変更
	m_speed = NORMAL_MOVE_SPEED;
	m_state = State::Normal;
	//アニメーションの再生
	m_animController->PlayAnimation(static_cast<int>(State::Normal));

}

void RotateStageGimmick_01::ChangeStateSpeedUp()
{
	//状態の変更
	m_state = State::SpeedUp;
	//タイマーのリセット
	m_elapsedSpeedUpSec = 0;
	//速度の変更
	m_speed = SPPED_UP_MOVE_SPEED;
	//アニメーションの再生
	m_animController->PlayAnimation(static_cast<int>(State::SpeedUp));
}
