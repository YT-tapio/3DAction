#pragma once
#include<vector>
#include<functional>
#include"input_base.h"
#include"skill_type.h"
#include"attack_info.h"

class PlayerGroup;
class BehaviorTree;
class NodeBase;
class TargetSelector;
class AttackTargetRepository;

enum class AttackID;


class AIInput : public InputBase
{
public:

	AIInput(std::weak_ptr<AttackTargetRepository> attack_target_repository);

	~AIInput();

	void Init() override;

	void Update() override;

	void SetPlayerGroup(std::weak_ptr<PlayerGroup> player_group) override;

	void SetStickDir(const VECTOR& dir);

	void PushSkill(const SkillType& type);

	const bool CheckIsPlayer() const override;

	const bool IsDash() const override;

	const bool IsPunch() const override;

	const bool IsAvoid() const override;

	const bool IsJump() const override;
	
	const bool IsNormalSkill() const override;

	const bool IsStrongSkill() const override;

	const VECTOR GetMoveDir() const override;

	const VECTOR GetCameraDir() const override;

private:

	void MakeBehaviorTree();

	void ResetInfo();

	void LoadFile();

	std::shared_ptr<NodeBase> MakeExecuteSkillNode(const SkillType& type);

	std::shared_ptr<NodeBase> MakeChaseNode(std::function<VECTOR()> get_target_pos);

	std::shared_ptr<NodeBase> MakeCheckNearTargetNode();

	std::shared_ptr<NodeBase> MakeCheckInsideTarget();

	std::shared_ptr<NodeBase> MakeAvoidSkillNode();

	std::shared_ptr<NodeBase> MakeCheckEnemyAttackID(std::function<AttackInfo()> attack_info,const AttackID& attack_id);

	std::shared_ptr<NodeBase> MakeCheckAttackPhase(std::function<AttackInfo()> attack_info, const AttackPhase& attack_phase);

	VECTOR GetMainPlayerPos();

private:

	std::shared_ptr<TargetSelector> target_selector_;
	std::shared_ptr<BehaviorTree> behavior_tree_;
	std::weak_ptr<PlayerGroup> player_group_;
	
	std::function<VECTOR()> get_owner_pos_;
	std::function<VECTOR()> get_attack_target_pos_;

	VECTOR move_dir_;

	float dist_size_;
	
	// ëÄçÏèÛãµ
	bool is_push_normal_skill_;
	bool is_push_strong_skill_;
	bool is_push_dash_;
	bool is_push_avoid_;
	bool is_push_jump_;
};