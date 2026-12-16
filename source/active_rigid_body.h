#pragma once
#include"behavior_interface.h"

class RigidBody;

class ActiveRigidBody : public IBehavior
{
public:

	ActiveRigidBody(std::weak_ptr<RigidBody> owner_rigid_body);

	~ActiveRigidBody() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::weak_ptr<RigidBody> owner_rigid_body_;

};