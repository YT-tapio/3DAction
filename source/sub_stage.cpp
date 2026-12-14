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

SubStage::SubStage()
	: Object3D()
{
	handle_ = MV1LoadModel("data/model/stage/sub_stage/sub_stage.mv1");
	pos_ = VGet(0.f,-15.f,0.f);
	scale_ = VectorAssistant::VGetSame(0.2f);
	auto collider = std::make_shared<Mesh>(handle_);
	rigid_body_ = std::make_shared<RigidBody>(collider, &pos_, FALSE, TRUE, 1.f, 0.f);
}

SubStage::~SubStage()
{

}

void SubStage::Init()
{
	time_->Init();
	//rigid_body_->Init(weak_from_this());
	//Physics::GetInstance().AddBody(rigid_body_);
}

void SubStage::Update()
{
	time_->Update();
	Setting();
}

void SubStage::Draw()
{
	SetUseLighting(FALSE);
	//MV1DrawModel(handle_);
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