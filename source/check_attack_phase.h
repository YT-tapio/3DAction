#pragma once
#include"behavior_interface.h"

enum class AttackPhase;

class CheckAttackPhase : public IBehavior
{
public:

	CheckAttackPhase(std::function<AttackPhase()> current_attack_phase,const AttackPhase& target_attack_phase);

	~CheckAttackPhase() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::function<AttackPhase()> current_attack_phase_;
	AttackPhase target_attack_phase_;
};