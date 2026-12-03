#include<memory>
#include"wait_behavior.h"
#include"condition_timer.h"

WaitBehavior::WaitBehavior(const float& time)
	: IBehavior()
	, timer_(std::make_unique<ConditionTimer>(time))
{

}

WaitBehavior::~WaitBehavior()
{

}

void WaitBehavior::Init()
{
	timer_->Init();
	timer_->RegistrationTimeManager();
}

void WaitBehavior::Entry()
{
	timer_->ReStart();
}

BehaviorStatus WaitBehavior::Update()
{
	timer_->Update();
	return timer_->GetIsEnd() ? BehaviorStatus::kComplete : BehaviorStatus::kFailure;
}

void WaitBehavior::Exit()
{

}