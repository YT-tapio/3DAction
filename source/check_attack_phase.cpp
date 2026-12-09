#include<functional>
#include"check_attack_phase.h"
#include"attack_phase.h"
#include"DxLib.h"

CheckAttackPhase::CheckAttackPhase(std::function<AttackPhase()> current_attack_phase,const AttackPhase& target_attack_phase)
	: IBehavior()
	, current_attack_phase_(current_attack_phase)
	, target_attack_phase_(target_attack_phase)
{

}

CheckAttackPhase::~CheckAttackPhase()
{

}

void CheckAttackPhase::Init()
{

}

void CheckAttackPhase::Entry()
{
	//printfDx("敵の攻撃phaseチェック\n");
}

BehaviorStatus CheckAttackPhase::Update()
{
	if (current_attack_phase_ == nullptr) { return BehaviorStatus::kFailure; }
	auto current_attack_phase = current_attack_phase_();
	return current_attack_phase == target_attack_phase_ ? BehaviorStatus::kComplete : BehaviorStatus::kFailure;
}

void CheckAttackPhase::Exit()
{

}