#include<memory>
#include<string>
#include"DxLib.h"
#include"crystal.h"
#include"vector_assistant.h"
#include<unordered_map>
#include"model_repository.h"
#include"collider_base.h"
#include"sphere.h"
#include"capsule.h"
#include"rigid_body.h"
#include"status_container.h"
#include"object_setter.h"
#include"physics.h"
#include"animator_base.h"
#include"hit_red_body.h"
#include"time.h"
#include"check_elude_super_attack.h"
#include"attack_type.h"

Crystal::Crystal(const VECTOR& pos, bool* game_start, std::shared_ptr<IEnemyUIGroup> enemy_ui_group, std::shared_ptr<IPopupUIGroup> damage_ui_group,
	std::shared_ptr<IPlayerGroup> player_group, std::shared_ptr<IAttackRangeGroup> attack_range_group, std::shared_ptr<EnemyMovementSupporter> movement_supporter)
	: EnemyBase(pos,game_start,enemy_ui_group,damage_ui_group,player_group,attack_range_group,movement_supporter)
{
	vel_ = VectorAssistant::VGetZero();
	dir_ = VectorAssistant::VGetZero();
	pos_ = VGet(10.f, -17.3f, 10.f);
	scale_ = VectorAssistant::VGetSame(0.16f);
	handle_ = ModelRepository::GetInstance().GetHandle("crystal");
	// handle_ = -1;
	if (handle_ == -1) { printfDx("ì«Ç›çûÇ›ÉGÉâÅ[\n"); }

	fall_speed_ = 0.f;
	auto radius = 15.f;
	auto vertical = 15.f;
	auto offset = VectorAssistant::VGetZero();
	auto collider = std::make_shared<Capsule>(radius, vertical,offset);
	rigid_body_ = std::make_shared<RigidBody>(collider, &pos_, FALSE, TRUE, 0.f, 0.1f);
	VECTOR hp_pos = VectorAssistant::VGet2D(1000.f, 100.f);
	VECTOR hp_size = VectorAssistant::VGet2D(500.f, 50.f);

	status_container_ = std::make_shared<StatusContainer>("crystal", hp_pos, hp_size);
	hit_red_body_ = std::make_shared<HitRedBody>(handle_);

	ObjectSetter::GetInstance().AddResource(handle_, &pos_, &rot_, &scale_);
	lock_on_offset_dist_ = VGet(0.f, 30.f, 0.f);
}

Crystal::~Crystal()
{

}

void Crystal::Init() 
{
	rigid_body_->Init(weak_from_this());
	rigid_body_->SetTag("enemy");
	rigid_body_->NotActive();
	Physics::GetInstance().AddBody(rigid_body_);
	//animator_->Init();
	hit_red_body_->Init();
	time_->Init();
	is_active_ = FALSE;
	attack_target_info_.is_alive = TRUE;
	on_damage_ = FALSE;
}

void Crystal::Update()
{
	
	if (!is_active_) 
	{ 
		if (CheckEludeSuperAttack::GetInstance().IsCreateSubStage())
		{
			is_active_ = TRUE; 
			rigid_body_->Active();
			status_container_->TakeHeal(status_container_->GetBaseStatus().hp);
			CheckEludeSuperAttack::GetInstance().SetIsBreak(FALSE);	// ê∂ê¨Ç≥ÇÍÇƒÇ¢ÇÈÇÃÇ≈
		}
		else
		{
			return;
		}
	}
	time_->Update();
	hit_red_body_->Update();

}

void Crystal::Draw()
{
	if (!is_active_) { return; }
	MV1DrawModel(handle_);
}

void Crystal::Debug()
{
	rigid_body_->Debug();
}

void Crystal::OnCollisionEnter(std::shared_ptr<IPhysicsEventReceiver> object)
{
	//Ç±Ç±Ç≈
	auto name = object->GetRigidBody()->GetTag();
	if (name == "super_attack")
	{
		// Ç±Ç±Ç≈
		Death();
	}
}

void Crystal::Death()
{
	CheckEludeSuperAttack::GetInstance().SetIsBreak(TRUE);
	CheckEludeSuperAttack::GetInstance().SetIsCreate(FALSE);
	rigid_body_->NotActive();
	if (status_container_->GetCurrentStatus().hp > 0.f)
	{
		auto damage = status_container_->GetBaseStatus().hp + status_container_->GetBaseStatus().physical_def;
		status_container_->TakeDamage(damage, AttackType::kPhysical);
	}
	is_active_ = FALSE;
}