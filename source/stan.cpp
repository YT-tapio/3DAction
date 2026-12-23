#include<memory>
#include<string>
#include<unordered_map>
#include"DxLib.h"
#include"stan.h"
#include"physics.h"
#include"rigid_body.h"
#include"collider_base.h"
#include"sphere.h"
#include"vector_assistant.h"
#include"condition_timer.h"
#include"effect_end_state.h"
#include"effect_id.h"
#include"effect_manager.h"

Stan::Stan()
	: IBehavior()
	, IPhysicsEventReceiver()
	, offset_timer_(std::make_shared<ConditionTimer>(2.f))
	, active_timer_(std::make_shared<ConditionTimer>(10.f))
	, effect_name_("")
	, pos_(VectorAssistant::VGetZero())
	, state_(State::offset)
	, effect_size_(1.f)
{
	// 大きさ
	auto collider = std::make_shared<Sphere>(10.f, VectorAssistant::VGetZero());
	rigid_body_ = std::make_shared<RigidBody>(collider, &pos_, FALSE, TRUE, 0.f, 0.f);
}

Stan::~Stan()
{

}

void Stan::Init()
{
	rigid_body_->Init(weak_from_this());
	rigid_body_->SetTag("stan");
	offset_timer_->Init();
	active_timer_->Init();
	state_ = State::offset;
}

void Stan::Entry()
{
	// 当たり判定をアクティブに
	state_ = State::offset;
	// タイマーを開始
	offset_timer_->ReStart();
}

BehaviorStatus Stan::Update()
{
	// 時間が終わったらCompleteを返す
	
	switch (state_)
	{
	case State::offset:
		return OffsetUpdate();
		break;

	case State::active:
		return ActiveUpdate();
		break;
	}


	return BehaviorStatus::kComplete;
}

void Stan::Exit()
{
	rigid_body_->NotActive();
	//EffectManager::GetInstance().End(EffectID::kStan, EffectEndState::kTotal);
}

void Stan::OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object)
{
	
}

std::shared_ptr<RigidBody> Stan::GetRigidBody()
{
	return rigid_body_;
}

BehaviorStatus Stan::OffsetUpdate()
{
	offset_timer_->Update();
	if (offset_timer_->GetIsEnd())
	{
		// 次のステートへ
		offset_timer_->Stop();
		active_timer_->ReStart();
		rigid_body_->Active();
		//EffectManager::GetInstance().Play(EffectID::kStan);
		state_ = State::active;
	}
	return BehaviorStatus::kRunning;
}

BehaviorStatus Stan::ActiveUpdate()
{
	active_timer_->Update();
	if (active_timer_->GetIsEnd())
	{
		// completeを返す
		active_timer_->Stop();
		rigid_body_->NotActive();
		return BehaviorStatus::kComplete;
	}
	return BehaviorStatus::kRunning;
}
