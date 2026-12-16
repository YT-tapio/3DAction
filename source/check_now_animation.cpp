#include<memory>
#include<string>
#include"DxLib.h"
#include"check_now_animation.h"
#include<unordered_map>
#include"animator_base.h"

CheckNowAnimation::CheckNowAnimation(std::weak_ptr<AnimatorBase> owner_animator,const std::string& anim_name)
	: IBehavior()
	, owner_animator_(owner_animator)
	, anim_name_(anim_name)
{

}

CheckNowAnimation::~CheckNowAnimation()
{

}

void CheckNowAnimation::Init()
{

}

void CheckNowAnimation::Entry()
{

}

BehaviorStatus CheckNowAnimation::Update()
{
	if(auto animator = owner_animator_.lock())
	{
		if (animator->GetNowAnimName() == anim_name_)
		{
			return BehaviorStatus::kComplete;
		}
		return BehaviorStatus::kFailure;
	}
	return BehaviorStatus::kFailure;
}

void CheckNowAnimation::Exit()
{

}

