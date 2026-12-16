#include<memory>
#include<string>
#include"active_rigid_body.h"
#include"DxLib.h"
#include"rigid_body.h"

ActiveRigidBody::ActiveRigidBody(std::weak_ptr<RigidBody> owner_rigid_body)
	: IBehavior()
	, owner_rigid_body_(owner_rigid_body)
{

}

ActiveRigidBody::~ActiveRigidBody()
{

}

void ActiveRigidBody::Init()
{

}

void ActiveRigidBody::Entry()
{

}

BehaviorStatus ActiveRigidBody::Update()
{
	if (auto rigid_body = owner_rigid_body_.lock())
	{
		rigid_body->Active();
	}

	return BehaviorStatus::kComplete;
}

void ActiveRigidBody::Exit()
{

}