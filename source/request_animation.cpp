#include<memory>
#include<string>
#include"request_animation.h"
#include<unordered_map>
#include"animator_base.h"

RequestAnimation::RequestAnimation(std::weak_ptr<AnimatorBase> animator,const std::string& anim_name)
	: IBehavior()
	, owner_animator_(animator)
	, anim_name_(anim_name)
{

}

RequestAnimation::~RequestAnimation()
{

}


void RequestAnimation::Init()
{

}

void RequestAnimation::Entry()
{

}

BehaviorStatus RequestAnimation::Update()
{
	if (auto animator = owner_animator_.lock())
	{
		animator->PlayRequest(anim_name_);
		return BehaviorStatus::kComplete;
	}
	return BehaviorStatus::kFailure;
}

void RequestAnimation::Exit()
{

}


