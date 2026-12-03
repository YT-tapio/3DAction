#pragma once
#include"behavior_interface.h"

class AnimatorBase;

class AnimationCancel :public IBehavior
{
public:

	AnimationCancel(std::weak_ptr<AnimatorBase> owner_animator);

	~AnimationCancel() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::weak_ptr<AnimatorBase> owner_animator_;	// オーナーのアニメーター

};