#pragma once
#include"behavior_interface.h"

class RigidBody;

class StopMove : public IBehavior
{
public:

	StopMove(std::weak_ptr<RigidBody> owner_rigid_body);

	~StopMove() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::weak_ptr<RigidBody> owner_rigid_body_;

};