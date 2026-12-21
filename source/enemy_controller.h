#pragma once
#include"enemy_controller_interface.h"

class EnemyBase;
class EnemyGroup;

class IShadowCreater;
class IEnemyUIGroup;
class IPopupUIGroup;
class IPlayerGroup;
class IAttackRangeGroup;
class IEnemyObserver;
class EnemySummoner;
class AttackTargetRepository;
class EnemyMovementSupporter;
class LockOnController;

class EnemyController : public IEnemyController
{
public:

	EnemyController(bool* game_start, std::shared_ptr<IShadowCreater> shadow_creater, std::shared_ptr<IEnemyUIGroup> enemy_ui_group, std::shared_ptr<IPopupUIGroup> damage_ui_group,
		std::shared_ptr<IPlayerGroup> player_group, std::shared_ptr<IAttackRangeGroup> attack_range_group,std::shared_ptr<AttackTargetRepository> attack_target_repository,
		std::shared_ptr<LockOnController> lock_on_controller);

	~EnemyController();

	void Awake();

	void Init();

	void Update();

	void AddBossObserver(IEnemyObserver* observer) override;

	const void Draw() const;

	const void Debug() const;

	const VECTOR GetBossCenterPos() const override;

	const VECTOR GetBossFrontDir() const override;

private:

	// 
	std::shared_ptr<EnemyBase> boss_;
	std::shared_ptr<EnemyBase> crystal_;
	std::shared_ptr<EnemyMovementSupporter> movement_suppoter_;
	std::shared_ptr<EnemySummoner> summoner_;
	std::vector<std::shared_ptr<EnemyGroup>> enemy_groups_;
	
};