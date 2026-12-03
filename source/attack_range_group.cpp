#include<iostream>
#include<memory>
#include<vector>
#include<string>
#include<functional>
#include"DxLib.h"
#include"attack_range_group.h"
#include"object_base.h"
#include"object_3D.h"
#include"attack_range.h"
#include"attack_range_circle.h"
#include"attack_range_rectangle.h"

AttackRangeGroup::AttackRangeGroup()
{
	Awake();
}

AttackRangeGroup::~AttackRangeGroup()
{
	std::cout << "AttackRangeGroup" << std::endl;
	End();
}

void AttackRangeGroup::Awake()
{
	for (int i = 0; i < kMaxAttackRangeNum; i++)
	{
		attack_ranges_circle_ui_.push_back(std::make_pair(FALSE, std::make_shared<AttackRangeCircle>()));
	}
	for (int i = 0; i < kMaxAttackRangeNum; i++)
	{
		attack_range_rectangles_ui_.push_back(std::make_pair(FALSE, std::make_shared<AttackRangeRectangle>("data/csv/attack_range/attack_range_rectangle.csv")));
	}
	for (int i = 0; i < kMaxAttackRangeNum; i++)
	{
		attack_range_cant_avoid_rectangles_ui_.push_back(std::make_pair(FALSE, std::make_shared<AttackRangeRectangle>("data/csv/attack_range/attack_range_rectangle_cant_avoid.csv")));
	}
}

void AttackRangeGroup::Init()
{
	for (auto& attack_ranges_ : attack_ranges_circle_ui_)
	{
		attack_ranges_.second->Init();
	}

	for (auto& attack_ranges_ : attack_range_rectangles_ui_)
	{
		attack_ranges_.second->Init();
	}

	for (auto& attack_ranges_ : attack_range_cant_avoid_rectangles_ui_)
	{
		attack_ranges_.second->Init();
	}

}

void AttackRangeGroup::Update()
{
	int i = 0;
	CircleUIUpdate(attack_ranges_circle_ui_,circle_end_functions_);
	//CircleUIUpdate(attack_ranges_circle_ui_, circle_end_functions_);
	RectangleUIUpdate(attack_range_rectangles_ui_,rectangle_end_functions_);
	RectangleUIUpdate(attack_range_cant_avoid_rectangles_ui_,cant_avoid_rectangle_end_functions_);
}

void AttackRangeGroup::Draw()
{
	// activeのものは描画許可
	CircleUIDraw(attack_ranges_circle_ui_);
	RectangleUIDraw(attack_range_rectangles_ui_);
	RectangleUIDraw(attack_range_cant_avoid_rectangles_ui_);
}

void AttackRangeGroup::End()
{
	circle_end_functions_.clear();
	attack_ranges_circle_ui_.clear();

	rectangle_end_functions_.clear();
	attack_range_rectangles_ui_.clear();

	cant_avoid_rectangle_end_functions_.clear();
	attack_range_cant_avoid_rectangles_ui_.clear();
}

int AttackRangeGroup::CircleDrawRequest(const VECTOR& pos,const VECTOR& scale, const float& time,std::function<bool()> end_function)
{
	int i = 0;
	for (auto& attack_range : attack_ranges_circle_ui_)
	{
		// FALSEならTRUEにしてその番号を返す
		if (!attack_range.first)
		{
			attack_range.first = TRUE;
			attack_range.second->Active(pos, scale,time);
			// 終了条件をあてはめる
			circle_end_functions_[i] = end_function;
			return i;
		}
		i++;
	}

	return -1;
}

int AttackRangeGroup::RectangleDrawRequest(const VECTOR& pos, const VECTOR& scale, const VECTOR& dir, const float& time,std::function<bool()> end_function)
{
	int i = 0;
	for (auto& attack_range : attack_range_rectangles_ui_)
	{
		// FALSEならTRUEにしてその番号を返す
		if (!attack_range.first)
		{
			attack_range.first = TRUE;
			attack_range.second->Active(pos, scale, dir,time);
			// 終了条件をあてはめる
			rectangle_end_functions_[i] = end_function;
			return i;
		}
		i++;
	}

	return -1;
}

int AttackRangeGroup::CantAvoidRectangleDrawRequest(const VECTOR& pos, const VECTOR& scale, const VECTOR& dir, const float& time, std::function<bool()> end_function)
{
	int i = 0;
	for (auto& attack_range : attack_range_cant_avoid_rectangles_ui_)
	{
		// FALSEならTRUEにしてその番号を返す
		if (!attack_range.first)
		{
			attack_range.first = TRUE;
			attack_range.second->Active(pos, scale, dir, time);
			// 終了条件をあてはめる
			cant_avoid_rectangle_end_functions_[i] = end_function;
			return i;
		}
		i++;
	}

	return -1;
}

void AttackRangeGroup::CircleSetPos(const int& id,const VECTOR& pos)
{
	if (attack_ranges_circle_ui_.size() < id && attack_ranges_circle_ui_.size() >= id)
	{
		auto attack_range_ui = attack_ranges_circle_ui_[id];
		if (attack_range_ui.first)
		{
			attack_range_ui.second->SetPos(pos);
		}
	}
}

void AttackRangeGroup::RectangleSetPos(const int& id, const VECTOR& pos)
{
	if (attack_range_rectangles_ui_.size() < id && attack_range_rectangles_ui_.size() >= id)
	{
		auto attack_range_ui = attack_range_rectangles_ui_[id];
		if (attack_range_ui.first)
		{
			attack_range_ui.second->SetPos(pos);
		}
	}
}

void AttackRangeGroup::RectangleSetDir(const int& id, const VECTOR& dir)
{
	SetDir(attack_range_rectangles_ui_, id, dir);
}

void AttackRangeGroup::CantAvoidRectangleSetPos(const int& id, const VECTOR& pos)
{
	SetPos(attack_range_cant_avoid_rectangles_ui_, id, pos);
}

void AttackRangeGroup::CantAvoidRectangleSetDir(const int& id, const VECTOR& pos)
{
	SetDir(attack_range_cant_avoid_rectangles_ui_, id, pos);
}

void AttackRangeGroup::SetDir(std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>> uis,const int& id, const VECTOR& dir)
{
	if (0 <= id && uis.size() > id)
	{
		auto attack_range_ui = uis[id];
		if (attack_range_ui.first)
		{
			attack_range_ui.second->SetDir(dir);
		}
	}
}

void AttackRangeGroup::SetPos(std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>> uis,const int& id, const VECTOR& pos)
{
	if (uis.size() < id && uis.size() >= id)
	{
		auto attack_range_ui = uis[id];
		if (attack_range_ui.first)
		{
			attack_range_ui.second->SetPos(pos);
		}
	}
}

void AttackRangeGroup::CircleUIUpdate(std::vector<std::pair<bool, std::shared_ptr<AttackRangeCircle>>>& uis, std::unordered_map<int, std::function<bool()>> end_functions)
{
	int i = 0;
	// activeはupdate
	for (auto& ui : uis)
	{
		if (ui.first)
		{
			// 終了条件の確認
			if (end_functions[i]())
			{
				// 描画をさせない
				ui.first = FALSE;
				continue;
			}
			ui.second->Update();
		}
		i++;
	}
}

void AttackRangeGroup::RectangleUIUpdate(std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>>& uis, std::unordered_map<int, std::function<bool()>> end_functions)
{
	int i = 0;
	// activeはupdate
	for (auto& ui : uis)
	{
		if (ui.first)
		{
			// 終了条件の確認
			if (end_functions[i]())
			{
				// 描画をさせない
				ui.first = FALSE;
				continue;
			}
			ui.second->Update();
		}
		i++;
	}
}

const void AttackRangeGroup::CircleUIDraw(std::vector<std::pair<bool, std::shared_ptr<AttackRangeCircle>>> uis) const
{
	for (const auto& ui : uis)
	{
		if (ui.first)
		{
			ui.second->Draw();
		}
	}
}

const void AttackRangeGroup::RectangleUIDraw(std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>> uis) const
{
	for (const auto& ui : uis)
	{
		if (ui.first)
		{
			ui.second->Draw();
		}
	}
}