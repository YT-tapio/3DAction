#pragma once

class ConditionTimer;

class ReviveUI
{
public:

	ReviveUI(ConditionTimer* timer,std::function<int()>get_owner_hp);

	~ReviveUI();

	void Init();

	void Update();

	void Draw();

private:

	void LoadFile();

private:

	ConditionTimer* owner_revive_timer_;

	VECTOR center_pos_;

	std::string font_name_;					// フォントの名前
	std::string background_name_;		// 背景の名前

	std::function<int()> get_owner_hp_;

	int current_time_;
	int body_color_;
	int edge_color_;
};