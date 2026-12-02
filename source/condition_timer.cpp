#include<math.h>
#include"DxLib.h"
#include"condition_timer.h"
#include"FPS.h"
#include"time.h"
#include"time_manager.h"

ConditionTimer::ConditionTimer(float max_time)
	: is_stop_(FALSE)
	, is_end_(FALSE)
	, is_end_current_frame_(FALSE)
	, max_time_(max_time)
	, current_time_(0.f)
{
	//time_ = nullptr;
	time_ = std::make_shared<Time>();
}

ConditionTimer::~ConditionTimer()
{

}

void ConditionTimer::Init()
{
	current_time_ = 0.f;
	is_stop_ = TRUE;
	is_end_ = FALSE;
	
	if (time_ != nullptr)
	{
		time_->Init();
		time_->SetIsActive(TRUE);
	}
}

void ConditionTimer::Update()
{
	if (time_ != nullptr)
	{
		time_->Update();
	}
	is_end_current_frame_ = FALSE;
	if (is_stop_)	{ return; }
	if (is_end_)	{ return; }
	if (time_ != nullptr)
	{
		current_time_ += time_->GetDeltaTime();
	}
	else
	{
		current_time_ += FPS::GetInstance().GetDeltaTime();
	}
	
	if (current_time_ > max_time_)
	{ 
		current_time_ = max_time_; 
		is_end_ = TRUE;
		is_end_current_frame_ = TRUE;
	}
}

void ConditionTimer::Stop()
{
	time_->SetIsActive(FALSE);
	is_stop_ = TRUE;
}

void ConditionTimer::Start()
{
	time_->SetIsActive(TRUE);
	is_stop_ = FALSE;
	is_end_  = FALSE;
}

void ConditionTimer::ReStart()
{
	time_->SetIsActive(TRUE);
	is_stop_ = FALSE;
	is_end_  = FALSE;
	is_end_current_frame_ = FALSE;
	current_time_	 = 0.f;
}

void ConditionTimer::ReSet()
{
	time_->SetIsActive(FALSE);
	is_stop_ = TRUE;
	is_end_ = FALSE;
	current_time_ = 0.f;
}

void ConditionTimer::Max()
{
	current_time_ = max_time_;
	is_end_ = TRUE;
}

void ConditionTimer::RegistrationTimeManager()
{
	TimeManager::GetInstance().AddResource(time_.get());
}

const float ConditionTimer::GetMaxTime() const
{
	return max_time_;
}

const float ConditionTimer::GetRatio() const
{
	return current_time_ / max_time_;
}

const bool ConditionTimer::GetIsStop() const
{
	return is_stop_;
}

const bool ConditionTimer::GetIsEnd() const
{
	return is_end_;
}

const bool ConditionTimer::GetIsEndCurrentFrame() const
{
	return is_end_current_frame_;
}

