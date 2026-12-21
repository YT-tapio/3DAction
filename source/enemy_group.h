#pragma once
#include"summonable_interface.h"

class MinionBase;
class IShadowCreater;
class IEnemyUIGroup;
class IPopupUIGroup;
class IPlayerGroup;
class IAttackRangeGroup;
class EnemySummoner;
class AttackTargetRepository;
class EnemyMovementSupporter;
class LockOnController;

class EnemyGroup : public ISummonable
{
public:

	EnemyGroup(bool* game_start, std::shared_ptr<IShadowCreater> shadow_creater, std::shared_ptr<IEnemyUIGroup> enemy_ui_group,
		std::shared_ptr<IPopupUIGroup> damage_ui_group, std::shared_ptr<IPlayerGroup> player_group,
		std::shared_ptr<IAttackRangeGroup> attack_range_group, std::shared_ptr<EnemySummoner> summoner,
		std::shared_ptr<AttackTargetRepository> attack_target_repository, std::shared_ptr<EnemyMovementSupporter> enemy_movement_suppoter, 
		std::shared_ptr<LockOnController> lock_on_controller);

	~EnemyGroup() override;

	void Awake();

	void Init();

	void Update();

	void Draw();

	void Debug();

	void Summon(const VECTOR& pos) override;

	void BossDeath();

	const bool GetIsActive() const;

private:

	void LoadFile();

private:

	std::vector<std::shared_ptr<MinionBase>> enemies_;

	bool is_active_;
};