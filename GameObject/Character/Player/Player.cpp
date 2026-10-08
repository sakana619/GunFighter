#include "Player.h"
#include"../GameObject/Character/CharacterBase.h"
#include"../GameObject/Bullet/BulletManager.h"

#include<DxLib.h>
#include<string>
#include<cassert>
#include"../GameObject/Character/Player/PlayerShoot.h"
#include"../System/Time.h"
#include"../UI/Menu/PlayerUIMenu.h"
#include"../Utility/Input.h"

namespace {
	//待機アニメーションのファイルパス
	const char* const IDLE_ANIMATION_PATH = ".\\Resource\\Player\\Player-idle\\player-idle";
	//走りアニメーションのファイルパス
	const char* const RUN_ANIMATION_PATH = ".\\Resource\\Player\\player-run\\player-run";
	//射撃アニメーションのファイルパス
	const char* const SHOOT_ANIMATION_PATH = ".\\Resource\\Player\\Player-shoot\\player-shoot";
	//ジャンプアニメーションのファイルパス
	const char* const JUMP_ANIMATION_PATH = ".\\Resource\\Player\\Player-jump\\player-jump";
	//死亡アニメーションのファイルパス
	const char* const DEAD_ANIMATION_PATH = ".\\Resource\\Player\\Player-dead\\player-dead";
	//最大体力
	constexpr int MAX_HP = 100;

	//移動速度
	constexpr float MOVE_SPEED = 100.0f;
	//重力
	constexpr float GRAVITY = 45.0f;
	//ジャンプ力
	constexpr float JUMP_POWER = -20.0f;
	//無敵時間
	constexpr float INVINCIBLE_TIME_SEC = 1.0f;

	//通常時の表示サイズ
	constexpr float DEFAULT_DRAW_SCALE = 1.5f;
	//死亡時の表示サイズ
	constexpr float DEATHANIM_DRAW_SCALE = 10.0f;

}

Player::Player(BulletManager* pBulletManager, PlayerUIMenu* pPlayerUIMenu) :
	m_pShoot(std::make_unique<PlayerShoot>(pBulletManager,pPlayerUIMenu)),
	m_remainingInvincibleSec(0.0f),
	m_drawScale(DEFAULT_DRAW_SCALE),
	m_pUIMenu(pPlayerUIMenu)
{
}

Player::~Player()
{
}

void Player::Init()
{
	//コリジョンの追加
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(50, 50, 0)), CollisionType::Body);
	//アニメーションの読み込み
	InitAnimation();
	//タグの設定
	m_collisionTag = CollisionTag::Player;
	//HPの設定
	m_hp = MAX_HP;
	//UIの表示
	m_pUIMenu->Open();
	//HPの設定
	m_pUIMenu->SetMaxHP(MAX_HP);
	m_pUIMenu->SetHP(m_hp);

	m_transform.position = Vector3(200, 200, 0);

}

void Player::Update(float deltaTime)
{

	//アニメーションの更新
	m_animController->Update(deltaTime);

	if (m_isDead)return;

	//移動の更新
	UpdateInputMove(deltaTime);
	//重力の加算
	m_fallSpeed += GRAVITY * deltaTime;
	m_transform.position.y += m_fallSpeed;
	//射撃処理の更新
	m_pShoot->Update(deltaTime, this);

	//無敵時間中か判定
	if (m_remainingInvincibleSec > 0) {
		m_remainingInvincibleSec -= deltaTime;
	}

	//コリジョンの更新
	for (auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}

}

void Player::Draw()
{

	m_animController->Draw(m_drawScale, 0.0f, m_direction);

	for (auto& collision : m_collisions) {
		collision.shape->DrawCollisionShape();
	}

}

void Player::End()
{

	for (int i = 0; i < m_graphHandle.size(); i++) {
		for (int j = 0; j < m_graphHandle[i].size(); j++) {

			DeleteGraph(m_graphHandle[i][j]);

		}
	}

}

void Player::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
	//衝突していないなら即時リターン
	if (!result.isHit)return;

	other->OnHitPlayer(this, myData, otherData);

	//上の処理でコリジョンが無効になっている可能性があるのでチェック
	if (!otherData.shape->GetActive())return;

	//押し戻し量
	Vector3 push = result.normal * result.penetration;

	CollisionTag otherTag = other->GetCollisionTag();

	//Y軸のマップとの衝突なら
	if (MyMath::Abs(result.normal.y) > 0 && myData.type == CollisionType::Body && otherTag == CollisionTag::Map) {
		//落下速度を0にする
		m_fallSpeed = 0;
		//押し戻し
		m_transform.position.y += push.y;
		//ジャンプ中ならアニメーションの変更
		if (IsJumping()) {
			PlayAction(Animation::PlayerAction::Idle);
		}

	}
	else if (otherTag == CollisionTag::Map) {
		m_transform.position += push;
	}

	for (auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}


}

void Player::Damage(int damage)
{
	//無敵時間中なら処理しない
	if (m_remainingInvincibleSec > 0)return;
	//無敵時間を適応
	m_remainingInvincibleSec = INVINCIBLE_TIME_SEC;

	m_animController->StartBlink(INVINCIBLE_TIME_SEC);

	//HPを減らす
	m_hp -= damage;
	//UIの更新
	m_pUIMenu->SetHP(m_hp);

	if (m_hp <= 0) {
		PlayDeathEffect();
	}
	
}

bool Player::GetIsDownwardInput() const
{
	return Input::IsDown(PAD_INPUT_5);
}

void Player::PlayAction(Animation::PlayerAction action)
{

	if (m_isDead)return;

	//アニメーションの再生
	m_animController->PlayAnimation(static_cast<int>(action));

}

void Player::UpdateInputMove(float deltaTime)
{

	if (m_animController->GetIsForcePlay())return;

	float moveSpeed = MOVE_SPEED * deltaTime;

	Animation::PlayerAction nextAnim = Animation::PlayerAction::Idle;

	if (Input::IsDown(PAD_INPUT_6)) {
		m_direction = Direction::Right;
		m_transform.position.x += moveSpeed;
		nextAnim = Animation::PlayerAction::Run;
	}

	if (Input::IsDown(PAD_INPUT_4)) {
		m_direction = Direction::Left;
		m_transform.position.x -= moveSpeed;
		nextAnim = Animation::PlayerAction::Run;
	}

	if (Input::IsPressed(PAD_INPUT_10) && m_fallSpeed == 0) {
		//ジャンプの処理
		m_fallSpeed += JUMP_POWER;
		PlayAction(Animation::PlayerAction::Jump);
	}

	if (IsJumping())nextAnim = Animation::PlayerAction::Jump;

	PlayAction(nextAnim);

}

bool Player::IsJumping()
{
	//ジャンプアニメーション中ならtrue
	return m_animController->GetPlayingAnimIndex() == static_cast<int>(Animation::PlayerAction::Jump);
}

void Player::InitAnimation()
{

	int animCount = static_cast<int>(Animation::PlayerAction::Max);

	//アニメーションの数にサイズの変更
	m_graphHandle.resize(animCount);

	//待機アニメーションの番号
	int idleAnimID = static_cast<int>(Animation::PlayerAction::Idle);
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
	int runAnimID = static_cast<int>(Animation::PlayerAction::Run);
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
	int shootAnimID = static_cast<int>(Animation::PlayerAction::Shoot);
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
	int jumpAnimID = static_cast<int>(Animation::PlayerAction::Jump);
	//死亡アニメーションの総フレーム数
	int jumpAnimFrameCount = 1;
	//要素の確保
	m_graphHandle[jumpAnimID].reserve(jumpAnimFrameCount);

	for (int i = 0; i < jumpAnimFrameCount; i++) {
		//ファイルパスの作成
		std::string filePath = JUMP_ANIMATION_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "プレイヤーのジャンプアニメーション読み込み失敗");
		//画像の追加
		m_graphHandle[jumpAnimID].push_back(graph);

	}

	//死亡アニメーションの番号
	int deadAnimID = static_cast<int>(Animation::PlayerAction::Dead);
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


	m_animData.resize(animCount);

	//アニメーションのデータ設定
	for (int i = 0; i < animCount; i++) {

		m_animData[i].index = i;
		m_animData[i].afterEndPlayAnimIndex = idleAnimID;
		m_animData[i].isForcePlay = i == idleAnimID ? false : true;

	}
	//ジャンプアニメーションの設定
	m_animData[jumpAnimID].isForcePlay = false;
	m_animData[jumpAnimID].afterEndPlayAnimIndex = jumpAnimID;

	//死亡アニメーションの設定
	m_animData[deadAnimID].afterEndPlayAnimIndex = -1;

	m_animData[runAnimID].isForcePlay = false;

	m_animController = std::make_unique<AnimationController>(m_graphHandle, m_animData, &m_transform.position);
	m_animController->PlayAnimation(idleAnimID);

}

void Player::PlayDeathEffect()
{
	//既に死んでいたら処理しない
	if (m_isDead)return;
	//HPの設定
	m_hp = 0;
	m_pUIMenu->SetHP(m_hp);
	//アニメーションの再生
	m_animController->StopAnimation();
	PlayAction(Animation::PlayerAction::Dead);

	//死亡状態に設定
	m_isDead = true;
	m_drawScale = DEATHANIM_DRAW_SCALE;

	Time::SetTimeScale(0.5f);


}
