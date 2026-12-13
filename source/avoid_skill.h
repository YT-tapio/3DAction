#pragma once
#include"skill_base.h"

class GrabController;

class AvoidSkill : public SkillBase
{
public:

	AvoidSkill(std::weak_ptr<Player> owner, float speed,float stamina_consumption,std::weak_ptr<GrabController> grab_controller);

	~AvoidSkill() override;

	void Init() override;

	void Update() override;

	void Debug() override;


private:

	const bool CheckCanAvoid(std::shared_ptr<Player> owner) const;

	void DecideVelocity(std::shared_ptr<Player> owner);

private:

	std::weak_ptr<GrabController> grab_controller_;

	float speed_;
	float stamina_consumption_;
};