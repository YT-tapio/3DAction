#pragma once
#include"boss_base.h"

class IShadowCreater;
class IEnemyUIGroup;
class IPopupUIGroup;
class IEnemyUIGroup;
class IAttackRangeGroup;
class NodeBase;
class EnemySummoner;
class AttackTargetRepository;
class EnemyMovementSupporter;

class BossElude : public BossBase
{
public:

	BossElude(const VECTOR& pos, bool* game_start, std::shared_ptr<IShadowCreater> shadow_creater,
		std::shared_ptr<IEnemyUIGroup> enemy_ui_group, std::shared_ptr<IPopupUIGroup> damage_ui_group,
		std::shared_ptr<IPlayerGroup> player_group, std::shared_ptr<IAttackRangeGroup> attack_range_group,
		std::shared_ptr<EnemySummoner> summoner,std::shared_ptr<EnemyMovementSupporter> enemy_movement_supporter);

	~BossElude() override;

	void Init() override;

	//void Update() override;

protected:

	virtual void MakeBehaviorTree(std::shared_ptr<EnemyBase> mine) override;

	void LoadFile() override;

private:

	std::shared_ptr<NodeBase> MakeMagicNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase);

	std::shared_ptr<NodeBase> MakeRoarTackleNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase);

	std::shared_ptr<NodeBase> MakeMultiRoarTackleNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase);

	std::shared_ptr<NodeBase> MakeStampNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase);

	std::shared_ptr<NodeBase> MakeJumpNode(std::shared_ptr<EnemyBase> mine, const std::string& anim_name, const float& timing_min, const float& timing_max, const float& power);

	std::shared_ptr<NodeBase> MakeDoublePunchNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase);

	std::shared_ptr<NodeBase> MakeComboAttackNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase);

	std::shared_ptr<NodeBase> MakeChaseNode(std::shared_ptr<EnemyBase> mine);

	std::shared_ptr<NodeBase> MakeRoarNode(std::shared_ptr<EnemyBase> mine);

	std::shared_ptr<NodeBase> MakeDecideTargetNode(std::shared_ptr<EnemyBase> mine);

	std::shared_ptr<NodeBase> MakeSummonEnemyGroup(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase);

	/// <summary>
	/// •KŽE‹Z
	/// </summary>
	std::shared_ptr<NodeBase> MakeSuperAttackNode(std::shared_ptr<EnemyBase> mine, const Phase& phase, std::function<Phase()> current_phase);

	std::shared_ptr<NodeBase> MakeStopMoveNode();

	std::shared_ptr<NodeBase> MakeWaitNode(const float& time);

	std::shared_ptr<NodeBase> MakeTeleportNode(const VECTOR& teleport_pos, const float& speed);

private:

	std::shared_ptr<EnemySummoner> summoner_;
	

};
