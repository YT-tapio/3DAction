#pragma once
#include"time_transition_method.h"

class VariableTimer;

class Time
{
public:

	Time();

	~Time();

	void Init();

	void Update();

	void SetTimeScale(const float& time_scale, const float& time,TimeTransitionMethod method = TimeTransitionMethod::kMoment);

	void SetIsActive(const bool& is_active);

	void Debug();

	const float GetDeltaTime() const;

	const float GetTimeScale() const;

	const float GetFPSRate() const;

private:

	TimeTransitionMethod transition_method_;

	// デルタタイム
	float base_delta_time_;
	float delta_time_;

	// タイムスケールが変化する際のタイマー
	float change_max_time_;
	float current_timer_;


	float target_time_scale_;
	float time_scale_;

	bool is_active_;
	bool change_scale_;

};