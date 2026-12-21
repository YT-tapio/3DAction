#include<functional>
#include"DxLib.h"
#include"enemy_lock_on_camera.h"
#include"FPS.h"
#include"lerp.h"
#include"vector_assistant.h"
#include"enemy_controller_interface.h"
#include"lock_on_controller.h"

LockOnCamera::LockOnCamera(VECTOR* main_camera_pos, VECTOR* main_camera_target_pos, VECTOR* main_player_head_pos, std::weak_ptr<LockOnController> lock_on_controller)
	: VirtualCameraBase(main_camera_pos,main_camera_target_pos,2)
	, lock_on_controller_(lock_on_controller)
	, main_player_head_pos_(main_player_head_pos)
{

}

LockOnCamera::~LockOnCamera()
{

}

void LockOnCamera::Awake()
{

}

void LockOnCamera::Init()
{

}

void LockOnCamera::Update()
{
	if (auto lock_on_controller = lock_on_controller_.lock())
	{
		// 敵の場所へ移動
		GoToTargetPos(lock_on_controller);
		// プレイヤーと敵の直線上のポジションへ移動
		GoToStraightLine(lock_on_controller);
	}
	
}

void LockOnCamera::GoToTargetPos(std::shared_ptr<LockOnController> lock_on_controller)
{
	// 敵の注視点に行くまでのスピード
	float target_pos_move_speed = 0.1f;

	auto main_camera_target_pos = *main_camera_target_pos_;
	auto future_target_pos = Lerp::DampV(main_camera_target_pos, lock_on_controller->GetCurrentTargetPos(), target_pos_move_speed * FPS::GetInstance().GetDeltaTime() * FPS::GetInstance().GetTargetFPS());
	// 注視点までの移動量
	target_vel_ = VSub(future_target_pos, main_camera_target_pos);
}

void LockOnCamera::GoToStraightLine(std::shared_ptr<LockOnController> lock_on_controller)
{
	float pos_move_speed = 0.2f;

	auto main_camera_pos = *main_camera_pos_;
	auto player_to_enemy_dir = VectorAssistant::VGetFlat(VectorAssistant::VGetDir(*main_player_head_pos_,lock_on_controller->GetCurrentTargetPos()));
	auto player_to_enemy_line_pos = VScale(VectorAssistant::VGetReverce(player_to_enemy_dir), 10.f);
	player_to_enemy_line_pos = VAdd(player_to_enemy_line_pos, *main_player_head_pos_);
	VECTOR offset = VGet(0.f, 0.f, 0.f);
	auto future_pos = Lerp::DampV(main_camera_pos, VAdd(player_to_enemy_line_pos, offset), pos_move_speed * FPS::GetInstance().GetDeltaTime() * FPS::GetInstance().GetTargetFPS());
	vel_ = VSub(future_pos, main_camera_pos);
}