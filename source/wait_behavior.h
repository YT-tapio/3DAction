#pragma once
#include"behavior_interface.h"

class ConditionTimer;

class WaitBehavior : public IBehavior
{
public:

	WaitBehavior(const float& time);

	~WaitBehavior() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::unique_ptr<ConditionTimer> timer_;
	

};