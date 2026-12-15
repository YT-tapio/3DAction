#pragma once
#include"behavior_interface.h"
#include"physics_interface.h"

class ConditionTimer;
class AnimatorBase;
class RigidBody;

class EludeSuperAttack : public IBehavior , public IPhysicsEventReceiver
{
public:

	EludeSuperAttack(std::weak_ptr<AnimatorBase> owner_animator);

	~EludeSuperAttack() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

	void Debug() override;

	void OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object) override;

	std::shared_ptr<RigidBody> GetRigidBody() override;

private:

	BehaviorStatus ChargingBeforeUpdate(std::shared_ptr<AnimatorBase> animator);

	BehaviorStatus ChargingUpdate(std::shared_ptr<AnimatorBase> animator);

	BehaviorStatus ChargingAfterUpdate(std::shared_ptr<AnimatorBase> animator);

private:

	enum class State
	{
		charging_before,	// チャージ前	
		charging,				// チャージ中
		charging_after,		// チャージ後
	};

	const std::string kAnimName = "super_attack";

	std::weak_ptr<AnimatorBase> owner_animator_;
	
	std::shared_ptr<ConditionTimer> timer_;
	std::shared_ptr<RigidBody> rigid_body_;

	VECTOR pos_;
	State state_;
};