#include<memory>
#include"DxLib.h"
#include<functional>
#include"disp_attack_rectangle.h"
#include"attack_range_group_interface.h"

DispAttackRectangle::DispAttackRectangle(std::weak_ptr<IAttackRangeGroup> attack_range_group,const bool& can_move)
	: attack_range_group_(attack_range_group)
	, can_move_(can_move)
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
	if (can_move_)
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