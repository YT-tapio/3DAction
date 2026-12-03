#pragma once
#include"behavior_interface.h"

class IAttackRangeGroup;

class DispAttackRectangle : public IBehavior
{
public:

	DispAttackRectangle(std::weak_ptr<IAttackRangeGroup> attack_range_group,const bool& can_avoid);

	~DispAttackRectangle() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::weak_ptr<IAttackRangeGroup> attack_range_group_;

	VECTOR* my_pos_;
	VECTOR* target_pos_;

	bool can_avoid_;

};