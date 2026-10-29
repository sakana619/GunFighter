#include "BarrierGeneratorGimmick_02.h"
#include"../GameObject/Stage/Gimmick/GimmickBase.h"

#include<DxLib.h>
#include"../GameObject/Animation/AnimationController.h"
#include"../GameObject/Bullet/BulletBase.h"
#include"../System/SoundManager.h"
#include"../UI/UIGauge.h"

namespace {

	const char* const EFFECTIVE_GRAPH_FILE_PATH = ".\\Resource\\Gimmick\\BarrierGenerator_Effective.png";
	const char* const BROKEN_GRAPH_FILE_PATH = ".\\Resource\\Gimmick\\BarrierGenerator_Broken.png";

	constexpr int GRAPH_FRAME_COUNT = 20;

	constexpr int GRAPH_DIVIDE_SIZE = 32;

	constexpr float DRAW_SCALE = 1.2f;

	const char* const ACTIVETE_GAUGE_GRAPH_FILE_PATH = ".\\Resource\\Gimmick\\BarrierGenerator_Gauge.png";
	const char* const ACTIVETE_GAUGE_BG_GRAPH_FILE_PATH = ".\\Resource\\Gimmick\\BarrierGenerator_Gauge_BG.png";

	//ゲージのオフセット
	constexpr Vector3 ACTIVATE_GAUGE_OFFSET_POS{ 0.0f,-25.0f,0.0f };
	//ゲージのサイズX
	constexpr float ACTIVETE_GAUGE_SIZE_X = 30;
	//ゲージのサイズY
	constexpr float ACTIVETE_GAUGE_SIZE_Y = 20;
	//ダメージ時の点滅時間
	constexpr float DAMAGE_BLINCK_DURATION = 0.6f;

	//最大HP
	constexpr int MAX_HP = 30;
	//再起動までの時間
	constexpr float ACTIVATE_TIME = 15.0f;
	//ヒット時の再起動までの時間減少割合
	constexpr float ON_HIT_TIME_DECREASE_RATE = 0.35f;

}

BarrierGeneratorGimmick_02::BarrierGeneratorGimmick_02() :
	m_state(State::Effective),
	m_hp(),
	m_activateTimer(0.0f)
{
}

void BarrierGeneratorGimmick_02::Init()
{
	//コリジョンの追加
	AddCollision(std::make_unique<Collision::AABB>(Vector3::Zero, Vector3(40, 40, 0)), CollisionType::Body);

	//HPの設定
	m_hp = MAX_HP;

	//アニメーションの読み込み

	//ステートの最大数
	int stateMaxCount = static_cast<int>(State::Max);

	//要素数の変更
	m_graphHandle.resize(stateMaxCount);

	for (auto& stateGraph : m_graphHandle) {
		//要素数の変更
		stateGraph.resize(GRAPH_FRAME_COUNT);
	}

	//有効時の画像の読み込み
	LoadDivGraph(
		EFFECTIVE_GRAPH_FILE_PATH,
		GRAPH_FRAME_COUNT, 20, 1,
		GRAPH_DIVIDE_SIZE, GRAPH_DIVIDE_SIZE,
		m_graphHandle[static_cast<int>(State::Effective)].data());

	//無効時の画像の読み込み
	LoadDivGraph(
		BROKEN_GRAPH_FILE_PATH,
		GRAPH_FRAME_COUNT, 20, 1,
		GRAPH_DIVIDE_SIZE, GRAPH_DIVIDE_SIZE,
		m_graphHandle[static_cast<int>(State::Broken)].data());

	std::vector<Animation::Data> animData;
	animData.resize(stateMaxCount);

	//アニメーションのデータの設定
	for (int i = 0; i < stateMaxCount; i++) {
		animData[i].index = i;
		animData[i].afterEndPlayAnimIndex = i;
		animData[i].isForcePlay = false;
	}

	m_animController = std::make_unique<AnimationController>(m_graphHandle, animData, &m_transform.position);

	m_animController->PlayAnimation(static_cast<int>(State::Effective));

	//復活ゲージの設定
	m_pActivateTimeGauge = std::make_unique<UIGauge>(
		LoadGraph(ACTIVETE_GAUGE_GRAPH_FILE_PATH), LoadGraph(ACTIVETE_GAUGE_BG_GRAPH_FILE_PATH)
	);

	m_pActivateTimeGauge->SetMaxValue(ACTIVATE_TIME);
	m_pActivateTimeGauge->SetScaleX(ACTIVETE_GAUGE_SIZE_X);
	m_pActivateTimeGauge->SetScaleY(ACTIVETE_GAUGE_SIZE_Y);

}

void BarrierGeneratorGimmick_02::Update(float deltaTime)
{
	UpdateActivate(deltaTime);
	m_animController->Update(deltaTime);
}

void BarrierGeneratorGimmick_02::Draw()
{
	m_animController->Draw(DRAW_SCALE, 0.0f);
	DrawActivateTimeGauge();
}

void BarrierGeneratorGimmick_02::End()
{

	for (auto& state : m_graphHandle) {
		for (auto& frame : state) {
			DeleteGraph(frame);
		}
	}

	m_pActivateTimeGauge->End();
}

void BarrierGeneratorGimmick_02::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{

	if (other->GetCollisionTag() != CollisionTag::Bullet)return;

	auto bullet = dynamic_cast<BulletBase*>(other);

	BulletData bulletData = bullet->GetData();
	//プレイヤーの弾以外、既にヒットしていれば処理しない
	if (bulletData.owner != Character::Type::Player || bullet->IsHit())return;

	//ダメージ処理
	Damage(bulletData.damage);

	//弾の衝突時処理を実行
	bullet->ExecuteOnHit();

}

void BarrierGeneratorGimmick_02::UpdateActivate(float deltaTime)
{
	//壊れている状態でなければ処理しない
	if (m_state != State::Broken)return;
	//経過時間を加算
	m_activateTimer += deltaTime;
	//ゲージの更新
	m_pActivateTimeGauge->SetValue(m_activateTimer);

	//復活時間を超えていなければ処理しない
	if (m_activateTimer < ACTIVATE_TIME)return;
	//タイマーのリセット
	m_activateTimer = 0.0f;
	//HPの設定
	m_hp = MAX_HP;
	//ステートの設定
	m_state = State::Effective;
	//アニメーションを再生
	m_animController->PlayAnimation(static_cast<int>(State::Effective));

}

void BarrierGeneratorGimmick_02::DrawActivateTimeGauge()
{
	//壊れている状態でなければ処理しない
	if (m_state != State::Broken)return;
	//座標の設定
	m_pActivateTimeGauge->SetPosition(m_transform.position + ACTIVATE_GAUGE_OFFSET_POS);
	m_pActivateTimeGauge->Draw();
}

void BarrierGeneratorGimmick_02::Damage(int damage)
{

	switch (m_state)
	{
	case BarrierGeneratorGimmick_02::State::Effective:
		//HPの減少
		m_hp -= damage;

		//HPが0より大きければ処理しない
		if (m_hp > 0)break;

		m_hp = 0;

		//無効状態に変更
		m_state = State::Broken;
		//アニメーションを再生
		m_animController->PlayAnimation(static_cast<int>(State::Broken));
		//爆発SEの再生
		SoundManager::GetInstance().PlaySe(Sound::SE::Explosion);

		break;
	case BarrierGeneratorGimmick_02::State::Broken:
		//再起動までの時間を減少
		m_activateTimer -= ACTIVATE_TIME * ON_HIT_TIME_DECREASE_RATE;
		//0以下にならない用にする
		m_activateTimer = MyMath::Max(m_activateTimer, 0.0f);

		break;
	}
	//点滅を開始
	m_animController->StartBlink(DAMAGE_BLINCK_DURATION);

}
