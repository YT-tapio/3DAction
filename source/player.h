#pragma once
#include"character_base.h"
#include"physics_interface.h"
#include"takable_heal_player_interface.h"
#include"takable_damage_enemy_interface.h"
#include"input_change_interface.h"
#include"status_holder_interface.h"
#include"skill_type.h"
#include"enemy_observer_interface.h"
#include"attack_target_interface.h"
#include"revivable_interface.h"
#include"grabbable_interface.h"

enum class AttackType;
class RigidBody;
class InputBase;
class CheckMyArea;
class SkillBase;
class ObjectBase;
class BehaviorBase;
class StatusContainer;
class IPlayerUIGroup;
class IPlayerUIController;
class ConditionTimer;
class IPlayerObserver;
class IShadowCreater;
class IPopupUIGroup;
class Bullet;
class AttackTargetRepository;
class RevivePlayer;
class GrabController;

class Player : public CharacterBase , public IPhysicsEventReceiver,
	public ITakableHealPlayer,public ITakableDamageEnemy,public IInputChange,public IStatusHolder,
	public IEnemyObserver,public IAttackTarget,public IRevivable,public IGrabbable
{
public:

	Player(VECTOR* camera_dir, std::shared_ptr<InputBase> input,const std::string name,std::shared_ptr<IPlayerUIController> player_ui_group,
		std::shared_ptr<IShadowCreater> shadow_creater, std::shared_ptr<IPopupUIGroup> damage_ui_group, std::shared_ptr<AttackTargetRepository> attack_target_repository,bool* can_revive);

	~Player() override;

	void AddObserver(IPlayerObserver* observer);

	void Init() override;

	void Update() override;
	
	void LateUpdate() override;

	void ResetVelocity();

	void SetVelocity(const VECTOR& velocity);

	void SetRotation(const VECTOR& rot) override;

	void SetDirection(const VECTOR& direction);

	void SetIsStop(bool flag);

	void Draw() override;

	void Debug() override;

	void OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object) override;

	void OnCollisionStay(std::shared_ptr<IPhysicsEventReceiver> object) override;

	void OnCollisionExit(std::shared_ptr<IPhysicsEventReceiver> object) override;

	void OnGround(std::shared_ptr<IPhysicsEventReceiver> object) override;

	void UnGround() override;

	void OnHealFromPlayer(float heal) override;

	void OnDamageFromEnemy(float damage,AttackType type, const bool is_critical = FALSE) override;

	void InputChange(std::shared_ptr<InputBase> input) override;

	void OnEnemyDeath() override;

	void Revive() override;

	void GrabRelease() override;

	VECTOR* GetHeadPos();

	VECTOR* GetRightHandPos();

	VECTOR* GetLeftHandPos();

	VECTOR* GetPosPtr();

	std::vector<std::weak_ptr<ObjectBase>> GetMyAreaObject();

	std::shared_ptr<RigidBody> GetRigidBody() override;

	std::shared_ptr<StatusContainer> GetStatusContainer() override;

	const std::shared_ptr<const InputBase> GetInput() const;

	const AttackTargetInfo GetAttackTargetInfo() const;

	const int GetSkillID(SkillType type) const;

	const float GetSkillCoolTime(SkillType type) const;
	
	const float GetDeltaTime() const override;
	
	const float GetDetectionRadius() const;

	const bool GetSkillCanUse(SkillType type) const;

	const bool GetOnDamage() const;

	const bool GetIsMove() const;

	const bool GetOnGround() const override;

	const bool GetIsDash() const;

	const bool GetIsStop() const;

	const bool GetCanMove() const;

	const bool GetIsAlive() const override;

	const bool GrabReleaseRequest() const override;

	const VECTOR GetDirection()const;

	const VECTOR GetInputDir() const;

	const VECTOR GetHipPos() const;

	const std::string GetName() const;

private:

	void LoadFile(const char* file_path, const std::string my_name);

	void MakeSkill(std::weak_ptr<Player> owner);

	void Move();

	void Gravity();

	void UpdateBone();

	void DecideAttackTarget();

	void EffectUpdate();

	void AttackTargetInfoUpdate();

	void MakeSkillUI();

private:
	
	enum class State
	{
		kIdle,
		kTakeDamage,
		kHeld,
		kDeath
	};

	std::vector<IPlayerObserver*> observers_;

	std::shared_ptr<RigidBody> rigid_body_;		// 
	std::shared_ptr<const InputBase> input_;		// 
	std::shared_ptr<CheckMyArea> my_area_;		// 
	std::shared_ptr<SkillBase> skill_;					// 
	std::shared_ptr<SkillBase> second_skill_;		// 
	std::shared_ptr<BehaviorBase> test_behavior_;//
	std::shared_ptr<SkillBase> avoid_;
	std::shared_ptr<SkillBase> jump_;
	std::shared_ptr<SkillBase> jump_infite_attack_;
	std::shared_ptr<StatusContainer> status_container_;
	std::shared_ptr<IPlayerUIController> player_ui_controller_;
	std::shared_ptr<IPopupUIGroup> popup_ui_group_;
	std::shared_ptr<Bullet> bullet_;
	std::shared_ptr<ConditionTimer> enemy_death_offset_timer_;	// ŠÔ‚ª‚½‚Á‚Ä‚©‚ç“G‚ª€‚ñ‚¾‚Æ‚«‚Ìˆ—‚ğs‚¤
	std::shared_ptr<RevivePlayer> revive_;
	std::shared_ptr<GrabController> grab_controller_;


	AttackTargetInfo attack_target_info_;

	VECTOR* camera_dir_;
	VECTOR right_hand_pos_;
	VECTOR left_hand_pos_;
	VECTOR head_pos_;
	VECTOR hip_pos_;

	VECTOR attack_target_pos_;

	State state_;

	std::string name_;
	std::string job_;
	int normal_skill_id_;
	int strong_skill_id_;

	float speed_;
	float target_rot_y_;
	float fall_speed_;

	float avoid_stamina_consumption_;

	float detection_radius_;

	bool on_damage_;	// UŒ‚‚ğ‚­‚ç‚Á‚½uŠÔ
	bool is_move_;
	bool is_dash_;
	bool* is_punch_;
	bool can_move_;		// ˆÚ“®‚Ì‹–‰Â
	bool is_stop_;		// ‘€ì‚ğ‚³‚¹‚È‚¢‚½‚ß‚Ìƒtƒ‰ƒO
	bool is_attack_target_in_range_;		// UŒ‚‘ÎÛ‚ª”ÍˆÍ“à‚É‚¢‚é‚Ì‚©
	bool is_death_enemy_;
};
