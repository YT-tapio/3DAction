#include<string>
#include<memory>
#include"DxLib.h"
#include"punch.h"
#include"vector_assistant.h"
#include"object_base.h"
#include"physics.h"
#include"rigid_body.h"
#include"capsule.h"
#include"debug.h"
#include"enemy_base.h"
#include"player.h"
#include"animator_base.h"
#include"behavior_status.h"
#include"takable_damage_player_interface.h"
#include"status.h"
#include"status_container.h"
#include"status_holder_interface.h"
#include"attack_type.h"
#include"time.h"
#include"effect_id.h"
#include"effect_manager.h"
#include"sound_manager.h"
#include<functional>
#include"brain.h"
#include<vector>
#include"time_manager.h"
#include"input_base.h"

Punch::Punch(std::weak_ptr<ObjectBase> owner, VECTOR* pos,
	std::string my_anim_name, float min_coll_ratio, float max_coll_ratio, std::shared_ptr<RigidBody> body,float damage_rate)
	: AttackBase(owner, min_coll_ratio, max_coll_ratio,damage_rate)
	, my_anim_name_(my_anim_name)
{
	pos_ = pos;
	rigid_body_ = body;
	frame_ = 0;
}

Punch::~Punch()
{

}

void Punch::Init()
{
	rigid_body_->Init(weak_from_this());
	rigid_body_->SetTag("punch");
	Physics::GetInstance().AddBody(rigid_body_);
	rigid_body_->NotActive();
}

BehaviorStatus Punch::Update()
{
	
	auto owner = std::dynamic_pointer_cast<CharacterBase>(owner_.lock());
	
	if (owner == nullptr) { return BehaviorStatus::kFailure; }
	auto owner_animator = owner->GetAnimator();
	if (owner_animator == nullptr) { return BehaviorStatus::kFailure; }

	//TODO：おわりのタイミングになったらsuccessするように

	float punch_play_time = owner_animator->GetRatio(my_anim_name_);
	// 当たり判定をのactiveをします
	if (punch_play_time > min_coll_ratio_ && punch_play_time < max_coll_ratio_) 
	{ 
		rigid_body_->Active();
	}
	else
	{
		rigid_body_->NotActive();
	}

	return BehaviorStatus::kRunning;
}

void Punch::Exit()
{
	rigid_body_->NotActive();
}

void Punch::Debug()
{
	rigid_body_->Debug();
	DrawString(0, Debug::GetInstance().GetNowLineSize(), "-----AttackCollider----", GetColor(255, 255, 255));
	Debug::GetInstance().Add();
	Debug::GetInstance().DrawVector(*pos_);
}

void Punch::OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object)
{
	auto owner = std::dynamic_pointer_cast<IPhysicsEventReceiver>(owner_.lock());
	if (owner == nullptr) { return; }
	auto owner_tag = owner->GetRigidBody()->GetTag();
	auto object_tag = object->GetRigidBody()->GetTag();
	// タグが同じだと早期リターン
	if (owner_tag == object_tag) { return; }
	
	bool is_critical = FALSE;
	// タグが違う場合は相手にダメージを加える
	// ownerがpalyerだったら
	if (owner_tag == "player")
	{
		// objectがプレイヤーからダメージを受けるインターフェースを継承しているかをチェック
		if (auto takable_player = std::dynamic_pointer_cast<ITakableDamagePlayer>(object))
		{
			auto owner_status_container = std::dynamic_pointer_cast<IStatusHolder>(owner_.lock())->GetStatusContainer();
			auto damage = owner_status_container->GetPhysicalATK(is_critical);
			
			takable_player->OnDamageFromPlayer(damage * damage_rate_, AttackType::kPhysical, is_critical);
			// ヒットストップ
			auto player = std::reinterpret_pointer_cast<Player>(owner_.lock());
			if (player->GetInput()->CheckIsPlayer())
			{
				const float kScale = 0.1f;
				const float kTime = 0.2f;
				TimeManager::GetInstance().SetAllScale(kScale, kTime, TimeTransitionMethod::kMoment);
			}
			
			// カメラのシェイク
			const float kShakePower = 0.3f;
			const float kShakeTime = 0.2f;
			Brain::GetInstance().ShakeCamera(kShakePower * damage_rate_,kShakeTime);
			// エフェクトの描画
			EffectManager::GetInstance().Play(EffectID::kPunchHit);
			EffectManager::GetInstance().SetPos(EffectID::kPunchHit, *pos_);
			// パンチの音を発生
			SoundManager::GetInstance().SetPos("punch_hit", *pos_);
			SoundManager::GetInstance().Play3DSound("punch_hit");
			//printfDx("damage:%.2f\n",)
		}
		return;
	}

	// ownerがenemyだったら
	if (owner_tag == "enemy")
	{
		// objectがプレイヤーからダメージを受けるインターフェースを継承しているかをチェック
		if (auto takable_enemy = std::dynamic_pointer_cast<ITakableDamageEnemy>(object))
		{
			auto owner_status_container = std::dynamic_pointer_cast<IStatusHolder>(owner_.lock())->GetStatusContainer();
			auto damage = owner_status_container->GetPhysicalATK(is_critical);

			takable_enemy->OnDamageFromEnemy(damage, AttackType::kPhysical, is_critical);
			// パンチの音を発生
			SoundManager::GetInstance().SetPos("punch_hit", *pos_);
			SoundManager::GetInstance().Play3DSound("punch_hit");
		}
		return;
	}
}

void Punch::OnCollisionStay(std::shared_ptr<IPhysicsEventReceiver> object)
{
	
}

void Punch::OnCollisionExit(std::shared_ptr<IPhysicsEventReceiver> object)
{

}
