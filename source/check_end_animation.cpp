#include<memory>
#include<string>
#include"check_end_animation.h"
#include<unordered_map>
#include"animator_base.h"

CheckEndAnimation::CheckEndAnimation(std::weak_ptr<AnimatorBase> owner_animator, const std::string& anim_name)
	: IBehavior()
	, owner_animator_(owner_animator)
	, anim_name_(anim_name)
{

}

CheckEndAnimation::~CheckEndAnimation()
{

}

void CheckEndAnimation::Init()
{

}

void CheckEndAnimation::Entry()
{

}

BehaviorStatus CheckEndAnimation::Update()
{
	if (auto animator = owner_animator_.lock())
	{
		return animator->GetIsEnd(anim_name_) ? BehaviorStatus::kComplete : BehaviorStatus::kRunning;
	}
	return BehaviorStatus::kFailure;
}

void CheckEndAnimation::Exit()
{

}