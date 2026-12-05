#include<functional>
#include"check_enemy_attack_id.h"
#include"attack_id.h"
#include"DxLib.h"
CheckEnemyAttackID::CheckEnemyAttackID(std::function<AttackID()> current_target_attack_id, AttackID target_attack_id)
	: IBehavior()
	, current_target_attack_id_(current_target_attack_id)
	, target_attack_id_(target_attack_id)
{

}

CheckEnemyAttackID::~CheckEnemyAttackID()
{

}

void CheckEnemyAttackID::Init()
{

}

void CheckEnemyAttackID::Entry()
{
	printfDx("Ç»ÇÒÇÃçUåÇÇ©Çîªíf\n");
}

BehaviorStatus CheckEnemyAttackID::Update()
{
	AttackID current_attack_id_ = AttackID::kNone;
	if(current_target_attack_id_ == nullptr){return BehaviorStatus::kFailure;}
	current_attack_id_ = current_target_attack_id_();
	return target_attack_id_ == current_attack_id_ ? BehaviorStatus::kComplete : BehaviorStatus::kFailure;
}

void CheckEnemyAttackID::Exit()
{

}