#include<memory>
#include<string>
#include"DxLib.h"
#include"animation_cancel.h"
#include<unordered_map>
#include"animator_base.h"

AnimationCancel::AnimationCancel(std::weak_ptr<AnimatorBase> owner_animator)
	: IBehavior()
	, owner_animator_(owner_animator)
{

}

AnimationCancel::~AnimationCancel()
{

}

void AnimationCancel::Init()
{

}

void AnimationCancel::Entry()
{

}

BehaviorStatus AnimationCancel::Update()
{
	if (auto animator = owner_animator_.lock())
	{
		animator->Cancel();
		return BehaviorStatus::kComplete;
	}

	return BehaviorStatus::kFailure;
}

void AnimationCancel::Exit()
{

}