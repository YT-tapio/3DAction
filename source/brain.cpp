#include<functional>
#include"DxLib.h"
#include"brain.h"
#include"vector_assistant.h"
#include"tracking_camera.h"
#include"player.h"
#include"sphere_camera.h"
#include"player_group.h"
#include"won_camera.h"
#include"lose_camera.h"
#include"enemy_lock_on_camera.h"
#include"shake.h"
#include"zoom.h"

#include"debug_camera.h"
#include"title_first_camera.h"
#include"title_second_camera.h"
#include"fixed_camera.h"
#include"title_six_camera.h"

#include"title_player_controller.h"

void Brain::Init()
{
	current_camera_ = "nothing";
	before_camera_ = "nothing";
}

void Brain::CreateTitleSceneVirtualCamera(VECTOR* camera_pos, VECTOR* target_pos,std::shared_ptr<TitlePlayerController> player_controller)
{
	auto get_head_pos = [player_controller]() -> VECTOR
		{
			return player_controller->GetHeadPos();
		};

	virtual_cameras_["debug_camera"] = std::make_shared<DebugCamera>(camera_pos,target_pos);
	virtual_cameras_["title_first_camera"] = std::make_shared<TitleFirstCamera>(camera_pos,target_pos,get_head_pos);
	virtual_cameras_["title_second_camera"] = std::make_shared<TitleSecondCamera>(camera_pos, target_pos);
	virtual_cameras_["title_third_camera"] = std::make_shared<FixedCamera>(camera_pos, target_pos, VGet(-10.36f, 2.3f, 7.3f),
		VGet(-22.6f, 0.43f, -1.7f),MoveTransitionMethod::kMoment,3);
	const float kTime = 1.5f;
	virtual_cameras_["title_fourth_camera"] = std::make_shared<FixedCamera>(camera_pos, target_pos, 
		VGet(-27.1f, -1.31f, -31.6f), VGet(-27.5f, -0.7f, -55.2f), 
		MoveTransitionMethod::kTimeLerp,4,kTime);
	
	virtual_cameras_["title_fifth_camera"] = std::make_shared<FixedCamera>(camera_pos, target_pos, 
		VGet(-27.1f, -2.f, -10.1f), VGet(-26.5f, -0.25f, 2.8f), 
		MoveTransitionMethod::kTimeLerp,5, kTime);
	
	virtual_cameras_["title_six_camera"] = std::make_shared<TitleSixCamera>(camera_pos, target_pos);
	for (auto& virtual_camera : virtual_cameras_)
	{
		camera_names_.push_back(virtual_camera.first);
		virtual_camera.second->Awake();
	}

	current_camera_ = "title_first_camera";
	before_camera_ = "title_first_camera";
	virtual_cameras_[current_camera_]->Init();
	virtual_cameras_[current_camera_]->Active();
}

void Brain::CreatePlaySceneVirtualCamera(VECTOR* camera_pos, VECTOR* target_pos,std::shared_ptr<IEnemyController> enemy_controller,std::shared_ptr<LockOnController> lock_on_controller,std::shared_ptr<PlayerGroup> player_group)
{
	auto player_head_pos = player_group->GetCurrentPlayerHeadPos();
	virtual_cameras_[kSphere] = std::make_shared<SphereCamera>(player_head_pos, camera_pos, target_pos);
	
	virtual_cameras_["won"] = std::make_shared<WonCamera>(camera_pos, target_pos, enemy_controller,player_group);
	virtual_cameras_["lose"] = std::make_shared<LoseCamera>(camera_pos, target_pos);
	virtual_cameras_["lock_on"] = std::make_shared<LockOnCamera>(camera_pos,target_pos, player_head_pos,lock_on_controller);
	//virtual_cameras_[kTracking]->Init();
	
	for (auto& virtual_camera : virtual_cameras_)
	{
		camera_names_.push_back(virtual_camera.first);
		virtual_camera.second->Awake();
	}

	current_camera_ = kSphere;
	before_camera_ = kSphere;
	virtual_cameras_[current_camera_]->Init();
	virtual_cameras_[current_camera_]->Active();
}

void Brain::Update()
{
	// カメラの切り替え 
	ChangeCamera();
	//printfDx("カメラ：%s\n", current_camera_.c_str());
	virtual_cameras_[current_camera_]->Update();
	vel_ = virtual_cameras_[current_camera_]->GetVelocity();
	target_vel_ = virtual_cameras_[current_camera_]->GetTargetVelocity();
	if (shake_ != nullptr)
	{
		shake_->Update();
	}
	
	if (zoom_ != nullptr)
	{
		zoom_->Update();
	}
	
	before_camera_ = current_camera_;
}

void Brain::DeleteVirtualCamera()
{
	virtual_cameras_.clear();
	camera_names_.clear();
	//current_camera_ = "nothing";
	//before_camera_ = "nothing";
}

void Brain::ActiveCamera(const std::string& name)
{
	auto camera = virtual_cameras_.find(name);
	if (camera == virtual_cameras_.end()) { return; }
	camera->second->Active();
	// 変更
	//printfDx("name : %s\n", name.c_str());
}

void Brain::NotActiveCamera(const std::string& name)
{
	auto camera = virtual_cameras_.find(name);
	if (camera == virtual_cameras_.end()) { return; }
	camera->second->NotActive();
}

void Brain::ShakeCamera(const float& power,const float& time)
{
	if (power == 0.f || time == 0.f) { return; }
	shake_->Active(power, time);
}

void Brain::ZoomCamera(const float& target_fov, const float& time,const float& active_time)
{
	zoom_->Activate(target_fov, time,active_time);
}

void Brain::CollisionNotActive()
{

}

void Brain::CollisionActive()
{

}

void Brain::SetCurrentFov(const float& current_fov)
{
	if (zoom_ != nullptr)
	{
		zoom_->SetCurrentFov(current_fov);
	}
	
}

const float Brain::GetZoomValue() const
{
	if (zoom_ != nullptr)
	{
		return zoom_->GetZoomValue();
	}
	return 0.f;
}

const std::string Brain::GetCurrentCameraName() const
{
	return current_camera_;
}

const VECTOR Brain::GetVelocity() const
{
	return vel_;
}

const VECTOR Brain::GetOffsetVelocity() const
{
	return shake_->GetShakeVel();
}

const VECTOR Brain::GetTargetVelocity() const
{
	return target_vel_;
}

Brain::Brain()
	: vel_(VectorAssistant::VGetZero())
	, target_vel_(VectorAssistant::VGetZero())
	, can_hit_(TRUE)
	, shake_(std::make_shared<Shake>())
	, zoom_(std::make_shared<Zoom>())
{
	shake_->Init();
	zoom_->Init();
}

void Brain::ChangeCamera()
{
	// バーチャルカメラの切り替え
	
	// 現在のカメラのアクティブ状態を取得
	bool is_active = virtual_cameras_[current_camera_]->GetIsActive();

	auto current_camera_priority = virtual_cameras_[current_camera_]->GetPriority();

	// 現在のカメラよりも優先度が高いかを確認
	std::string change_camera_name = "nothing";
	auto max_priority = -1;
	auto is_change = FALSE;
	for (auto camera : virtual_cameras_)
	{
		if (!camera.second->GetIsActive()) { continue; }
		auto priority = camera.second->GetPriority();

		if (max_priority == -1 || max_priority < priority)
		{
			max_priority = priority;
			change_camera_name = camera.first;
		}
	}

	if (is_active)
	{
		if (current_camera_priority < max_priority)
		{
			is_change = TRUE;
		}
	}
	else
	{
		is_change = TRUE;
	}
	
	if (is_change)
	{
		current_camera_ = change_camera_name;
		virtual_cameras_[current_camera_]->Init();
	}

}