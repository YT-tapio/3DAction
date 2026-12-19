#include<memory>
#include<vector>
#include"DxLib.h"
#include"lock_on_controller.h"
#include"lock_on_object_interface.h"
#include"cpplinq.hpp"
#include<unordered_map>

#include"input_manager.h"
#include"input_base.h"

#include"brain.h"
#include"vector_assistant.h"

#include"camera.h"

LockOnController::LockOnController(std::weak_ptr<Camera> camera)
	: camera_(camera)
	, is_lock_on_(FALSE)
	, id_(-1)
{

}

LockOnController::~LockOnController()
{
	objects_.clear();
}

void LockOnController::AddLockOnObject(ILockOnObject* object)
{
	objects_.emplace_back(object);
}

void LockOnController::Init()
{
	is_lock_on_ = FALSE;
	id_ = -1;
}

void LockOnController::Update()
{

	auto can_lock_object = [](ILockOnObject* object)
		{
			auto can_lock = object->CanLockOn();
			return can_lock;
		};

	// ロックオンできる状態かを確認
	auto can_lock_on_objects = linq::from(objects_)
		.where(can_lock_object)
		.to_vector();
	if (can_lock_on_objects.empty()) { return; }

	// ボタンを押しているかの確認を行う
	if (InputManager::GetInstance().GetMainPlayerInput()->IsLockOn())
	{
		is_lock_on_ = !is_lock_on_;
		if (is_lock_on_)
		{
			// この瞬間にターゲットを決める
			id_ = DecideTarget(can_lock_on_objects);
		}
		else
		{
			return;
		}
	}
	if (!is_lock_on_) { return; }

	// 情報の更新
	id_ = ChangeTarget(can_lock_on_objects);

}

const int LockOnController::DecideTarget(std::vector<ILockOnObject*> objects) const
{
	int id = -1;
	auto camera = camera_.lock();
	if (camera == nullptr) { return  id; }
	auto camera_pos = camera->GetPos();
	auto camera_dir = camera->dir_;
	auto min_rad = -1.f;
	auto i = 0;

	for (auto object : objects)
	{
		bool is_decide = FALSE;
		auto object_pos = object->GetLockOnPosition();
		auto camera_to_object_dir = VectorAssistant::VGetFlat(VNorm(VSub(object_pos, *camera_pos)));	// カメラとオブジェクトの
		
		auto rad = VectorAssistant::GetTwoVectorRad(camera_dir, camera_to_object_dir);
		// 何もない
		if (rad == -1) 
		{ 
			is_decide = TRUE;	
		}
		
		// 小さい時
		if (rad < min_rad)
		{
			is_decide = TRUE;
		}

		if (is_decide)
		{
			min_rad = rad;
			id = i;
		}
		i++;
	}

	return id;
}

const int LockOnController::ChangeTarget(std::vector<ILockOnObject*> objects) const
{
	int id = id_;
	// 左にチェンジ
	bool is_left = TRUE;
	// 操作を見る
	if (!InputManager::GetInstance().GetMainPlayerInput()->IsChangeTargetLeft())
	{
		if (InputManager::GetInstance().GetMainPlayerInput()->IsChangeTargetRight())
		{
			is_left = FALSE;
		}
		else
		{
			return id;
		}
	}
	// どちらにいるかを確認し近い敵をターゲットする

	for (auto object : objects)
	{
		auto pos = object->GetLockOnPosition();


	}

	return id;
}
