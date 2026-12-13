#pragma once
#include"behavior_interface.h"
#include"physics_interface.h"

class AnimatorBase;
class RigidBody;
class ConditionTimer;
class IAttackRangeGroup;
class IGrabbable;

class GrabPlayer : public IBehavior , public IPhysicsEventReceiver
{
public:

	GrabPlayer(std::weak_ptr<AnimatorBase> owner_animator,std::weak_ptr<RigidBody> owner_rigid_body,
		std::weak_ptr<IAttackRangeGroup> attack_range_group,VECTOR* owner_pos,VECTOR* target_pos,const float& speed, const float& time,bool* owner_on_damage);

	~GrabPlayer() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

	void Debug() override;

	void OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object) override;

	std::shared_ptr<RigidBody> GetRigidBody() override;

private:

	BehaviorStatus RoarUpdate();

	void GrabEntry();

	BehaviorStatus GrabUpdate();

	void GrabbingEntry();

	BehaviorStatus GrabbingUpdate();

	void OnDamageEntry();

	BehaviorStatus OnDamageUpdate();

	/// <summary>
	/// “–‚½‚è”»’è‚ÌêŠ‚ğXV
	/// </summary>
	void UpdateCollPos();

private:

	enum State
	{
		kRoar,
		kGrab,
		kGrabbing,
		kOnDamage
	};


	std::weak_ptr<AnimatorBase> owner_animator_;
	std::weak_ptr<RigidBody> owner_rigid_body_;
	std::weak_ptr<IGrabbable> player_;	// •ß‚Ü‚¦‚½‘ÎÛ
	std::shared_ptr<RigidBody> rigid_body_;

	std::weak_ptr<IAttackRangeGroup> attack_range_group_;

	std::unique_ptr<ConditionTimer> timer_;

	VECTOR* owner_pos_;
	VECTOR* target_pos_;
	VECTOR coll_pos_;		// “–‚½‚è”»’è‚Ìpos
	VECTOR dir_;
	VECTOR vel_;

	State state_;

	float speed_;
	
	bool* owner_on_damage_;
	bool is_grabbing_;
	bool is_end_; // I—¹

};