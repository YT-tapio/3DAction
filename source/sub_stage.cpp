#include<memory>
#include<string>
#include<unordered_map>
#include"DxLib.h"
#include"sub_stage.h"
#include"model_repository.h"
#include"vector_assistant.h"
#include"rigid_body.h"
#include"physics.h"

SubStage::SubStage()
	: Object3D()
{
	handle_ = ModelRepository::GetInstance().GetHandle("cylinder");
	pos_ = VectorAssistant::VGetZero();
	
}

SubStage::~SubStage()
{

}

void SubStage::Init()
{

}

void SubStage::Update()
{
	Setting();
}

void SubStage::Draw()
{
	MV1DrawModel(handle_);
}

void SubStage::Debug()
{

}