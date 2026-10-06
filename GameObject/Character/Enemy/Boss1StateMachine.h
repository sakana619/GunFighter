#pragma once
#include"../GameObject/Animation/Animation.h"

#include<array>
#include<memory>
#include"../GameObject/GameObject.h"

class EnemyBoss1;
class Boss1StateBase;

class Boss1StateMachine
{

public:

	Boss1StateMachine(EnemyBoss1& owner);
	~Boss1StateMachine();

	void Init();
	void Update(float deltaTime);
	void Draw();

	void ResolveCollision(
		GameObject* other, 
		const Collision::Result result, 
		const GameObject::CollisionData& myData, 
		const GameObject::CollisionData& otherData);

	void End();

	/// <summary>
	/// ステートの変更
	/// </summary>
	/// <param name="nextState"></param>
	void ChangeState(Action::Boss1Action nextState);

private:

	/// <summary>
	/// 使用者
	/// </summary>
	EnemyBoss1& m_owner;

	/// <summary>
	/// ステートを管理する配列
	/// </summary>
	std::array<std::unique_ptr<Boss1StateBase>, static_cast<int>(Action::Boss1Action::Max)>m_stateList;

	/// <summary>
	/// 現在のステート
	/// </summary>
	Boss1StateBase* m_currentState;

};
