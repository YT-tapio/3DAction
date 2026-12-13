#pragma once
#include"behavior_interface.h"

class AnimatorBase;

class CheckEndAnimation : public IBehavior
{
public:

	CheckEndAnimation(std::weak_ptr<AnimatorBase> animator, const std::string& anim_name);

	~CheckEndAnimation() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::weak_ptr<AnimatorBase> owner_animator_;
	std::string anim_name_;
};