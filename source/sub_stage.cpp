#include<memory>
#include<string>
#include<unordered_map>
#include"DxLib.h"
#include"sub_stage.h"
#include"model_repository.h"
#include"vector_assistant.h"
#include"rigid_body.h"
#include"physics.h"
#include"mesh.h"
#include"time.h"
#include"check_elude_super_attack.h"

SubStage::SubStage()
	: Object3D()
{
	handle_ = MV1LoadModel("data/model/stage/sub_stage/sub_stage3.mv1");
	pos_ = VGet(20.f,-17.5f,20.f);
	scale_ = VectorAssistant::VGetSame(0.15f);
	auto collider = std::make_shared<Mesh>(handle_);
	rigid_body_ = std::make_shared<RigidBody>(collider, &pos_, FALSE, TRUE, 1.f, 0.f);
	is_disp_ = FALSE;
}

SubStage::~SubStage()
{

}

void SubStage::Init()
{
	time_->Init();
	rigid_body_->Init(weak_from_this());
	rigid_body_->NotActive();
	rigid_body_->SetTag("sub_stage");
	Physics::GetInstance().AddBody(rigid_body_);
	is_active_ = TRUE;
	is_disp_ = FALSE;
}

void SubStage::Update()
{
	// 壊されたら非アクティブ
	if (CheckEludeSuperAttack::GetInstance().IsBreakCrystal())
	{
		if (is_disp_)
		{
			rigid_body_->NotActive();
			is_disp_ = FALSE;
		}
	}
	
	if (CheckEludeSuperAttack::GetInstance().IsCreateSubStage())
	{
		if (!is_disp_)
		{
			rigid_body_->Active();
			is_disp_ = TRUE;
		}
	}
	time_->Update();
	Setting();
}

void SubStage::Draw()
{
	if (!is_disp_) { return; }
	SetUseLighting(FALSE);
	MV1DrawModel(handle_);
	SetUseLighting(TRUE);
}

void SubStage::Debug()
{

}

std::shared_ptr<RigidBody> SubStage::GetRigidBody()
{
	return rigid_body_;
}

const float SubStage::GetDeltaTime() const
{
	return time_->GetDeltaTime();
}