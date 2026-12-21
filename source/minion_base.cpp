#include<vector>
#include<memory>
#include<string>
#include<unordered_map>
#include<functional>
#include"DxLib.h"

#include"object_base.h"
#include"enemy_base.h"
#include"minion_base.h"
#include"vector_assistant.h"
#include"shadow_creater_interface.h"

#include"animator_base.h"
#include"animator_enemy.h"

#include"player_group.h"

#include"collider_base.h"
#include"capsule.h"

#include"physics.h"
#include"rigid_body.h"

#include"behavior_tree.h"

#include"node_base.h"
#include"composite_node.h"
#include"selector_node.h"
#include"sequence_node.h"
#include"action_node.h"
#include"branch_node.h"
#include"just_one_node.h"
#include"random_node.h"

#include"behavior_base.h"
#include"chase_player.h"
#include"approach_and_attack.h"
#include"roar.h"
#include"look_at_target.h"
#include"decide_attack_target_from_player.h"
#include"grab_player.h"
#include"animation_cancel.h"
#include"request_animation.h"
#include"check_end_animation.h"

#include"change_method.h"
#include"hit_red_body.h"

#include"status.h"
#include"status_container.h"

#include"object_setter.h"

#include"model_repository.h"
#include"time.h"

MinionBase::MinionBase(const VECTOR& pos, bool* game_start, std::shared_ptr<IShadowCreater> shadow_creater, std::shared_ptr<IEnemyUIGroup> enemy_ui_group, std::shared_ptr<IPopupUIGroup> damage_ui_group,
	std::shared_ptr<IPlayerGroup> player_group, std::shared_ptr<IAttackRangeGroup> attack_range_group, std::shared_ptr<EnemyMovementSupporter> movement_supporter)
	: EnemyBase(pos,game_start,enemy_ui_group,damage_ui_group,player_group,attack_range_group,movement_supporter)
{
	vel_ = VectorAssistant::VGetZero();
	dir_ = VectorAssistant::VGetZero();
	target_player_pos_ = VectorAssistant::VGetZero();
	pos_ = pos;
	double_punch_coll_pos_ = VectorAssistant::VGetZero();
	right_hand_pos_ = VectorAssistant::VGetZero();
	scale_ = VectorAssistant::VGetSame(0.1f);
	my_name_ = "";
	handle_ = ModelRepository::GetInstance().GetHandle("zako");
	// handle_ = -1;
	if (handle_ == -1) { printfDx("読み込みエラー\n"); }
	rigid_body_ = std::make_shared<RigidBody>(std::make_shared<Capsule>(6.5f, 18.f, VectorAssistant::VGetZero()),
		&pos_, TRUE, FALSE, 0.03f, 0.1f);
	fall_speed_ = 0.f;
	animator_ = std::make_shared<AnimatorEnemy>(handle_, "enemy");

	VECTOR hp_pos = VectorAssistant::VGet2D(1000.f, 100.f);
	VECTOR hp_size = VectorAssistant::VGet2D(500.f, 50.f);

	status_container_ = std::make_shared<StatusContainer>("zako_minion", hp_pos, hp_size);
	hit_red_body_ = std::make_shared<HitRedBody>(handle_);
	float shadow_size = 5.f;
	shadow_creater->CreateShadow(&flat_hips_pos_, &is_active_,shadow_size);
	ObjectSetter::GetInstance().AddResource(handle_, &pos_, &rot_, &scale_);
	lock_on_offset_dist_ = VGet(0.f, 15.f, 0.f);
}

MinionBase::~MinionBase()
{

}

void MinionBase::Init()
{
	rigid_body_->Init(weak_from_this());
	rigid_body_->SetTag("enemy");
	Physics::GetInstance().AddBody(rigid_body_);
	animator_->Init();
	hit_red_body_->Init();
	time_->Init();
	std::shared_ptr<EnemyBase> mine = std::dynamic_pointer_cast<EnemyBase>(shared_from_this());
	target_player_pos_ = player_group_->MostNearPlayerPos(pos_);
	MakeBehaviorTree(mine);
	is_active_ = FALSE;
	rigid_body_->NotActive();
	attack_target_info_.is_alive = TRUE;
	on_damage_ = FALSE;
}

void MinionBase::Update()
{
	if (!is_active_) { return; }
	UpdateBone();
	time_->Update();
	if (status_container_->GetCurrentStatus().hp <= 0)
	{
		animator_->PlayRequest("death");
		rigid_body_->ResetVelocity();
	}
	else
	{
		target_player_pos_ = player_group_->GetPlayerPos(target_player_name_);
		rigid_body_->SetTargetVelocity(vel_);
		behavior_tree_->Update();
	}
	hit_red_body_->Update();
	animator_->Update(time_);
	UpdateAttackTargetInfo();
	on_damage_ = FALSE;
}

void MinionBase::LateUpdate()
{

}

void MinionBase::Draw()
{
	hit_red_body_->DoRedColor();
	MV1DrawModel(handle_);
}

void MinionBase::Debug()
{
	behavior_tree_->Debug();
}

void MinionBase::OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object)
{

}

void MinionBase::OnCollisionStay(std::shared_ptr<IPhysicsEventReceiver> object)
{

}

void MinionBase::OnCollisionExit(std::shared_ptr<IPhysicsEventReceiver> object)
{

}

void MinionBase::OnGround(std::shared_ptr<IPhysicsEventReceiver> object)
{

}

void MinionBase::UnGround()
{

}

void MinionBase::Summon(const VECTOR& pos)
{
	//printfDx("召喚\n");
	is_active_ = TRUE;
	attack_target_info_.is_alive = TRUE;
	pos_ = pos;
	rigid_body_->Active();
	time_->SetIsActive(TRUE);
}

void MinionBase::MakeBehaviorTree(std::shared_ptr<EnemyBase> mine)
{
	// 近づく
	auto chase_node = MakeChaseNode(mine);
	
	// パンチ
	auto punch_node = MakePunchNode(mine);

	// プレイヤーを見る
	auto look_at_player_node = MakeLookAtPlayerNode(mine,1.f);

	auto decide_target = MakeDecideTargetNode(mine);

	auto grab_node = MakeGrabPlayerNode(mine);

	auto animation_cancel_node = MakeAnimationCancelNode();

	auto encounter_roar_node = MakeEncounterRoarNode(mine);

	std::function<bool()> condition = [this]()-> bool
		{
			float dist_to_player = VSize(VSub(target_player_pos_, pos_));
			return dist_to_player > 28.f;
		};
	std::vector<std::shared_ptr<NodeBase>> grab_nodes;
	grab_nodes.emplace_back(grab_node);
	grab_nodes.emplace_back(animation_cancel_node);

	auto grabs_node = std::make_shared<SequenceNode>(grab_nodes);
	std::vector<std::shared_ptr<NodeBase>> random_nodes;
	
	random_nodes.emplace_back(grabs_node);
	random_nodes.emplace_back(punch_node);

	auto random_node = std::make_shared<RandomNode>(random_nodes);

	std::vector<std::shared_ptr<NodeBase>> action_nodes;
	action_nodes.emplace_back(decide_target);
	action_nodes.emplace_back(random_node);
	action_nodes.emplace_back(look_at_player_node);
	auto sequence_node = std::make_shared<SequenceNode>(action_nodes);
	std::pair<std::shared_ptr<NodeBase>, std::shared_ptr<NodeBase>> nodes;
	nodes.first = chase_node;
	nodes.second = sequence_node;
	std::shared_ptr<NodeBase> action_branch_node = std::make_shared<BranchNode>(nodes,
		condition);
	
	std::vector<std::shared_ptr<NodeBase>> first_nodes;
	first_nodes.emplace_back(encounter_roar_node);
	first_nodes.emplace_back(action_branch_node);

	std::shared_ptr<NodeBase> first_node = std::make_shared<SelectorNode>(first_nodes);

	behavior_tree_ = std::make_shared<BehaviorTree>(first_node);
}

const bool MinionBase::IsBoss() const
{
	return FALSE;
}

std::shared_ptr<NodeBase> MinionBase::MakeChaseNode(std::shared_ptr<EnemyBase> mine)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto behavior = std::make_shared<ChasePlayer>(mine, movement_supporter_,"walk", &target_player_pos_, 0.1f);
	auto decide_target = std::make_shared<DecideAttackTargetFromPlayer>(mine, player_group_, decide_target_);
	auto decide_target_node = std::make_shared<ActionNode>(decide_target);
	auto chase_node = std::make_shared<ActionNode>(behavior);

	std::vector<std::shared_ptr<NodeBase>> chase_nodes;

	chase_nodes.emplace_back(decide_target_node);
	chase_nodes.emplace_back(chase_node);

	node = std::make_shared<SequenceNode>(chase_nodes);

	return node;
}

std::shared_ptr<NodeBase> MinionBase::MakePunchNode(std::shared_ptr<EnemyBase> mine)
{
	std::shared_ptr<NodeBase> punch_node = nullptr;

	float min_coll_ratio = 0.35f;
	float max_coll_ratio = 0.48f;
	float damage_rate = 1.5f;
	std::string my_anim_name = "double_punch";
	float approach_timing = 0.2f;
	float approach_speed = 3.f;
	std::string collider_tag = "double_punch";

	auto behavior = std::make_shared<ApproachAndAttack>(mine, min_coll_ratio, max_coll_ratio, damage_rate, my_anim_name,
		approach_timing, approach_speed, collider_tag);

	punch_node = std::make_shared<ActionNode>(behavior);

	return punch_node;
}

std::shared_ptr<NodeBase> MinionBase::MakeRoarNode(std::shared_ptr<EnemyBase> mine,const std::string& anim_name)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto roar = std::make_shared<Roar>(mine,anim_name);

	node = std::make_shared<ActionNode>(roar);

	return node;
}

std::shared_ptr<NodeBase> MinionBase::MakeEncounterRoarNode(std::shared_ptr<EnemyBase> mine)
{
	std::shared_ptr<NodeBase> node = nullptr;
	std::vector<std::shared_ptr<NodeBase>> nodes;
	auto roar_node = MakeRoarNode(mine, "roar");
	auto just_one_node = std::make_shared<JustOneNode>();
	auto decide_target = MakeDecideTargetNode(mine);

	nodes.emplace_back(just_one_node);
	nodes.emplace_back(decide_target);
	nodes.emplace_back(roar_node);

	node = std::make_shared<SequenceNode>(nodes);
	return node;
}

std::shared_ptr<NodeBase> MinionBase::MakeDecideTargetNode(std::shared_ptr<EnemyBase> mine)
{

	std::shared_ptr<NodeBase> node = nullptr;

	auto decide_target = std::make_shared<DecideAttackTargetFromPlayer>(mine, player_group_, decide_target_);

	node = std::make_shared<ActionNode>(decide_target);

	return node;
}

std::shared_ptr<NodeBase> MinionBase::MakeLookAtPlayerNode(std::shared_ptr<EnemyBase> mine, const float& time)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto behavior = std::make_shared<LookAtTarget>(mine, time);
	node = std::make_shared<ActionNode>(behavior);

	return node;
}

std::shared_ptr<NodeBase> MinionBase::MakeGrabPlayerNode(std::shared_ptr<EnemyBase> mine)
{
	std::shared_ptr<NodeBase> node = nullptr;

	// 当たり判定を表示するノード
	auto grab_behavior = std::make_shared<GrabPlayer>(animator_, rigid_body_, attack_range_group_, &pos_, &target_player_pos_, 1.f, 1.f, &on_damage_);
	auto grab_node				= std::make_shared<ActionNode>(grab_behavior);
	auto wait_node				= MakeLookAtPlayerNode(mine,1.f);
	std::vector<std::shared_ptr<NodeBase>> nodes;
	nodes.emplace_back(grab_node);
	nodes.emplace_back(wait_node);

	node = std::make_shared<SequenceNode>(nodes);
	return node;
}

std::shared_ptr<NodeBase> MinionBase::MakeAnimationCancelNode()
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto cancel_animation = std::make_shared<AnimationCancel>(animator_);
	node = std::make_shared<ActionNode>(cancel_animation);

	return node;
}

std::shared_ptr<NodeBase> MinionBase::MakeRequestAnimationNode(const std::string& anim_name)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto request_animation = std::make_shared<RequestAnimation>(animator_,anim_name);
	node = std::make_shared<ActionNode>(request_animation);

	return node;
}

std::shared_ptr<NodeBase> MinionBase::MakeCheckEndAnimationNode(const std::string& anim_name)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto check_end_animation = std::make_shared<CheckEndAnimation>(animator_,anim_name);
	node = std::make_shared<ActionNode>(check_end_animation);

	return node;
}