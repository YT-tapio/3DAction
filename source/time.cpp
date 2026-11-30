#include<memory>
#include"DxLib.h"
#include"time.h"
#include"FPS.h"
#include"condition_timer.h"
#include"variable_timer.h"
#include"lerp.h"
#include<vector>
#include"time_manager.h"

Time::Time()
	: base_delta_time_(FPS::GetInstance().GetDeltaTime())
	, delta_time_(base_delta_time_)
	, target_time_scale_(1.f)
	, time_scale_(1.f)
	, current_timer_(0.f)
	, change_max_time_(0.f)
	, change_scale_(FALSE)
	, is_active_(FALSE)
{

}

Time::~Time()
{

}

void Time::Init()
{
	auto delta_time = FPS::GetInstance().GetDeltaTime();
	base_delta_time_ = delta_time;
	target_time_scale_ = 1.f;
	time_scale_ = 1.f;
	delta_time_ = base_delta_time_ * time_scale_;
}

void Time::Update()
{
	if (!is_active_) { return; }
	if (change_scale_)
	{
		// 変化方法
		switch (transition_method_)
		{
		case TimeTransitionMethod::kLerp:
			time_scale_ = Lerp::Lerpf(time_scale_, target_time_scale_, 1.f);
			break;

		case TimeTransitionMethod::kDamp:
			time_scale_ = Lerp::Dampf(time_scale_, target_time_scale_, 0.4f);
			break;
		}

		if (time_scale_ == target_time_scale_)
		{
			// タイマーを動かす
 			current_timer_ += FPS::GetInstance().GetDeltaTime();
			// variable_timer_->
			if(change_max_time_ <= current_timer_)
			{
				target_time_scale_ = 1.f;
				if (transition_method_ == TimeTransitionMethod::kMoment) { time_scale_ = target_time_scale_; }
			}

			// baseに戻ったら
			if (time_scale_ == 1.f)
			{
				change_scale_ = FALSE;
			}
		}

		// printfDx("time_scale:%.2f\n", time_scale_);
		// printfDx("target_time_scale:%.2f\n", target_time_scale_);

	}

	base_delta_time_ = FPS::GetInstance().GetDeltaTime();
	delta_time_ = base_delta_time_ * time_scale_;
}

void Time::SetTimeScale(const float& target_time_scale, const float& time,TimeTransitionMethod method)
{
	if (!is_active_) { return; }
	target_time_scale_ = target_time_scale;
	transition_method_ = method;
	if (transition_method_ == TimeTransitionMethod::kMoment) { time_scale_ = target_time_scale_; }
	current_timer_ = 0.f;
	change_max_time_ = time;
	change_scale_ = TRUE;
}

void Time::SetIsActive(const bool& is_active)
{
	is_active_ = is_active;
}

const float Time::GetDeltaTime() const
{
	return delta_time_;
}

const float Time::GetTimeScale() const
{
	return time_scale_;
}

const float Time::GetFPSRate() const
{
	return delta_time_ * FPS::GetInstance().GetTargetFPS();
}
