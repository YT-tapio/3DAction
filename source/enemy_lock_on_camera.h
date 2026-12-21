#pragma once
#include"virtual_camera_base.h"

class LockOnController;

class LockOnCamera : public VirtualCameraBase
{
public:

	LockOnCamera(VECTOR* main_camera_pos, VECTOR* main_camera_target_pos, VECTOR* main_player_head_pos,std::weak_ptr<LockOnController> lock_on_controller);

	~LockOnCamera() override;

	virtual void Awake();

	virtual void Init();

	virtual void Update();

private:

	/// <summary>
	/// 敵への視点移動
	/// </summary>
	void GoToTargetPos(std::shared_ptr<LockOnController> lock_on_controller);

	/// <summary>
	/// プレイヤーと敵の直線上に移動
	/// </summary>
	void GoToStraightLine(std::shared_ptr<LockOnController> lock_on_controller);

private:

	std::weak_ptr<LockOnController> lock_on_controller_;

	VECTOR* main_player_head_pos_;
};