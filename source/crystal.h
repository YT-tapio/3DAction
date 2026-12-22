#pragma once
#include"enemy_base.h"

class IPhysicsEventReceiver;

class Crystal : public EnemyBase
{
public:

	Crystal(const VECTOR& pos, bool* game_start, std::shared_ptr<IEnemyUIGroup> enemy_ui_group, std::shared_ptr<IPopupUIGroup> damage_ui_group,
		std::shared_ptr<IPlayerGroup> player_group, std::shared_ptr<IAttackRangeGroup> attack_range_group, std::shared_ptr<EnemyMovementSupporter> movement_supporter);

	~Crystal() override;

	void Init() override;

	void Update() override;

	void Draw() override;

	void Debug() override;

	void OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object) override;

private:

	void Death() override;

private:

};