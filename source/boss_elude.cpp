#include<memory>
#include<string>
#include<vector>
#include<functional>
#include"DxLib.h"
#include"boss_elude.h"
#include"object_base.h"
#include"animator_base.h"
#include"animator_enemy.h"
#include"status.h"
#include"status_container.h"

#include"collider_base.h"
#include"capsule.h"
#include"rigid_body.h"
#include"change_method.h"
#include"hit_red_body.h"
#include"physics.h"

#include"player_group.h"
#include"enemy_ui_group.h"
#include"object_setter.h"

#include"behavior_tree.h"
#include"node_base.h"
#include"action_node.h"
#include"composite_node.h"
#include"sequence_node.h"
#include"selector_node.h"
#include"branch_node.h"
#include"random_node.h"
#include"just_one_node.h"
#include"check_phase_node.h"
#include"check_count_node.h"

#include"behavior_base.h"
#include"behavior_status.h"
#include"attack_base.h"
#include"double_punch.h"
#include"disp_attack_range.h"
#include"character_behavior.h"
#include"stamp.h"
#include"jump.h"
#include"area_of_effect_attack.h"
#include"play_sound.h"
#include"tackle.h"
#include"roar_tackle.h"
#include"animation_charge.h"
#include"chase_player.h"
#include"roar.h"
#include"effect_id.h"
#include"approach_and_attack.h"
#include"summon_enemy_group.h"
#include"decide_attack_target_from_player.h"
#include"wait_behavior.h"
#include"stop_move.h"
#include"teleport_behavior.h"
#include"elude_super_attack.h"
#include"active_rigid_body.h"
#include"check_now_animation.h"
#include"cancel_animation.h"

#include"time.h"
#include"vector_assistant.h"

#include"shadow_creater_interface.h"
#include<unordered_map>
#include"enemy_cool_time_controller.h"

#include"load_csv_file.h"

#include"brain.h"
#include"enemy_ui_group_interface.h"

#include"model_repository.h"
#include"enemy_summoner.h"

BossElude::BossElude(const VECTOR& pos, bool* game_start, std::shared_ptr<IShadowCreater> shadow_creater, std::shared_ptr<IEnemyUIGroup> enemy_ui_group,
	std::shared_ptr<IPopupUIGroup> damage_ui_group, std::shared_ptr<IPlayerGroup> player_group, std::shared_ptr<IAttackRangeGroup> attack_range_group,
	std::shared_ptr<EnemySummoner> summoner, std::shared_ptr<EnemyMovementSupporter> enemy_movement_supporter)
	: BossBase(pos, game_start, shadow_creater,enemy_ui_group, damage_ui_group, player_group, attack_range_group,enemy_movement_supporter)
{
	vel_ = VectorAssistant::VGetZero();
	dir_ = VectorAssistant::VGetZero();
	target_player_pos_ = VectorAssistant::VGetZero();
	pos_ = pos;
	double_punch_coll_pos_ = VectorAssistant::VGetZero();
	right_hand_pos_ = VectorAssistant::VGetZero();
	scale_ = VectorAssistant::VGetSame(0.15f);
	my_name_ = "";
	handle_ = ModelRepository::GetInstance().GetHandle("zako");
	// handle_ = -1;
	if (handle_ == -1) { printfDx("読み込みエラー\n"); }

	fall_speed_ = 0.f;
	rigid_body_ = std::make_shared<RigidBody>(std::make_shared<Capsule>(6.5f, 18.f, VectorAssistant::VGetZero()),
		&pos_, TRUE, FALSE, 0.03f, 0.1f);
	VECTOR hp_pos = VectorAssistant::VGet2D(1000.f, 100.f);
	VECTOR hp_size = VectorAssistant::VGet2D(500.f, 50.f);

	status_container_ = std::make_shared<StatusContainer>("zako", hp_pos, hp_size);
	hit_red_body_ = std::make_shared<HitRedBody>(handle_);
	summoner_ = summoner;
	float shadow_size = 7.f;
	shadow_creater->CreateShadow(&flat_hips_pos_, &is_active_, shadow_size);
	animator_ = std::make_shared<AnimatorEnemy>(handle_, "enemy");
	lock_on_offset_dist_ = VGet(0.f, 20.f, 0.f);

}

BossElude::~BossElude()
{

}

void BossElude::Init()
{
	// behavior_treeの生成
	rigid_body_->Init(weak_from_this());
	rigid_body_->SetTag("enemy");
	// physicsの登録
	Physics::GetInstance().AddBody(rigid_body_);
	// setterへの登録
	ObjectSetter::GetInstance().AddResource(handle_, &pos_, &rot_, &scale_);
	target_player_pos_ = player_group_->MostNearPlayerPos(pos_);
	auto physics_mine = shared_from_this();
	auto mine = std::dynamic_pointer_cast<EnemyBase>(physics_mine);
	std::shared_ptr<ObjectBase> obj_mine = mine;

	MakeBehaviorTree(mine);

	std::function<int()> get_base_hp = [this]()-> int
		{
			return static_cast<int>(status_container_->GetBaseStatus().hp);
		};
	std::function<int()> get_current_hp = [this]()-> int
		{
			return static_cast<int>(status_container_->GetCurrentStatus().hp);
		};

	// uiを作成
	enemy_ui_group_->MakeStatusUI(get_base_hp, get_current_hp, "zako");

	UpdateBone();

	
	time_->Init();
	animator_->Init();
	status_container_->Init();
	hit_red_body_->Init();
	behavior_tree_->Init();
	dir_ = VectorAssistant::VGetDirFromRotY(rot_);
	attack_target_info_.is_alive = TRUE;
}

void BossElude::MakeBehaviorTree(std::shared_ptr<EnemyBase> mine)
{
	auto current_phase = [this]() -> Phase
		{
			return phase_;
		};

	auto can_execute = [this](const std::string& name) -> bool
		{
			return cool_time_->GetIsEnd(name);
		};

	// 両手パンチのノードを生成
	auto conbo_attack_node = MakeComboAttackNode(mine, current_phase);
	// スタンプ
	auto stamp_node = MakeStampNode(mine, current_phase);
	// 魔法攻撃
	auto magic_node = MakeMagicNode(mine, current_phase);
	// タックル
	auto tackle_node = MakeMultiRoarTackleNode(mine, current_phase);
	// 敵召喚
	auto summon_enemy_node = MakeSummonEnemyGroup(mine, current_phase);
	
	// 必殺のような攻撃
	auto phase2_super_attack_node = MakeSuperAttackNode(mine, Phase::second,current_phase);
	auto phase4_super_attack_node = MakeSuperAttackNode(mine, Phase::fourth, current_phase);
	// ランダムのnodeに代入
	std::vector<std::shared_ptr<NodeBase>> attack_random_nodes;
	attack_random_nodes.emplace_back(conbo_attack_node);
	attack_random_nodes.emplace_back(stamp_node);
	attack_random_nodes.emplace_back(tackle_node);
	
	// 追いかけるときのノード
	std::vector<std::shared_ptr<NodeBase>> random_nodes_far;
	
	auto random_attack_node = std::make_shared<RandomNode>(attack_random_nodes);

	std::vector<std::shared_ptr<NodeBase>> attack_nodes;
	attack_nodes.emplace_back(phase2_super_attack_node);
	attack_nodes.emplace_back(summon_enemy_node);
	attack_nodes.emplace_back(phase4_super_attack_node);
	attack_nodes.emplace_back(random_attack_node);
	auto attack_node = std::make_shared<SelectorNode>(attack_nodes);
	std::vector<std::shared_ptr<NodeBase>> infite_nodes;

	auto decide_target_node = MakeDecideTargetNode(mine);

	infite_nodes.emplace_back(decide_target_node);
	infite_nodes.emplace_back(attack_node);
	auto infite_node = std::make_shared<SequenceNode>(infite_nodes);

	// エフェクトによる攻撃
	auto chase_node = MakeChaseNode(mine);
	auto far_magic_node = MakeMagicNode(mine, current_phase);
	/*-------*/
	random_nodes_far.emplace_back(far_magic_node);
	random_nodes_far.emplace_back(chase_node);

	// 遠いときのnode
	std::shared_ptr<NodeBase> random_far_nodes2 = std::make_shared<RandomNode>(random_nodes_far);

	std::pair<std::shared_ptr<NodeBase>, std::shared_ptr<NodeBase>> nodes;
	//nodes_.first = random_far_nodes2;
	nodes.first = random_far_nodes2;
	nodes.second = infite_node;

	std::function<bool()> condition = [this]()-> bool
		{
			float dist_to_player = VSize(VSub(target_player_pos_, pos_));
			return dist_to_player > 18.f;
		};
	std::shared_ptr<NodeBase> roar_node = MakeRoarNode(mine);

	std::shared_ptr<NodeBase> action_branch_node = std::make_shared<BranchNode>(nodes,
		condition);
	std::vector<std::shared_ptr<NodeBase>> first_nodes;
	first_nodes.emplace_back(roar_node);
	first_nodes.emplace_back(action_branch_node);
	std::shared_ptr<NodeBase> first_node = std::make_shared<SelectorNode>(first_nodes);

	// behavior_treeの生成
	behavior_tree_ = std::make_shared<BehaviorTree>(first_node);
}

void BossElude::LoadFile()
{

}

std::shared_ptr<NodeBase> BossElude::MakeMagicNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase)
{
	std::shared_ptr<NodeBase> node_;
	// エフェクトによる攻撃
	std::vector<std::shared_ptr<NodeBase>>  area_of_effect_nodes;
	float area_of_effect_radius = 10.f;
	// 攻撃

	std::shared_ptr<BehaviorBase> behavior = std::make_shared<AreaOfEffectAttack>(
		mine, "charge", 0.f, 0.9f, VectorAssistant::VGetSame(2.f), area_of_effect_radius, EffectID::kAreaOfEffect, 2.f, 1.f,attack_info_);
	std::shared_ptr<NodeBase> area_of_effect_node = std::make_shared<ActionNode>(behavior);

	// ノード終わりじゃなく当たり判定が終わったら描画させたいよね
	// 終了条件はこのbehaviorが終了しているとき
	auto ui_AoE_end_function = [area_of_effect_node]() -> bool { return area_of_effect_node->GetStatus() == BehaviorStatus::kComplete; };

	auto check_phase_node = std::make_shared<CheckPhaseNode>(Phase::first, current_phase);

	std::shared_ptr<BehaviorBase> range = std::make_shared<DispAttackRange>(
		mine, &target_player_pos_, VGet(area_of_effect_radius, 1.f, area_of_effect_radius), ui_AoE_end_function, 2.f, attack_range_group_);

	// ui表示
	std::shared_ptr<NodeBase> area_of_effect_ui_node = std::make_shared<ActionNode>(range);

	// ui表示から先に入れる
	area_of_effect_nodes.push_back(check_phase_node);
	area_of_effect_nodes.push_back(area_of_effect_ui_node);
	area_of_effect_nodes.push_back(area_of_effect_node);

	node_ = std::make_shared<SequenceNode>(area_of_effect_nodes);

	return node_;
}

std::shared_ptr<NodeBase> BossElude::MakeRoarTackleNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase)
{
	std::shared_ptr<NodeBase> node;

	std::shared_ptr<NodeBase> tackle_voice_node = std::make_shared<ActionNode>(
		std::make_shared<PlaySound3D>(mine, &pos_, "tackle_voice"));

	std::shared_ptr<ColliderBase> collider = std::make_shared<Capsule>(10.5f, 18.f,
		VectorAssistant::VGetZero());

	std::shared_ptr<RigidBody> rigid_body = std::make_shared<RigidBody>(collider, &pos_, FALSE, TRUE, 0.1f, 1.f);
	std::shared_ptr<BehaviorBase> tackle = std::make_shared<RoarTackle>(mine, rigid_body, "tackle", 1.f, 2.f, 1.f, attack_range_group_,attack_info_);
	std::shared_ptr<NodeBase> tackle_node = std::make_shared<ActionNode>(tackle);
	auto check_phase_node = std::make_shared<CheckPhaseNode>(Phase::second, current_phase);
	std::vector<std::shared_ptr<NodeBase>> tackle_nodes;
	tackle_nodes.emplace_back(check_phase_node);
	tackle_nodes.emplace_back(tackle_voice_node);
	tackle_nodes.emplace_back(tackle_node);

	node = std::make_shared<SequenceNode>(tackle_nodes);

	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeMultiRoarTackleNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto tackle_node = MakeRoarTackleNode(mine,current_phase);
	auto check_third_phase = std::make_shared<CheckPhaseNode>(Phase::third, current_phase);

	std::vector<std::shared_ptr<NodeBase>> nodes_;

	nodes_.emplace_back(tackle_node);
	nodes_.emplace_back(check_third_phase);
	nodes_.emplace_back(tackle_node);
	nodes_.emplace_back(tackle_node);

	node = std::make_shared<SequenceNode>(nodes_);

	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeStampNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase)
{
	std::shared_ptr<NodeBase> node;

	// 上から降ってくるノードを生成
	std::vector<std::shared_ptr<NodeBase>> stump_nodes;


	auto phase_node = std::make_shared<CheckPhaseNode>(Phase::second, current_phase);

	auto jump_node = MakeJumpNode(mine, "jumping_attack", 0.38f, 0.45f, 1.f);
	
	// スタンプ
	float stump_radius = 60.f;
	auto stamp = std::make_shared<Stamp>(mine, &pos_, stump_radius, "jumping_attack", 2.f, attack_info_);
	// スタンプノード
	auto stamp_action_node = std::make_shared<ActionNode>(stamp);

	auto ui_stump_end_function = [this]() -> bool
		{
			if (animator_->GetRatio("jumping_attack") > 0.5f)
			{
				return rigid_body_->GetIsLanding();
			}
			return FALSE;
		};

	auto disp_range = std::make_shared<DispAttackRange>(mine, &pos_, VGet(stump_radius, 1.f, stump_radius), ui_stump_end_function, 3.f, attack_range_group_);
	auto stamp_ui_node = std::make_shared<ActionNode>(disp_range);
	stump_nodes.push_back(phase_node);
	stump_nodes.push_back(stamp_ui_node);
	stump_nodes.push_back(jump_node);
	stump_nodes.push_back(stamp_action_node);

	node = std::make_shared<SequenceNode>(stump_nodes);

	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeJumpNode(std::shared_ptr<EnemyBase> mine,const std::string& anim_name,const float& timing_min,const float& timing_max,const float& power)
{
	std::shared_ptr<NodeBase> node;

	std::pair<float, float> timing;
	timing.first = timing_min;
	timing.second = timing_max;
	// ジャンプ
	auto jump = std::make_shared<Jump>(mine, anim_name, timing, power);
	// ジャンプノード
	node = std::make_shared<ActionNode>(jump);
	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeDoublePunchNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase)
{
	std::shared_ptr<NodeBase> node = nullptr;

	std::shared_ptr<BehaviorBase> double_punch = std::make_shared<DoublePunch>(mine,
		"double_punch", 0.35f, 0.5f, &double_punch_coll_pos_, 3.0f, 6.f, 1.f);
	std::shared_ptr<NodeBase> double_punch_node = std::make_shared<ActionNode>(double_punch);
	node = double_punch_node;
	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeComboAttackNode(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase)
{
	std::shared_ptr<NodeBase> node = nullptr;

	const std::string file_path = "data/csv/enemies/zako/behavior/combo_datas.csv";

	auto datas = LoadCSVFile::GetInstance().GetData(file_path, 1);

	std::vector<std::shared_ptr<BehaviorBase>> combos;

	int current_index = 0;
	for (int i = 0; i < datas.indices.size(); i++)
	{
		auto min_coll_ratio = stof(datas.string_datas[current_index]);
		current_index++;
		auto max_coll_ratio = stof(datas.string_datas[current_index]);
		current_index++;
		auto damage_rate = stof(datas.string_datas[current_index]);
		current_index++;
		auto my_anim_name = datas.string_datas[current_index];
		current_index++;
		auto approach_timing = stof(datas.string_datas[current_index]);
		current_index++;
		auto approach_speed = stof(datas.string_datas[current_index]);
		current_index++;
		auto collider_tag = datas.string_datas[current_index];
		current_index++;
		combos.emplace_back(std::make_shared<ApproachAndAttack>(mine, min_coll_ratio,
			max_coll_ratio, damage_rate, my_anim_name, approach_timing, approach_speed, collider_tag));
	}

	std::vector<std::shared_ptr<NodeBase>> combo_attack_nodes;
	for (auto& combo : combos)
	{
		combo_attack_nodes.emplace_back(std::make_shared<ActionNode>(combo));
	}

	node = std::make_shared<SequenceNode>(combo_attack_nodes);

	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeChaseNode(std::shared_ptr<EnemyBase> mine)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto chase_player = std::make_shared<ChasePlayer>(mine, movement_supporter_,"run", &target_player_pos_, 0.5f);
	auto chase_player_node = std::make_shared<ActionNode>(chase_player);
	auto decide_target_node = MakeDecideTargetNode(mine);
	std::vector<std::shared_ptr<NodeBase>> nodes;
	nodes.emplace_back(decide_target_node);
	nodes.emplace_back(chase_player_node);
	node = std::make_shared<SequenceNode>(nodes);
	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeRoarNode(std::shared_ptr<EnemyBase> mine)
{
	std::shared_ptr<NodeBase> node = nullptr;

	std::vector<std::shared_ptr<NodeBase>> roar_nodes;

	auto roar = std::make_shared<Roar>(mine,"roar");

	auto roar_node = std::make_shared<ActionNode>(roar);
	auto just_one_node = std::make_shared<JustOneNode>();

	roar_nodes.emplace_back(just_one_node);
	roar_nodes.emplace_back(roar_node);

	node = std::make_shared<SequenceNode>(roar_nodes);

	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeDecideTargetNode(std::shared_ptr<EnemyBase> mine)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto decide_target = std::make_shared<DecideAttackTargetFromPlayer>(mine, player_group_, decide_target_);

	node = std::make_shared<ActionNode>(decide_target);

	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeSummonEnemyGroup(std::shared_ptr<EnemyBase> mine, std::function<Phase()> current_phase)
{
	std::shared_ptr<NodeBase> node = nullptr;

	std::vector<std::shared_ptr<NodeBase>> summon_nodes;

	auto summon_behavior = std::make_shared<SummonEnemyGroup>(mine, summoner_, VGet(0.f, 0.f, 0.f), "name");

	auto phase_node = std::make_shared<CheckPhaseNode>(Phase::third, current_phase);
	auto summon_node = std::make_shared<ActionNode>(summon_behavior);
	auto just_one_node = std::make_shared<JustOneNode>();

	summon_nodes.emplace_back(phase_node);
	summon_nodes.emplace_back(just_one_node);
	summon_nodes.emplace_back(summon_node);
	
	node = std::make_shared<SequenceNode>(summon_nodes);

	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeStopMoveNode()
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto cant_move = std::make_shared<StopMove>(rigid_body_);
	node = std::make_shared<ActionNode>(cant_move);
	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeSuperAttackNode(std::shared_ptr<EnemyBase> mine, const Phase& phase,std::function<Phase()> current_phase)
{
	std::shared_ptr<NodeBase> node = nullptr;

	std::vector<std::shared_ptr<NodeBase>> nodes;
	auto first_teleport = MakeTeleportNode(VGet(15.f, -0.f, -130.f), 0.2f);
	std::weak_ptr<AnimatorBase> animator = animator_;
	auto just_one_node = std::make_shared<JustOneNode>();
	auto check_phase_node = std::make_shared<CheckPhaseNode>(phase, current_phase);
	auto super_attack_behavior = std::make_shared<EludeSuperAttack>(animator);
	auto super_attack_node = std::make_shared<ActionNode>(super_attack_behavior);
	auto second_teleport = MakeTeleportNode(VGet(12.4f, -17.3f, -104.f), 0.2f);
	auto active_rigid_body_node = std::make_shared<ActionNode>(std::make_shared<ActiveRigidBody>(rigid_body_));
	auto check_anim_node = std::make_shared<ActionNode>(std::make_shared<CheckNowAnimation>(animator, "tired_idle"));
	auto wait_node = std::make_shared<ActionNode>(std::make_shared<WaitBehavior>(5.f));
	auto anim_cancel_node = std::make_shared<ActionNode>(std::make_shared <CancelAnimation>(animator));
	nodes.emplace_back(check_phase_node);
	nodes.emplace_back(just_one_node);
	nodes.emplace_back(first_teleport);
	nodes.emplace_back(super_attack_node);
	nodes.emplace_back(second_teleport);
	nodes.emplace_back(active_rigid_body_node);
	nodes.emplace_back(check_anim_node);			// ここで疲れているアニメーションなのかをチェック
	nodes.emplace_back(wait_node);
	nodes.emplace_back(anim_cancel_node);
	// カメラの起動
	// アニメーション再生
	// 必殺技専用のクラス

	node = std::make_shared<SequenceNode>(nodes);

	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeWaitNode(const float& time)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto wait_behavior = std::make_shared<WaitBehavior>(time);

	node = std::make_shared<ActionNode>(wait_behavior);

	return node;
}

std::shared_ptr<NodeBase> BossElude::MakeTeleportNode(const VECTOR& teleport_pos, const float& speed)
{
	std::shared_ptr<NodeBase> node = nullptr;

	auto teleport = std::make_shared<TeleportBehavior>(this, rigid_body_, teleport_pos, 30.f, speed, TRUE);
	node = std::make_shared<ActionNode>(teleport);
	return node;
}