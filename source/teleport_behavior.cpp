#include<memory>
#include<string>
#include"DxLib.h"
#include"teleport_behavior.h"
#include"character_base.h"
#include"condition_timer.h"
#include"variable_timer.h"

TeleportBehavior::TeleportBehavior(std::weak_ptr<CharacterBase> owner,const float& speed,const float &time,const bool& is_registration)
	: owner_(owner)
	, timer_(std::make_shared<VariableTimer>(time))
	, speed_(speed)
	, is_registration_(is_registration)
{

}

TeleportBehavior::~TeleportBehavior()
{

}

void TeleportBehavior::Init()
{
	timer_->Init();
	if (is_registration_)
	{
		timer_->RegistrationTimeManager();
	}
	
}

void TeleportBehavior::Entry()
{
	
}

BehaviorStatus TeleportBehavior::Update()
{
	//


	return BehaviorStatus::kComplete;
}

void TeleportBehavior::Exit()
{

}