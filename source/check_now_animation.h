#pragma once
#include"behavior_interface.h"

class AnimatorBase;

class CheckNowAnimation : public IBehavior
{
public:

	CheckNowAnimation(std::weak_ptr<AnimatorBase> owner_animator,const std::string& anim_name);

	~CheckNowAnimation() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::weak_ptr<AnimatorBase> owner_animator_;
	std::string anim_name_;

};