#include<memory>
#include<string>
#include"DxLib.h"
#include"teleport_behavior.h"
#include"character_base.h"
#include"condition_timer.h"
#include"variable_timer.h"
#include"rigid_body.h"
#include"time.h"
#include"lerp.h"

TeleportBehavior::TeleportBehavior(CharacterBase* owner, std::weak_ptr<RigidBody> owner_rigid_body, const VECTOR& teleport_pos, const float& down_value,const float& speed, const bool& is_registration)
	: owner_(owner)
	, owner_rigid_body_(owner_rigid_body)
	, time_(std::make_shared<Time>())
	, state_(State::kBefore)
	, teleport_pos_(teleport_pos)
	, before_teleport_pos_(VectorAssistant::VGetZero())
	, speed_(speed)
	, down_value_(down_value)
	, is_registration_(is_registration)
	, is_teleport_(FALSE)
{

}

TeleportBehavior::~TeleportBehavior()
{

}

void TeleportBehavior::Init()
{
	time_->Init();
	
}

void TeleportBehavior::Entry()
{
	// rigid_bodyをオフにする
	if (auto rigid_body = owner_rigid_body_.lock())
	{
		rigid_body->NotActive();
	}
	is_teleport_ = FALSE;
	state_ = State::kBefore;
	auto pos = owner_->GetPosition();
	// ここでテレポートの沈む座標を決める
	before_teleport_pos_ = VAdd(pos, VGet(0.f, -down_value_, 0.f));
}

BehaviorStatus TeleportBehavior::Update()
{
	// 
	if (owner_ == nullptr)
	{
		return BehaviorStatus::kFailure;
	}

	time_->Update();

	switch (state_)
	{
	case State::kBefore:
		return BeforeTeleportUpdate();
		break;

	case State::kAfter:
		return AfterTeleportUpdate();
		break;

	}

	return BehaviorStatus::kFailure;
}

void TeleportBehavior::Exit()
{

}

BehaviorStatus TeleportBehavior::BeforeTeleportUpdate()
{
	auto pos = owner_->GetPosition();
	auto speed = speed_ * time_->GetFPSRate();
	auto future_pos = Lerp::LerpV(pos, before_teleport_pos_, speed);
	
	if (VectorAssistant::IsSamePos(future_pos, before_teleport_pos_))
	{
		// テレポートのposのちょっとしたに移動
		// テレポート場所に移動
		future_pos = VAdd(teleport_pos_, VGet(0.f, -down_value_, 0.f));
		// 中心を向く
		auto dir = VectorAssistant::VGetReverce(VectorAssistant::VGetDir(future_pos, VectorAssistant::VGetZero()));
		auto rot_y = VectorAssistant::VGetTan(dir);
		auto rot = VGet(0.f, rot_y, 0.f);
		owner_->SetRotation(rot);

		state_ = State::kAfter;
	}

	owner_->Teleport(future_pos);
	return BehaviorStatus::kRunning;
}

BehaviorStatus TeleportBehavior::AfterTeleportUpdate()
{
	auto pos = owner_->GetPosition();
	auto speed = speed_ * time_->GetFPSRate();
	auto future_pos = Lerp::LerpV(pos, teleport_pos_, speed);
	
	if (VectorAssistant::IsSamePos(future_pos, teleport_pos_))
	{
		owner_->Teleport(teleport_pos_);
		return BehaviorStatus::kComplete;
	}

	owner_->Teleport(future_pos);
	return BehaviorStatus::kRunning;
}