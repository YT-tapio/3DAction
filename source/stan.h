#pragma once
#include"behavior_interface.h"
#include"physics_interface.h"

class RigidBody;
class ConditionTimer;

class Stan : public IBehavior , public IPhysicsEventReceiver
{
public:

	Stan();

	~Stan() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

	void OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object) override;

	std::shared_ptr<RigidBody> GetRigidBody() override;

private:

	BehaviorStatus OffsetUpdate();

	BehaviorStatus ActiveUpdate();

private:

	enum class State
	{
		offset,
		active
	};

	std::shared_ptr<RigidBody> rigid_body_;
	std::shared_ptr<ConditionTimer> offset_timer_;
	std::shared_ptr<ConditionTimer> active_timer_;
	std::string effect_name_;
	
	VECTOR pos_;

	State state_;

	float effect_size_;

};