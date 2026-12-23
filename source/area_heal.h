#pragma once
#include"behavior_interface.h"
#include"physics_interface.h"

enum class Faction;
class StatusContainer;
class RigidBody;

class AreaHeal : public IBehavior, public IPhysicsEventReceiver
{
public:

	AreaHeal(float* heal_value);

	~AreaHeal() override;
	
	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

	void OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object) override;

	std::shared_ptr<RigidBody> GetRigidBody();

private:

	std::weak_ptr<StatusContainer> owner_status_container_;
	std::shared_ptr<RigidBody> rigid_body_;

	VECTOR pos_;

	// ’N‚ğƒq[ƒ‹‚·‚é‚Ì‚©
	Faction target_faction_;

	float* heal_value_;

};