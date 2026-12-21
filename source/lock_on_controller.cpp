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
	if (objects_.size() == 0) { return; }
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
			Brain::GetInstance().ActiveCamera("lock_on");
			// この瞬間にターゲットを決める
			DecideTarget(can_lock_on_objects);
		}
		else
		{
			Brain::GetInstance().NotActiveCamera("lock_on");
			return;
		}
	}
	if (!is_lock_on_) { return; }
	
	// もし敵が非アクティブになったら誰かをターゲット
	if (!target_object_->CanLockOn())
	{
		DecideTarget(can_lock_on_objects);
	}


	// 情報の更新
	ChangeTarget(can_lock_on_objects);

}

const VECTOR LockOnController::GetCurrentTargetPos() const
{
	auto pos = target_object_->GetLockOnPosition();
	return pos;
}

void LockOnController::DecideTarget(std::vector<ILockOnObject*> objects)
{
	auto id = 0;
	auto camera = camera_.lock();
	if (camera == nullptr) { return; }
	auto camera_pos = camera->GetPos();
	auto camera_dir = camera->dir_;
	auto min_rad = -1.f;
	auto i = 0;
	ILockOnObject* target_object = nullptr;
	for (auto object : objects)
	{
		bool is_decide = FALSE;
		auto object_pos = object->GetLockOnPosition();
		auto camera_to_object_dir = VectorAssistant::VGetFlat(VNorm(VSub(object_pos, *camera_pos)));	// カメラとオブジェクトの
		
		auto rad = VectorAssistant::GetTwoVectorRad(camera_dir, camera_to_object_dir);
		// 何もない
		if (min_rad == -1.f) 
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
	target_object_ = objects[id];
}

void LockOnController::ChangeTarget(std::vector<ILockOnObject*> objects)
{
	// オブジェクトが一つの場合
	if (objects.size() == 1)
	{
		return;
	}

	int id = id_;
	// 左にチェンジ
	bool is_left = TRUE;
	auto camera = camera_.lock();
	if (camera == nullptr) 
	{ 
		return;
	}
	
	// 操作を見る
	if (!InputManager::GetInstance().GetMainPlayerInput()->IsChangeTargetLeft())
	{
		if (InputManager::GetInstance().GetMainPlayerInput()->IsChangeTargetRight())
		{
			is_left = FALSE;
		}
		else
		{
			return;
		}
	}
	//  現在のターゲットから
	// どちらにいるかを確認し近い敵をターゲットする
	auto current_target_pos = VectorAssistant::VGetFlat(target_object_->GetLockOnPosition());
	int i = 0;
	// 近い敵
	auto near_object_dist = 0.f;
	bool is_found = FALSE;	// そこに敵がいるか
	auto camera_pos = camera->GetPos();
	auto camera_dir = camera->dir_;
	for (auto object : objects)
	{
		if (object != target_object_) 
		{
			bool is_hear = FALSE;	// 敵がいるか
			auto pos = VectorAssistant::VGetFlat(object->GetLockOnPosition());

			auto camera_to_other_dir = VNorm(VSub(*camera_pos, pos));

			auto cross = VectorAssistant::VGetCross(camera_dir, camera_to_other_dir);	// 外積で右左を確認

			auto dist = VSize(VSub(current_target_pos, pos));

			if (is_left)
			{
				// 0より上は左
				if (cross.y > 0.f)
				{
					is_hear = TRUE;
				}
			}
			else
			{
				if (cross.y < 0.f)
				{
					is_hear = TRUE;
				}
			}

			if (is_hear)
			{
				if (near_object_dist == 0.f || near_object_dist > dist)
				{
					id = i;
					near_object_dist = dist;
					is_found = TRUE;
				}
			}

		}

		i++;
	}
	if (is_found)
	{
		target_object_ = objects[id];
	}
	
}
