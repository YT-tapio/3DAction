#pragma once
#include"behavior_interface.h"

class CharacterBase;
class RigidBody;
class VariableTimer;
class Time;

class TeleportBehavior : public IBehavior
{
public:

	TeleportBehavior(CharacterBase* owner, std::weak_ptr<RigidBody> owner_rigid_body_,const VECTOR& teleport_pos, const float& down_value, const float& speed, const float& time, const bool& is_registration);

	~TeleportBehavior() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	BehaviorStatus BeforeTeleportUpdate();

	BehaviorStatus AfterTeleportUpdate();

private:

	enum class State
	{
		kBefore,
		kAfter,
	};


	CharacterBase* owner_;
	std::weak_ptr<RigidBody> owner_rigid_body_;
	std::shared_ptr<VariableTimer> timer_;
	std::shared_ptr<Time> time_;

	VECTOR teleport_pos_;
	VECTOR before_teleport_pos_;
	State state_;

	float speed_;
	float down_value_;
	bool is_registration_;
	bool is_teleport_;
};