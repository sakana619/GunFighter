#include "Player.h"
#include"../GameObject/Character/CharacterBase.h"
#include"../GameObject/Bullet/BulletManager.h"

#include<DxLib.h>
#include<string>
#include<cassert>
#include"../GameObject/Character/Player/PlayerShoot.h"
#include"../System/SoundManager.h"
#include"../System/Time.h"
#include"../UI/Menu/GameMainMenu.h"
#include"../Utility/Input.h"

namespace {
	//待機アニメーションのファイルパス
	const char* const IDLE_ANIMATION_PATH = ".\\Resource\\Player\\Player-idle\\player-idle";
	//走りアニメーションのファイルパス
	const char* const RUN_ANIMATION_PATH = ".\\Resource\\Player\\player-run\\player-run";
	//射撃アニメーションのファイルパス
	const char* const SHOOT_ANIMATION_PATH = ".\\Resource\\Player\\Player-shoot\\player-shoot";
	//走り撃ちのアニメーションのファイルパス
	const char* const RUN_SHOOT_ANIMATION_PATH = ".\\Resource\\Player\\Player-run-shoot\\player-run-shoott";
	//ジャンプアニメーションのファイルパス
	const char* const JUMP_ANIMATION_PATH = ".\\Resource\\Player\\Player-jump\\player-jump";
	//ジャンプアニメーションのファイルパス
	const char* const KNOCKBACK_ANIMATION_PATH = ".\\Resource\\Player\\Player-Hurt\\player-hurt";
	//死亡アニメーションのファイルパス
	const char* const DEAD_ANIMATION_PATH = ".\\Resource\\Player\\Player-dead\\player-dead";
	//最大体力
	constexpr int MAX_HP = 70;

	//コリジョンサイズ
	constexpr Vector3 BODY_COLLISION_SIZE{ 35.0f,45.0f,0 };
	//足コリジョンサイズ
	constexpr Vector3 FOOT_COLLISION_SIZE{ 40.0f,10.0f,0 };
	//足コリジョンオフセット
	constexpr Vector3 FOOT_COLLISION_OFFSET{ 0.0f,26.0f,0 };

	//移動速度
	constexpr float MOVE_SPEED = 200.0f;

	//重力
	constexpr float GRAVITY = 2400.0f;
	//ジャンプ力
	constexpr float JUMP_POWER = -600.0f;
	//ジャンプ長押し中のジャンプ力
	constexpr float JUNP_HOLD_POWER = -60.0f;
	//ジャンプ長押し受付時間
	constexpr float JUMP_HOLD_RECEPTION_SEC = 0.15f;

	//初期座標
	constexpr Vector3 INIT_POS = { 200.0f, 200.0f, 0.0f };

	//無敵時間
	constexpr float INVINCIBLE_TIME_SEC = 1.0f;

	//通常時の表示サイズ
	constexpr float DEFAULT_DRAW_SCALE = 1.5f;
	//死亡時の表示サイズ
	constexpr float DEATHANIM_DRAW_SCALE = 10.0f;

	//ノックバック力
	constexpr float KNOCKBACK_FORCE = 100.0f;
	//ノックバック減少値
	constexpr float KNOCKBACK_DECREASE = 100.0f;
	//移動可能なノックバック量
	constexpr float MOVEABLE_KNOCKBACK_FORCE = 10.0f;

	//死亡時のタイムスケール
	constexpr float DEATH_EFFECT_TIME_SCALE = 0.5f;

}

Player::Player(BulletManager* pBulletManager, GameMainMenu* pPlayerUIMenu) :
	m_pShoot(std::make_unique<PlayerShoot>(pBulletManager,pPlayerUIMenu)),
	m_remainingInvincibleSec(0.0f),
	m_drawScale(DEFAULT_DRAW_SCALE),
	m_knockbackDirection(Vector3::Zero),
	m_knockBackForce(0.0f),
	m_jumpHoldTimer(0.0f),
	m_isOnGround(false),
	m_prevIsOnGround(false),
	m_pUIMenu(pPlayerUIMenu)
{
}

Player::~Player()
{
}

void Player::Init()
{
	//コリジョンの追加
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, BODY_COLLISION_SIZE), CollisionType::Body);
	//AddCollision(std::make_unique<Collision::AABB>(FOOT_COLLISION_OFFSET, FOOT_COLLISION_SIZE), CollisionType::Foot);
	
	//アニメーションの読み込み
	InitAnimation();
	//タグの設定
	m_collisionTag = CollisionTag::Player;
	//HPの設定
	m_hp = MAX_HP;
	//UIの表示
	m_pUIMenu->Open();
	//HPの設定
	m_pUIMenu->SetPlayerMaxHP(MAX_HP);
	m_pUIMenu->SetPlayerHP(m_hp);
	//初期座標に設定
	m_transform.position = INIT_POS;

}

void Player::Update(float deltaTime)
{

	//アニメーションの更新
	m_animController->Update(deltaTime);

	if (m_isDead)return;


	//ノックバックの更新
	UpdateResolveKnockback(deltaTime);

	//移動の更新
	UpdateInputMove(deltaTime);
	//接地判定の更新
	m_prevIsOnGround = m_isOnGround;
	m_isOnGround = false;
	//重力の加算
	m_fallSpeed += GRAVITY * deltaTime;
	m_transform.position.y += m_fallSpeed * deltaTime;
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

	if (otherData.type == CollisionType::Sensor || otherData.type != CollisionType::Body)return;

	//押し戻し量
	Vector3 push = result.normal * result.penetration;

	CollisionTag otherTag = other->GetCollisionTag();

	if (otherTag == CollisionTag::Map || otherTag == CollisionTag::Gimmick) {

		//Y軸のマップとの衝突なら
		if (MyMath::Abs(result.normal.y) > 0) {
			//下方向の衝突か判定
			if (result.normal.y < 0) {
				//地面に着地したタイミングか判定
				if (!m_prevIsOnGround && !m_isOnGround) {
					//SEの再生
					SoundManager::GetInstance().PlaySe(Sound::SE::Landing);
				}
				//地面着地状態に設定
				m_isOnGround = true;

			}

			//落下速度を0にする
			m_fallSpeed = 0;

			//押し戻し
			m_transform.position.y += push.y;
			//ジャンプ中ならアニメーションの変更
			if (IsJumping())PlayAction(Animation::PlayerAction::Idle);

		}
		else {
			m_transform.position += push;
		}

	}

	for (auto& collision : m_collisions) {
		collision.shape->SetCenterPos(m_transform.position);
	}


}

void Player::Damage(int damage, Vector3 knockDirection)
{
	//無敵時間中なら処理しない
	if (m_remainingInvincibleSec > 0 || m_knockBackForce > 0)return;

	//HPを減らす
	m_hp -= damage;
	//UIの更新
	m_pUIMenu->SetPlayerHP(m_hp);
	//SEの再生
	SoundManager::GetInstance().PlaySe(Sound::SE::Damage);

	//ノックバック方向があるか判定
	if (knockDirection.GetSqLength() > 0) {
		//ノックバックの適応
		m_knockbackDirection = knockDirection;
		m_knockBackForce = KNOCKBACK_FORCE;
		//アニメーション再生の実行
		m_animController->StopAnimation();
		PlayAction(Animation::PlayerAction::Knockback);
	}


	if (m_hp <= 0) {
		PlayDeathAction();
	}
	
}

bool Player::GetIsDownwardInput() const
{
	//PAD_INPUT_5 = Sキー
	return Input::IsDown(PAD_INPUT_5);
}

void Player::PlayAction(Animation::PlayerAction action)
{

	if (m_isDead)return;

	//アニメーションの再生
	m_animController->PlayAnimation(static_cast<int>(action));

}

bool Player::IsFinishedDeathAction()
{
	return !m_animController->GetIsPlaying() && m_isDead;
}

void Player::UpdateResolveKnockback(float deltaTime)
{
	//ノックバック量がなければ処理しない
	if (m_knockBackForce <= 0)return;
	//ノックバック
	m_transform.position += m_knockbackDirection * m_knockBackForce * deltaTime;
	//ノックバック量の減少
	m_knockBackForce -= KNOCKBACK_DECREASE * deltaTime;
	//ノックバック量があるなら処理しない
	if (m_knockBackForce > 0)return;
	//アニメーションの適応
	m_animController->StopAnimation();
	PlayAction(Animation::PlayerAction::Idle);

	//無敵時間を適応
	m_remainingInvincibleSec = INVINCIBLE_TIME_SEC;
	//点滅の処理開始
	m_animController->StartBlink(INVINCIBLE_TIME_SEC);

}

void Player::UpdateInputMove(float deltaTime)
{
	//移動速度の計算
	float moveSpeed = MOVE_SPEED * deltaTime;

	Animation::PlayerAction nextAnim = Animation::PlayerAction::Idle;

	//ノックバック量が移動可能なノックバック量より大きければ処理しない
	if (m_knockBackForce > MOVEABLE_KNOCKBACK_FORCE) return;

	if (Input::IsDown(PAD_INPUT_6)) {
		m_direction = Direction::Right;
		m_transform.position.x += moveSpeed;
		nextAnim = IsShooting() ? Animation::PlayerAction::RunShoot : Animation::PlayerAction::Run;
	}

	if (Input::IsDown(PAD_INPUT_4)) {
		m_direction = Direction::Left;
		m_transform.position.x -= moveSpeed;
		nextAnim = IsShooting() ? Animation::PlayerAction::RunShoot : Animation::PlayerAction::Run;
	}

	if (Input::IsPressed(PAD_INPUT_10) && m_isOnGround) {
		//ジャンプの処理
		m_fallSpeed += JUMP_POWER;
		PlayAction(Animation::PlayerAction::Jump);
		//SEの再生
		SoundManager::GetInstance().PlaySe(Sound::SE::Jump);
		//受付時間のリセット
		m_jumpHoldTimer = 0.0f;

	}
	else if (!m_isOnGround && m_jumpHoldTimer < JUMP_HOLD_RECEPTION_SEC) {
		//ジャンプボタン入力中か判定
		if (Input::IsDown(PAD_INPUT_10)) {
			//入力時間を加算
			m_jumpHoldTimer += deltaTime;
			//ジャンプの高さを上げる
			m_fallSpeed += JUNP_HOLD_POWER;
		}
		//入力時間を終了
		else m_jumpHoldTimer = JUMP_HOLD_RECEPTION_SEC;
	}

	//ジャンプ中ならジャンプアニメーション
	if (IsJumping())nextAnim = Animation::PlayerAction::Jump;
	//射撃状態なら射撃アニメーション
	if (m_animController->GetPlayingAnimIndex() == static_cast<int>(Animation::PlayerAction::Shoot))nextAnim = Animation::PlayerAction::Shoot;
	//次のアニメーションと今のアニメーションが同じなら処理しない
	if (m_animController->GetPlayingAnimIndex() == static_cast<int>(nextAnim))return;

	//次のアニメーションの再生
	m_animController->StopAnimation();
	PlayAction(nextAnim);

}

bool Player::IsJumping()
{
	//ジャンプアニメーション中ならtrue
	return m_animController->GetPlayingAnimIndex() == static_cast<int>(Animation::PlayerAction::Jump);
}

bool Player::IsShooting()
{

	int currentAnimIndex = m_animController->GetPlayingAnimIndex();
	//再生中のアニメーションが射撃か走り撃ちならtrue
	return currentAnimIndex == static_cast<int>(Animation::PlayerAction::Shoot) || currentAnimIndex == static_cast<int>(Animation::PlayerAction::RunShoot);

}

void Player::InitAnimation()
{
	//アニメーションの数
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

	//走り撃ちアニメーションの番号
	int runShootAnimID = static_cast<int>(Animation::PlayerAction::RunShoot);
	//走り撃ちアニメーションの総フレーム数
	int runShootAnimFrameCount = 6;
	//要素の確保
	m_graphHandle[runShootAnimID].reserve(runShootAnimFrameCount);

	for (int i = 0; i < runShootAnimFrameCount; i++) {
		//ファイルパスの作成
		std::string filePath = RUN_SHOOT_ANIMATION_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "プレイヤーの走り撃ちアニメーション読み込み失敗");
		//画像の追加
		m_graphHandle[runShootAnimID].push_back(graph);

	}

	//ジャンプアニメーションの番号
	int jumpAnimID = static_cast<int>(Animation::PlayerAction::Jump);
	//ジャンプアニメーションの総フレーム数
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

	//ノックバックアニメーションの番号
	int knockbackAnimID = static_cast<int>(Animation::PlayerAction::Knockback);
	//ノックバックアニメーションの総フレーム数
	int knockbackAnimFrameCount = 2;
	//要素の確保
	m_graphHandle[knockbackAnimID].reserve(knockbackAnimFrameCount);

	for (int i = 0; i < knockbackAnimFrameCount; i++) {
		//ファイルパスの作成
		std::string filePath = KNOCKBACK_ANIMATION_PATH + std::to_string(i + 1) + ".png";
		//画像の読み込み
		int graph = LoadGraph(filePath.c_str());
		//失敗していたら警告
		assert(graph != -1 && "プレイヤーのノックバックアニメーション読み込み失敗");
		//画像の追加
		m_graphHandle[knockbackAnimID].push_back(graph);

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
	//ジャンプアニメーション設定
	m_animData[runAnimID].isForcePlay = false;

	//ノックバックアニメーションの設定
	m_animData[knockbackAnimID].afterEndPlayAnimIndex = knockbackAnimID;

	m_animController = std::make_unique<AnimationController>(m_graphHandle, m_animData, &m_transform.position);
	m_animController->PlayAnimation(idleAnimID);

}

void Player::PlayDeathAction()
{
	//既に死んでいたら処理しない
	if (m_isDead)return;
	//HPの設定
	m_hp = 0;
	m_pUIMenu->SetPlayerHP(m_hp);
	//アニメーションの再生
	m_animController->StopAnimation();
	PlayAction(Animation::PlayerAction::Dead);

	//死亡状態に設定
	m_isDead = true;
	m_drawScale = DEATHANIM_DRAW_SCALE;

	//死亡時のタイムスケールに設定する
	Time::SetTimeScale(DEATH_EFFECT_TIME_SCALE);

}
