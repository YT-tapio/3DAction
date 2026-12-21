#include<memory>
#include<functional>
#include<vector>
#include<string>
#include"DxLib.h"
#include"enemy_controller.h"
#include"enemy_base.h"
#include"boss_base.h"
#include"boss_elude.h"
#include"enemy_group.h"
#include"vector_assistant.h"
#include"enemy_observer_interface.h"
#include"enemy_summoner.h"
#include"status.h"
#include"status_container.h"
#include"attack_target_repository.h"
#include"enemy_movement_supporter.h"
#include"crystal.h"
#include"lock_on_controller.h"

EnemyController::EnemyController(bool* game_start, std::shared_ptr<IShadowCreater> shadow_creater, std::shared_ptr<IEnemyUIGroup> enemy_ui_group, std::shared_ptr<IPopupUIGroup> damage_ui_group,
	std::shared_ptr<IPlayerGroup> player_group, std::shared_ptr<IAttackRangeGroup> attack_range_group, std::shared_ptr<AttackTargetRepository> attack_target_repository,
	std::shared_ptr<LockOnController> lock_on_controller)
{
	summoner_ = std::make_shared<EnemySummoner>();
	movement_suppoter_ = std::make_shared<EnemyMovementSupporter>();
	boss_ = std::make_shared<BossElude>(VectorAssistant::VGetZero(), game_start, shadow_creater, enemy_ui_group, damage_ui_group, player_group, attack_range_group, summoner_,movement_suppoter_);
	attack_target_repository->AddTarget(Faction::enemy, boss_.get());
	lock_on_controller->AddLockOnObject(boss_.get());
	crystal_= std::make_shared<Crystal>(VectorAssistant::VGetZero(), game_start, enemy_ui_group, damage_ui_group, player_group, attack_range_group, movement_suppoter_);
	lock_on_controller->AddLockOnObject(crystal_.get());

	movement_suppoter_->AddResource(boss_.get());
	enemy_groups_.push_back(std::make_shared<EnemyGroup>(game_start, shadow_creater, enemy_ui_group, damage_ui_group, player_group, attack_range_group,summoner_,attack_target_repository,movement_suppoter_,lock_on_controller));
}

EnemyController::~EnemyController()
{

}

void EnemyController::Awake()
{
	
	for (auto& enemy_group : enemy_groups_)
	{
		enemy_group->Awake();
	}
}

void EnemyController::Init()
{
	boss_->Init();
	crystal_->Init();
	for (auto& enemy_group : enemy_groups_)
	{
		enemy_group->Init();
	}
	
}

void EnemyController::Update()
{
	boss_->Update();
	crystal_->Update();
	if (boss_->GetStatusContainer()->GetCurrentStatus().hp <= 0)
	{
		for (auto& enemy_group : enemy_groups_)
		{
			enemy_group->BossDeath();
		}
	}

	for (auto& enemy_group : enemy_groups_)
	{
		enemy_group->Update();
	}

	

}

void EnemyController::AddBossObserver(IEnemyObserver* observer)
{
	boss_->AddObserver(observer);
}

const void EnemyController::Draw() const
{
	boss_->Draw();
	crystal_->Draw();
	for (const auto& enemy_group : enemy_groups_)
	{
		enemy_group->Draw();
	}
	
}

const void EnemyController::Debug() const
{
	boss_->Debug();
	crystal_->Debug();
	for (const auto& enemy_group : enemy_groups_)
	{
		enemy_group->Debug();
	}

	movement_suppoter_->Debug();
}

const VECTOR EnemyController::GetBossCenterPos() const
{
	return boss_->GetCenterPos();
}

const VECTOR EnemyController::GetBossFrontDir() const
{
	return boss_->GetFrontDir();
}