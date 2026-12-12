#pragma once
#include"enemy_base.h"
#include"summonable_interface.h"

class NodeBase;
class IShadowCreater;
class IEnemyUIGroup;
class IPopupUIGroup;
class IPlayerGroup;
class IAttackRangeGroup;
class AttackTargetRepository;

class MinionBase : public EnemyBase , public ISummonable
{
public:

	MinionBase(const VECTOR& pos, bool* game_start, std::shared_ptr<IShadowCreater> shadow_creater,std::shared_ptr<IEnemyUIGroup> enemy_ui_group, std::shared_ptr<IPopupUIGroup> damage_ui_group,
		std::shared_ptr<IPlayerGroup> player_group, std::shared_ptr<IAttackRangeGroup> attack_range_group, std::shared_ptr<EnemyMovementSupporter> movement_supporter);

	virtual ~MinionBase() override;

	virtual void Init() override;

	virtual void Update() override;

	virtual void LateUpdate() override;

	virtual void Draw() override;

	virtual void Debug() override;

	virtual void OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object) override;

	virtual void OnCollisionStay(std::shared_ptr<IPhysicsEventReceiver> object) override;

	virtual void OnCollisionExit(std::shared_ptr<IPhysicsEventReceiver> object) override;

	virtual void OnGround(std::shared_ptr<IPhysicsEventReceiver> object) override;

	virtual void UnGround() override;

	virtual void Summon(const VECTOR& pos) override;

protected:

	virtual void MakeBehaviorTree(std::shared_ptr<EnemyBase> mine) override;

	const bool IsBoss() const override;

private:

	std::shared_ptr<NodeBase> MakeChaseNode(std::shared_ptr<EnemyBase> mine);

	std::shared_ptr<NodeBase> MakePunchNode(std::shared_ptr<EnemyBase> mine);

	std::shared_ptr<NodeBase> MakeRoarNode(std::shared_ptr<EnemyBase> mine, const std::string& anim_name);

	std::shared_ptr<NodeBase> MakeEncounterRoarNode(std::shared_ptr<EnemyBase> mine);

	std::shared_ptr<NodeBase> MakeDecideTargetNode(std::shared_ptr<EnemyBase> mine);

	std::shared_ptr<NodeBase> MakeLookAtPlayerNode(std::shared_ptr<EnemyBase> mine, const float& time);

	std::shared_ptr<NodeBase> MakeGrabPlayerNode(std::shared_ptr<EnemyBase> mine);

	std::shared_ptr<NodeBase> MakeAnimationCancelNode();

	std::shared_ptr<NodeBase> MakeRequestAnimationNode(const std::string& anim_name);

	std::shared_ptr<NodeBase> MakeCheckEndAnimationNode(const std::string& anim_name);

};