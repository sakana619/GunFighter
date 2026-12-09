#include "Barrier.h"
#include"../GameObject/GameObject.h"

#include<DxLib.h>
#include"../GameObject/Bullet/BulletBase.h"
#include"../System/SoundManager.h"

namespace {
	//画像のファイルパス
	const char* const IMAGE_FAILE_PATH = ".\\Resource\\Gimmick\\Effect_ElectricShield_1_265x265.png";
	//画像切り分けサイズ
	constexpr int GRAPH_DIVIDE_SIZE = 265;
	//画像切り分ける数
	constexpr int GRAPH_DIVIDE_COUNT_X = 6;
	constexpr int GRAPH_DIVIDE_COUNT_Y = 5;
	//画像変更時間
	constexpr float GRAPH_CHANGE_TIME = 0.2f;
	//拡大率のオフセット
	constexpr float GRAPH_SCALE_OFFSET = 0.01f;

}

Barrier::Barrier(Character::Type owner, float radius) :
	m_owner(owner),
	m_radius(radius),
	m_graphHandleList(),
	m_graphFrame(0),
	m_graphChangeTimerSec(0)
{
	AddCollision(std::make_unique<Collision::Sphere>(Vector3::Zero, radius), CollisionType::Sensor);
}

void Barrier::Init()
{
	//画像の読み込み
	LoadDivGraph(IMAGE_FAILE_PATH, GRAPH_FRAME_CONUT,
		GRAPH_DIVIDE_COUNT_X, GRAPH_DIVIDE_COUNT_Y,
		GRAPH_DIVIDE_SIZE, GRAPH_DIVIDE_SIZE, m_graphHandleList.data());

}

void Barrier::Update(float deltaTime)
{
	//画像の変更までの時間を加算
	m_graphChangeTimerSec += deltaTime;

	//画像の変更までの時間を超えていなければ処理しない
	if (m_graphChangeTimerSec < GRAPH_CHANGE_TIME)return;
	//タイマーのリセット
	m_graphChangeTimerSec = 0.0f;
	//フレームの加算
	m_graphFrame++;
	//表示フレームが画像の最大数を超えていなければ処理しない
	if (m_graphFrame < GRAPH_FRAME_CONUT)return;
	//最初の画像に戻す
	m_graphFrame = 0;

}

void Barrier::Draw()
{
	//バリアの描画
	DrawRotaGraph(m_transform.position.x, m_transform.position.y, m_radius * GRAPH_SCALE_OFFSET, 0.0f, m_graphHandleList[m_graphFrame], TRUE);

}

void Barrier::End()
{

	for (auto& graph : m_graphHandleList) {
		DeleteGraph(graph);
	}

}

void Barrier::ResolveCollision(GameObject* other, const Collision::Result result, const CollisionData& myData, const CollisionData& otherData)
{
	//弾以外の衝突なら処理しない
	if (other->GetCollisionTag() != CollisionTag::Bullet)return;

	BulletBase* bullet = dynamic_cast<BulletBase*>(other);

	BulletData bulletData = bullet->GetData();
	//使用者と弾の使用者が同じ、または既にヒットしていれば処理しない
	if (bulletData.owner == m_owner || bullet->IsHit())return;

	//弾の衝突時処理を実行
	bullet->ExecuteOnHit();

}

void Barrier::Activate()
{
	//既にアクティブなら処理しない
	if (m_isActive)return;

	m_isActive = true;
	//SEの再生
	SoundManager::GetInstance().PlaySe(Sound::SE::ActivateBarrier);

}

void Barrier::Deactivate()
{
	//既にアクティブでないなら処理しない
	if (!m_isActive)return;

	m_isActive = false;

}
