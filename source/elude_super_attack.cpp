#include<memory>
#include<string>
#include"DxLib.h"
#include"condition_timer.h"
#include"elude_super_attack.h"
#include<unordered_map>
#include"physics.h"
#include"rigid_body.h"
#include"collider_base.h"
#include"sphere.h"
#include"capsule.h"
#include"vector_assistant.h"
#include"animator_base.h"
#include"effect_manager.h"
#include"effect_id.h"
#include"takable_damage_enemy_interface.h"
#include"attack_type.h"
#include"check_elude_super_attack.h"

EludeSuperAttack::EludeSuperAttack(std::weak_ptr<AnimatorBase> owner_animator)
	: IBehavior()
	, owner_animator_(owner_animator)
	, timer_(std::make_shared<ConditionTimer>(10.f))
	, pos_(VGet(0.f,0.f,0.f))
	, state_(State::charging_before)
{
	const float kRadius = 250.f;
	auto collider = std::make_shared<Sphere>(kRadius, VectorAssistant::VGetZero());
	rigid_body_ = std::make_shared<RigidBody>(collider, &pos_, FALSE, TRUE, 0.f, 0.f);
}

EludeSuperAttack::~EludeSuperAttack()
{

}

void EludeSuperAttack::Init()
{
	timer_->Init();
	rigid_body_->Init(weak_from_this());
	rigid_body_->SetTag("super_attack");
	rigid_body_->NotActive();
	Physics::GetInstance().AddBody(rigid_body_);
}


void EludeSuperAttack::Entry()
{
	// アニメーションを再生
	if (auto animator = owner_animator_.lock())
	{
		animator->PlayRequest(kAnimName);
	}
	state_ = State::charging_before;
	CheckEludeSuperAttack::GetInstance().SetIsCreate(TRUE);
}

BehaviorStatus EludeSuperAttack::Update()
{
	// アニメーションのタイミングを見極める
	auto animator = owner_animator_.lock();
	if (animator == nullptr) { return BehaviorStatus::kFailure; }
	
	switch (state_)
	{
	case State::charging_before:
		return ChargingBeforeUpdate(animator);
		break;

	case State::charging:
		return ChargingUpdate(animator);
		break;

	case State::charging_after:
		return ChargingAfterUpdate(animator);
		break;
	}

	return BehaviorStatus::kFailure;
}

void EludeSuperAttack::Exit()
{

}

void EludeSuperAttack::Debug()
{
	// 
	rigid_body_->Debug();
}

void EludeSuperAttack::OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object)
{
	// プレイヤーにダメージを与える
	auto other_tag = object->GetRigidBody()->GetTag();

	if (other_tag == "player")
	{
		if (auto player = std::dynamic_pointer_cast<ITakableDamageEnemy>(object))
		{
			// 固定ダメージを与える
			auto damage = 20.f;
			player->OnDamageFromEnemy(damage, AttackType::kMagic, FALSE);
		}
	}
}

std::shared_ptr<RigidBody> EludeSuperAttack::GetRigidBody()
{
	return rigid_body_;
}

BehaviorStatus EludeSuperAttack::ChargingBeforeUpdate(std::shared_ptr<AnimatorBase> animator)
{
	auto ratio = 0.3f;
	if (animator->GetRatio(kAnimName) >= ratio)
	{
		animator->Stop();
		// タイマーをStart
		timer_->ReStart();
		state_ = State::charging;
		// エフェクトの再生
		//EffectManager::GetInstance().Play(EffectID::kEludeSuperAttack);
	}
	return BehaviorStatus::kRunning;
}

BehaviorStatus EludeSuperAttack::ChargingUpdate(std::shared_ptr<AnimatorBase> animator)
{
	timer_->Update();
	// ここで
	if (CheckEludeSuperAttack::GetInstance().IsBreakCrystal())
	{
		animator->PlayRequest("tired_idle");
		animator->Start();
		return BehaviorStatus::kComplete;
	}

	if (timer_->GetIsEnd())
	{
		// アニメーションの再生を開始
		animator->Start();
		//
		EffectManager::GetInstance().Play(EffectID::kHandAura);
		// 当たり判定をON
		rigid_body_->Active();
		state_ = State::charging_after;
	}

	return BehaviorStatus::kRunning;
}

BehaviorStatus EludeSuperAttack::ChargingAfterUpdate(std::shared_ptr<AnimatorBase> animator)
{
	// アニメーションが終了すれば完了
	rigid_body_->NotActive();
	if (animator->GetIsEnd(kAnimName))
	{
		// 強制的に壊す
		CheckEludeSuperAttack::GetInstance().SetIsBreak(TRUE);
		return BehaviorStatus::kComplete;
	}

	return BehaviorStatus::kRunning;
}
