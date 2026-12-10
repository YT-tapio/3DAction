#include<string>
#include<functional>
#include<memory>
#include<unordered_map>
#include"DxLib.h"
#include"player_ui_controller.h"
#include"player_ui_group.h"

PlayerUIController::PlayerUIController()
{

}

PlayerUIController::~PlayerUIController()
{

}

void PlayerUIController::MakeUI(std::function<int()> get_base_hp, std::function<int()> get_current_hp, ConditionTimer* owner_revive_timer, const std::string& name,const bool& is_main)
{
	const int kPlayerUIGroupsSize = player_ui_groups_.size();
	const VECTOR kOffsetPos = VScale(kOffset, kPlayerUIGroupsSize);
	// uiÇÃê∂ê¨
	player_ui_groups_[name] = std::make_shared<PlayerUIGroup>(kOffsetPos,is_main);
	player_ui_groups_[name]->MakeUI(get_base_hp, get_current_hp, owner_revive_timer, name);
}

void PlayerUIController::MakeStaminaUI(std::function<float()> get_base_stamina, std::function<float()> get_current_stamina,
	std::function<bool()> can_use_stamina, std::function<float()> get_avoid_use_stamina_value, const std::string& name)
{
	auto player_ui_group = player_ui_groups_.find(name);
	if (player_ui_group == player_ui_groups_.end()) { return; }
	if (player_ui_group->second == nullptr) { return; }
	player_ui_group->second->MakeStaminaUI(get_base_stamina, get_current_stamina, can_use_stamina, get_avoid_use_stamina_value);
}

void PlayerUIController::MakeNormalSkillUI(int skill_id, std::function<bool()> can_use, std::function<float()> cool_time_ratio, const std::string& name)
{

}

void PlayerUIController::MakeStrongSkillUI(int skill_id, std::function<bool()> can_use, std::function<float()> cool_time_ratio, const std::string& name)
{

}

void PlayerUIController::MakeSkillUI(int normal_skill_id, std::function<bool()> normal_can_use, std::function<float()> normal_cool_time_ratio,
	int strong_skill_id, std::function<bool()> strong_can_use, std::function<float()> strong_cool_time_ratio, const std::string& name)
{
	auto player_ui_group = player_ui_groups_.find(name);
	if (player_ui_group == player_ui_groups_.end()) { return; }
	if (player_ui_group->second == nullptr) { return; }
	player_ui_group->second->MakeSkillUI(normal_skill_id, normal_can_use, 
		normal_cool_time_ratio, strong_skill_id, strong_can_use, strong_cool_time_ratio);
}

void PlayerUIController::MakeJumpUI(std::function<bool()> can_use, std::function<float()> cool_time_ratio, const std::string& name)
{
	auto player_ui_group = player_ui_groups_.find(name);
	if (player_ui_group == player_ui_groups_.end()) { return; }
	if (player_ui_group->second == nullptr) { return; }
	player_ui_group->second->MakeJumpUI(can_use, cool_time_ratio);
}

void PlayerUIController::MakeAvoidUI(std::function<bool()> can_use, std::function<float()> cool_time_ratio, const std::string& name)
{
	auto player_ui_group = player_ui_groups_.find(name);
	if (player_ui_group == player_ui_groups_.end()) { return; }
	if (player_ui_group->second == nullptr) { return; }
	player_ui_group->second->MakeAvoidUI(can_use, cool_time_ratio);
}

void PlayerUIController::SpawnStatModifire(std::function<bool()> end_condition, StatType stat_type, ModifireOperation operation, const std::string& character_name)
{
	auto player_ui_group = player_ui_groups_.find(character_name);
	if (player_ui_group == player_ui_groups_.end()) 
	{ 
		return;
	}
	if (player_ui_group->second == nullptr) 
	{ 
		return;
	}
	player_ui_group->second->SpawnStatModifire(end_condition, stat_type, operation);
}

void PlayerUIController::Init()
{
	for (auto player_ui_group : player_ui_groups_)
	{
		player_ui_group.second->Init();
	}
}

void PlayerUIController::Update()
{
	for (auto player_ui_group : player_ui_groups_)
	{
		player_ui_group.second->Update();
	}
}

void PlayerUIController::Draw()
{
	for (auto player_ui_group : player_ui_groups_)
	{
		player_ui_group.second->Draw();
	}
}

void PlayerUIController::ChangeIsMian(const bool& is_main, const std::string& name)
{
	auto player_ui_group = player_ui_groups_.find(name);
	if (player_ui_group == player_ui_groups_.end()) { return; }
	if (player_ui_group->second == nullptr) { return; }
	player_ui_group->second->SetIsMain(is_main);
}