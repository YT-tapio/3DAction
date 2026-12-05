#pragma once
#include"behavior_interface.h"

class TargetSelector;
enum class AttackID;

class CheckEnemyAttackID : public IBehavior
{
public:

	CheckEnemyAttackID(std::function<AttackID()> current_target_attack_id, AttackID target_attack_id);

	~CheckEnemyAttackID() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::function<AttackID()> current_target_attack_id_;
	AttackID target_attack_id_;
};
