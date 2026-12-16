#include<memory>
#include<string>
#include<unordered_map>
#include"DxLib.h"
#include"grab_player.h"
#include"animator_base.h"
#include"collider_base.h"
#include"capsule.h"
#include"rigid_body.h"
#include"vector_assistant.h"
#include"FPS.h"
#include"condition_timer.h"
#include"physics.h"
#include<functional>
#include"attack_range_group_interface.h"
#include"grabbable_interface.h"

GrabPlayer::GrabPlayer(std::weak_ptr<AnimatorBase> owner_animator, std::weak_ptr<RigidBody> owner_rigid_body, 
	std::weak_ptr<IAttackRangeGroup> attack_range_group,VECTOR* owner_pos, VECTOR* target_pos, const float& time, const float& speed,bool* owner_on_damage)
	: IBehavior()
	, owner_animator_(owner_animator)
	, owner_rigid_body_(owner_rigid_body)
	, attack_range_group_(attack_range_group)
	, timer_(std::make_unique<ConditionTimer>(time))
	, owner_pos_(owner_pos)
	, target_pos_(target_pos)
	, coll_pos_(VectorAssistant::VGetZero())
	, dir_(VectorAssistant::VGetZero())
	, vel_(VectorAssistant::VGetZero())
	, state_(State::kRoar)
	, speed_(speed)
	, is_grabbing_(FALSE)
	, is_end_(FALSE)
	, owner_on_damage_(owner_on_damage)
{
	// 当たり判定の生成
	auto collider = std::make_shared<Capsule>(5.f, 3.f, VectorAssistant::VGetZero());
	rigid_body_ = std::make_shared<RigidBody>(collider, &coll_pos_, FALSE, TRUE, 0.f, 0.f);
}

GrabPlayer::~GrabPlayer()
{

}

void GrabPlayer::Init()
{
	rigid_body_->Init(weak_from_this());
	rigid_body_->NotActive();
	rigid_body_->SetTag("grab");
	Physics::GetInstance().AddBody(rigid_body_);
	timer_->Init();
	is_end_ = FALSE;
}

void GrabPlayer::Entry()
{
	// アニメーションの再生を依頼
	auto animator = owner_animator_.lock();
	if (animator == nullptr) { return; }
	auto rigid_body = owner_rigid_body_.lock();
	if (rigid_body == nullptr) { return; }
	animator->PlayRequest("grab_roar");
	rigid_body_->ResetVelocity();
	state_ = State::kRoar;
	
	vel_ = VectorAssistant::VGetZero();
	
	// ターゲットの場所に走る
	auto owner_pos = *owner_pos_;
	auto target_pos = *target_pos_;
	dir_ = VectorAssistant::VGetDir(owner_pos, target_pos);
	is_grabbing_ = FALSE;
	is_end_ = FALSE;
	if (auto attack_range_group = attack_range_group_.lock())
	{
		const auto kScale = VGet(7.f, 1.f, 30.f);
		const auto kTime = 2.5f;

		auto end_function = [this]() -> bool
			{
				bool is_end_ui = is_end_;
				if (!is_end_ui) { is_end_ui = is_grabbing_; }
				return is_end_ui;
			};
		attack_range_group->CantAvoidRectangleDrawRequest(owner_pos, kScale, dir_, kTime, end_function);
	}
}

BehaviorStatus GrabPlayer::Update()
{
	auto behavior_status = BehaviorStatus::kFailure;
	while (TRUE)
	{
		switch (state_)
		{
		case State::kRoar:
			behavior_status = RoarUpdate();

			if (behavior_status == BehaviorStatus::kComplete)
			{
				GrabEntry();
			}
			else
			{
				return behavior_status;
			}
			break;

		case State::kGrab:
			behavior_status = GrabUpdate();
			if (behavior_status == BehaviorStatus::kComplete)
			{
				GrabbingEntry();
			}
			else
			{
				return behavior_status;
			}
			break;

		case State::kGrabbing:

			behavior_status = GrabbingUpdate();
			if (*owner_on_damage_ && behavior_status == BehaviorStatus::kComplete)
			{
				OnDamageEntry();
			}
			else
			{
				return behavior_status;
			}
			break;

		case State::kOnDamage:
			behavior_status = OnDamageUpdate();
			return behavior_status;
			break;
		}

	}

	return behavior_status;
}

void GrabPlayer::Exit()
{
	if (auto animator = owner_animator_.lock())
	{
		animator->Cancel();
	}
	rigid_body_->NotActive();
	timer_->Stop();
	vel_ = VectorAssistant::VGetZero();
}

void GrabPlayer::Debug()
{
	rigid_body_->Debug();
}

void GrabPlayer::OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object)
{
	if (object->GetRigidBody() == nullptr) { return; }
	auto other_tag = object->GetRigidBody()->GetTag();
	// 相手がplayerのときのみ
	if (other_tag == "player")
	{
		// 敵を受け取る
		is_grabbing_ = TRUE;
		// 取得しておく
		rigid_body_->NotActive();
		auto player = std::dynamic_pointer_cast<IGrabbable>(object);
		player_ = player;
	}
}

std::shared_ptr<RigidBody> GrabPlayer::GetRigidBody()
{
	return rigid_body_;
}

BehaviorStatus GrabPlayer::RoarUpdate()
{
	if (auto animator = owner_animator_.lock())
	{
		if (animator->GetIsEnd("grab_roar"))
		{
			return BehaviorStatus::kComplete;
		}
	}
	return BehaviorStatus::kRunning;
}

void GrabPlayer::GrabEntry()
{
	auto animator = owner_animator_.lock();
	if (animator == nullptr) { return; }
	auto rigid_body = owner_rigid_body_.lock();
	if (rigid_body == nullptr) { return; }
	state_ = State::kGrab;
	animator->PlayRequest("grab_run");
	vel_ = VectorAssistant::VGetZero();

	timer_->ReStart();
	UpdateCollPos();
	rigid_body_->Active();
}

BehaviorStatus GrabPlayer::GrabUpdate()
{
	auto animator = owner_animator_.lock();
	if (animator == nullptr) { return BehaviorStatus::kFailure; }
	auto rigid_body = owner_rigid_body_.lock();
	if (rigid_body == nullptr) { return BehaviorStatus::kFailure; }
	timer_->Update();
	const float speed = speed_ * FPS::GetInstance().GetDeltaTime() * FPS::GetInstance().GetTargetFPS();
	vel_ = VScale(dir_, speed);
	UpdateCollPos();
	// 速度を与える
	rigid_body->SetTargetVelocity(vel_);

	if (timer_->GetIsEnd()) 
	{ 
		is_end_ = TRUE;
	}
	if (is_end_)
	{
		rigid_body_->NotActive();
		return BehaviorStatus::kFailure;
	}
	// 終了条件複数のためこの形
	if (is_grabbing_)
	{
		rigid_body_->NotActive();
		return BehaviorStatus::kComplete;
	}

	return BehaviorStatus::kRunning;
}

void GrabPlayer::GrabbingEntry()
{
	rigid_body_->NotActive();
	state_ = State::kGrabbing;
	if (auto animator = owner_animator_.lock())
	{
		animator->PlayRequest("roar_attack");
	}
}

BehaviorStatus GrabPlayer::GrabbingUpdate()
{
	// 掴んだ対象から受け取る
	auto player = player_.lock();
	if (player == nullptr) { return BehaviorStatus::kFailure; }
	bool release_player = FALSE;
	// プレイヤーから放してくれという通知が飛んできているかを確認
	auto request = player->GrabReleaseRequest();
	if (request)
	{
		release_player = TRUE;
	}
	else
	{
		// 通知を飛ばしていない
		release_player = *owner_on_damage_;
	}

	if (release_player)
	{
		player->GrabRelease();
		// アニメーションのキャンセルを行う
		if (auto animator = owner_animator_.lock())
		{
			animator->Cancel();
		}

		return BehaviorStatus::kComplete;
	}

	return BehaviorStatus::kRunning;
}

void GrabPlayer::OnDamageEntry()
{
	state_ = State::kOnDamage;
	if (auto animator = owner_animator_.lock())
	{
		animator->PlayRequest("critical_hit");
	}
}

BehaviorStatus GrabPlayer::OnDamageUpdate()
{
	if (auto animator = owner_animator_.lock())
	{
		if (animator->GetIsEnd("critical_hit"))
		{
			return BehaviorStatus::kComplete;
		}
	}
	return BehaviorStatus::kRunning;
}

void GrabPlayer::UpdateCollPos()
{
	// 向いている方向に当たり判定を配置
	auto owner_pos = *owner_pos_;
	auto offset_dist = VScale(dir_, 10.f);
	coll_pos_ = VAdd(owner_pos, offset_dist);
}

