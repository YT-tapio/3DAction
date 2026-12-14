#pragma once
#include"behavior_interface.h"

class CharacterBase;
class VariableTimer;

class TeleportBehavior : public IBehavior
{
public:

	TeleportBehavior(std::weak_ptr<CharacterBase> owner, const float& speed, const float& time, const bool& is_registration);

	~TeleportBehavior() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::weak_ptr<CharacterBase> owner_;
	std::shared_ptr<VariableTimer> timer_;

	float speed_;
	bool is_registration_;
};