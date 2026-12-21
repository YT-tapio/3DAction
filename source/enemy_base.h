#pragma once
#include<functional>
#include"character_base.h"
#include"physics_interface.h"
#include"takable_damage_player_interface.h"
#include"status_holder_interface.h"
#include"phase.h"
#include"attack_target_interface.h"
#include"attack_info_holder_interface.h"
#include"lock_on_object_interface.h"

enum class AttackType;
class RigidBody;
class Punch;
class BehaviorBase;
class BehaviorTree;
class StatusContainer;
class HitRedBody;
class IEnemyObserver;
class EnemyCoolTimeController;
class IEnemyUIGroup;
class IPopupUIGroup;
class IPlayerGroup;
class IAttackRangeGroup;
class AttackInfoHolder;
class AttackTargetRepository;
class EnemyMovementSupporter;

class EnemyBase : public CharacterBase, public IPhysicsEventReceiver,
	public ITakableDamagePlayer,public IStatusHolder,public IAttackTarget, 
	public IAttackInfoHolder, public ILockOnObject
{
public:

	EnemyBase(const VECTOR& pos,bool* game_start, std::shared_ptr<IEnemyUIGroup> enemy_ui_group,std::shared_ptr<IPopupUIGroup> damage_ui_group,
		std::shared_ptr<IPlayerGroup> player_group, std::shared_ptr<IAttackRangeGroup> attack_range_group, std::shared_ptr<EnemyMovementSupporter> movement_supporter);

	virtual ~EnemyBase() override;

	void AddObserver(IEnemyObserver* observer);

	virtual void Init() override;

	virtual void Update() override;

	virtual void LateUpdate() override;

	virtual void Draw() override;

	virtual void Debug() override;

	virtual void OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object) override;

	virtual void OnCollisionStay(std::shared_ptr<IPhysicsEventReceiver> object) override;

	virtual void OnCollisionExit(std::shared_ptr<IPhysicsEventReceiver> object) override;

	virtual void OnHit(std::shared_ptr<IPhysicsEventReceiver> object) override;

	virtual void OnGround(std::shared_ptr<IPhysicsEventReceiver> object) override;

	virtual void UnGround() override;

	virtual void OnDamageFromPlayer(float damage,AttackType type,const bool is_critical) override;

	std::shared_ptr<AttackInfoHolder> GetAttackInfoHolder();

	const AttackInfo GetAttackInfo() const override;

	virtual const bool GetOnGround() const;

	virtual const bool CanLockOn() const override;

	std::shared_ptr<StatusContainer> GetStatusContainer() override;

	std::shared_ptr<RigidBody> GetRigidBody() override;

	const float GetDeltaTime() const override;

	const VECTOR GetAttackTargetPos() const override;

	const VECTOR GetCenterPos() const override;

	virtual const VECTOR GetLockOnPosition() const override;

	const AttackTargetInfo GetAttackTargetInfo() const override;


protected:

	virtual void LoadFile();

	virtual void UpdateBone();

	virtual void Death();

	virtual void MakeBehaviorTree(std::shared_ptr<EnemyBase> mine);

	void UpdateAttackTargetInfo();

	virtual const bool IsBoss() const;

protected:

	std::vector<IEnemyObserver*> observers_;

	std::shared_ptr<RigidBody> rigid_body_;
	std::shared_ptr<BehaviorBase> test_behavior_;
	std::shared_ptr<BehaviorTree> behavior_tree_;
	std::shared_ptr<EnemyCoolTimeController> cool_time_;
	std::shared_ptr<StatusContainer> status_container_;
	std::shared_ptr<HitRedBody> hit_red_body_;	// ÉqÉbÉgéûê‘Ç≠Ç»ÇÈ
	std::shared_ptr<EnemyMovementSupporter> movement_supporter_;
	std::shared_ptr<IEnemyUIGroup> enemy_ui_group_;
	std::shared_ptr<IPopupUIGroup> damage_ui_group_;
	std::shared_ptr<IPlayerGroup> player_group_;
	std::shared_ptr<IAttackRangeGroup> attack_range_group_;

	std::shared_ptr<AttackInfoHolder> attack_info_;

	std::string my_name_;
	std::string target_player_name_;

	std::function<void(std::string)> decide_target_;
	
	AttackTargetInfo attack_target_info_;

	VECTOR right_hand_pos_;
	VECTOR double_punch_coll_pos_;
	VECTOR target_player_pos_;
	VECTOR hips_pos_;
	VECTOR flat_hips_pos_;
	VECTOR disp_attack_flat_pos_;	// ínè„ìäâeÇµÇΩpos
	VECTOR lock_on_offset_dist_;

	Phase phase_;

	float fall_speed_;

	bool* game_start_;
	bool on_damage_;

private:


};