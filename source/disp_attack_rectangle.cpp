#include<memory>
#include"DxLib.h"
#include<functional>
#include"disp_attack_rectangle.h"
#include"attack_range_group_interface.h"
#include"vector_assistant.h"

DispAttackRectangle::DispAttackRectangle(std::weak_ptr<IAttackRangeGroup> attack_range_group,const bool& can_avoid)
	: attack_range_group_(attack_range_group)
	, can_avoid_(can_avoid)
{

}

DispAttackRectangle::~DispAttackRectangle()
{

}

void DispAttackRectangle::Init()
{

}

void DispAttackRectangle::Entry()
{
	// 
	auto attack_range_group = attack_range_group_.lock();
	if (attack_range_group == nullptr) { return; }
	auto my_pos = VectorAssistant::VGetZero();
	auto target_pos = VectorAssistant::VGetZero();
	auto dir = VNorm(VSub(target_pos, my_pos));
	if (can_avoid_)
	{
		//attack_range_group->RectangleDrawRequest();
	}
	else
	{
		//attack_range_group->CantAvoidRectangleDrawRequest();
	}

}

BehaviorStatus DispAttackRectangle::Update()
{
	return BehaviorStatus::kFailure;
}

void DispAttackRectangle::Exit()
{

}