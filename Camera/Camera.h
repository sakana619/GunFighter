#pragma once
#include"../Utility/Vector3.h"

class Camera
{

public:

	Camera(const Vector3* pTargetPosition);
	~Camera() = default;

	void Init();
	void Update();
	void Draw();
	void End();


	void SetTarget(const Vector3* pTargetPosition) { m_pTargetPos = pTargetPosition; }


private:

	/// <summary>
	/// 現在の座標
	/// </summary>
	Vector3 m_position;

	/// <summary>
	/// カメラのターゲット座標
	/// </summary>
	const Vector3* m_pTargetPos;

	/// <summary>
	/// カメラの状態
	/// </summary>
	enum class State {

		Follow,
		Damage,

	};

	/// <summary>
	/// 現在の状態
	/// </summary>
	State m_state;

	/// <summary>
	/// ワールドスクリーン
	/// </summary>
	int m_worldScreen;

};
