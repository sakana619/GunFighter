#include "Player.h"
#include"../GameObject/Character/CharacterBase.h"
#include"../GameObject/Bullet/BulletManager.h"

#include<DxLib.h>
#include<string>
#include<cassert>
#include"../Utility/Input.h"

namespace {
	//待機アニメーションのファイルパス
	const char* const IDLE_ANIMATION_PATH = ".\\Resource\\Player\\Player-idle\\player-idle";
	//走りアニメーションのファイルパス
	const char* const RUN_ANIMATION_PATH = ".\\Resource\\Player\\player-run\\player-run";
	//射撃アニメーションのファイルパス
	const char* const SHOOT_ANIMATION_PATH = ".\\Resource\\Player\\Player-shoot\\player-shoot";
	//死亡アニメーションのファイルパス
	const char* const DEAD_ANIMATION_PATH = ".\\Resource\\Player\\Player-dead\\player-dead";
	//移動速度
	constexpr float MOVE_SPEED = 100.0f;
	//重力
	constexpr float GRAVITY = 13.0f;
	//ジャンプ力
	constexpr float JUMP_POWER = -100.0f;
	//射撃間隔
	constexpr float SHOOT_INTERVAL_SEC = 1.0f;
}

Player::Player(BulletManager* pBullletManager):
	m_state(Action::Idle),
	m_pBulletManager(pBullletManager)
{
}

Player::~Player()
{
}

void Player::Init()
{

	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(100, 100, 0)), CollisionType::Body);

	InitAnimation();

	m_collisionTag = CollisionTag::Player;

	m_transform.position = Vector3(200, 200, 0);

}

void Player::Update(float deltaTime)
{

	m_animController->Update(deltaTime);

	UpdateInputMove(deltaTime);

	m_fallSpeed += GRAVITY * deltaTime;
	m_transform.position.y += m_fallSpeed * deltaTime;

	//コリジョンの更新
	for (auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}

}

void Player::Draw()
{

	m_animController->Draw(1, m_direction);

	for (auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

	DrawCircle(m_targetPoint.x, m_targetPoint.y, 10, 0xff0000, TRUE);

}

void Player::End()
{
}

void Player::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
	//衝突していないなら即時リターン
	if (!result.isHit)return;

	other->OnHitPlayer(this, myData);

	//押し戻し量
	Vector3 push = result.normal * result.penetration;

	//下方向に当たっていれば
	if (result.normal.y < 0 && myData.type == CollisionType::Body && other->GetCollisionTag() == CollisionTag::Map) {
		m_fallSpeed = 0;
		m_transform.position.y += push.y;
	}
	else {
		m_transform.position += push;
	}

	for (auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}


}

void Player::Damage(int damage)
{
	//HPを減らす
	m_hp -= damage;

	if (m_hp < 0) {
		m_hp = 0;
		PlayAction(Action::Dead);
	}
	
}

bool Player::GetIsDownwradInput() const
{
	return Input::IsDown(PAD_INPUT_5);
}

void Player::UpdateInputMove(float deltaTime)
{

	float moveSpeed = MOVE_SPEED * deltaTime;

	if (Input::IsDown(PAD_INPUT_6)) {
		m_direction = Direction::Right;
		m_transform.position.x += moveSpeed;
	}

	if (Input::IsDown(PAD_INPUT_4)) {
		m_direction = Direction::Left;
		m_transform.position.x -= moveSpeed;
	}

	int mouseX, mouseY;
	//マウスの座標を取得
	GetMousePoint(&mouseX, &mouseY);

	m_targetPoint.x = mouseX;
	m_targetPoint.y = mouseY;
	//ターゲット座標への角度を求める
	float toTargetAngleRad = atan2f(m_targetPoint.y - m_transform.position.y, m_targetPoint.x - m_transform.position.x);

	m_shootTimerSec += deltaTime;

	if (m_shootTimerSec > SHOOT_INTERVAL_SEC) {
		if ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0) {
			m_shootTimerSec = 0;
			m_pBulletManager->Shoot(this, toTargetAngleRad);
		}
	}


	if (Input::IsPressed(PAD_INPUT_10)) {
		//ジャンプの処理
		m_fallSpeed += JUMP_POWER;

	}

}

void Player::PlayAction(Action action)
{

	m_state = action;
	//アニメーションの再生
	m_animController->PlayAnimation(m_animData[static_cast<int>(m_state)]);

}

void Player::InitAnimation()
{

	int animCount = static_cast<int>(Animation::PlayerAnimation::Max);

	//アニメーションの数にサイズの変更
	m_graphHandle.resize(animCount);

	//待機アニメーションの番号
	int idleAnimID = static_cast<int>(Action::Idle);
	//待機アニメーションの総フレーム数
	int idleAnimFrameCount = 6;
	//要素の確保
	m_graphHandle[idleAnimID].reserve(idleAnimFrameCount);

	for (int i = 0; i < idleAnimFrameCount; i++) {
		//ファイルパスの作成
		std::string filePath = IDLE_ANIMATION_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "プレイヤーの待機アニメーション読み込み失敗");
		//画像の追加
		m_graphHandle[idleAnimID].push_back(graph);

	}

	//走りアニメーションの番号
	int runAnimID = static_cast<int>(Action::Run);
	//走りアニメーションの総フレーム数
	int runAnimFrameCount = 6;
	//要素の確保
	m_graphHandle[runAnimID].reserve(runAnimFrameCount);

	for (int i = 0; i < runAnimFrameCount; i++) {
		//ファイルパスの作成
		std::string filePath = RUN_ANIMATION_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "プレイヤーの走りアニメーション読み込み失敗");
		//画像の追加
		m_graphHandle[runAnimID].push_back(graph);

	}

	//射撃アニメーションの番号
	int shootAnimID = static_cast<int>(Action::Shoot);
	//射撃アニメーションの総フレーム数
	int shootAnimFrameCount = 3;
	//要素の確保
	m_graphHandle[shootAnimID].reserve(shootAnimFrameCount);

	for (int i = 0; i < shootAnimFrameCount; i++) {
		//ファイルパスの作成
		std::string filePath = SHOOT_ANIMATION_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "プレイヤーの射撃アニメーション読み込み失敗");
		//画像の追加
		m_graphHandle[shootAnimID].push_back(graph);

	}

	//死亡アニメーションの番号
	int deadAnimID = static_cast<int>(Action::Dead);
	//死亡アニメーションの総フレーム数
	int deadAnimFrameCount = 5;
	//要素の確保
	m_graphHandle[deadAnimID].reserve(deadAnimFrameCount);

	for (int i = 0; i < deadAnimFrameCount; i++) {
		//ファイルパスの作成
		std::string filePath = DEAD_ANIMATION_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "プレイヤーの死亡アニメーション読み込み失敗");
		//画像の追加
		m_graphHandle[deadAnimID].push_back(graph);

	}

	m_animController = std::make_unique<AnimationController>(m_graphHandle, &m_transform.position);

	m_animData.resize(animCount);

	//アニメーションのデータ設定
	for (int i = 0; i < animCount; i++) {

		m_animData[i].index = i;
		m_animData[i].isForcePlay = false;
		m_animData[i].isLoop = true;

	}

	m_animController->PlayAnimation(m_animData[idleAnimID]);

}
