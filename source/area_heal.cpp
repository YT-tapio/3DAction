#include<memory>
#include"DxLib.h"
#include"area_heal.h"
#include"behavior_status.h"
#include"faction.h"
#include"takable_heal_player_interface.h"
#include"takable_heal_enemy_interface.h"
#include"rigid_body.h"
#include"collider_base.h"
#include"sphere.h"
#include<unordered_map>
#include<string>
#include"physics.h"
#include"physics_interface.h"

AreaHeal::AreaHeal(float* heal_value)
	: IBehavior()
	, IPhysicsEventReceiver()
	, pos_(VectorAssistant::VGetZero())
	, heal_value_(heal_value)
{
	auto collider = std::make_shared<Sphere>(10.f, VectorAssistant::VGetZero());
	rigid_body_ = std::make_shared<RigidBody>(collider, &pos_, FALSE, FALSE, 0.f, 0.f);
}

AreaHeal::~AreaHeal()
{

}

void AreaHeal::Init()
{
	rigid_body_->Init(weak_from_this());

}

void AreaHeal::Entry()
{

}

BehaviorStatus AreaHeal::Update()
{
	return BehaviorStatus::kFailure;
}

void AreaHeal::Exit()
{

}

void AreaHeal::OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object)
{
	auto tag = object->GetRigidBody()->GetTag();
	// ’N‚Éƒq[ƒ‹‚ğ•ª‚¯—^‚¦‚é‚©‚ğ’²‚×‚é
	switch (target_faction_)
	{
	case Faction::player:
		if (tag == "player")
		{
			auto player = std::dynamic_pointer_cast<ITakableHealPlayer>(object);
			// ƒq[ƒ‹—Ê
			player->OnHealFromPlayer(*heal_value_);
		}

		break;

	case Faction::enemy:
		if (tag == "enemy")
		{
			auto enemy = std::dynamic_pointer_cast<ITakableHealEnemy>(object);
			//enemy->
		}

		break;
	}
}

std::shared_ptr<RigidBody> AreaHeal::GetRigidBody()
{
	return rigid_body_;
}
