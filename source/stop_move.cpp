#include<memory>
#include"DxLib.h"
#include"stop_move.h"
#include<string>
#include"rigid_body.h"

StopMove::StopMove(std::weak_ptr<RigidBody> owner_rigid_body)
	: IBehavior()
	, owner_rigid_body_(owner_rigid_body)
{

}

StopMove::~StopMove()
{

}

void StopMove::Init()
{

}

void StopMove::Entry()
{

}

BehaviorStatus StopMove::Update()
{
	// 
	if (auto rigid_body = owner_rigid_body_.lock())
	{
		// ‚±‚±‚Åstop‚·‚é
		rigid_body->NotActive();
		return BehaviorStatus::kComplete;
	}

	return BehaviorStatus::kFailure;
}

void StopMove::Exit()
{

}
