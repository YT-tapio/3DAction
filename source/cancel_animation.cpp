#include<memory>
#include<unordered_map>
#include<string>
#include"DxLib.h"
#include"cancel_animation.h"
#include"animator_base.h"

CancelAnimation::CancelAnimation(std::weak_ptr<AnimatorBase> owner_animator)
	: IBehavior()
	, owner_animator_(owner_animator)
{

}

CancelAnimation::~CancelAnimation()
{

}

void CancelAnimation::Init()
{

}

void CancelAnimation::Entry()
{

}

BehaviorStatus CancelAnimation::Update()
{
	if(auto animator = owner_animator_.lock())
	{
		animator->Cancel();
		return BehaviorStatus::kComplete;
	}
	return BehaviorStatus::kFailure;
}

void CancelAnimation::Exit()
{

}
