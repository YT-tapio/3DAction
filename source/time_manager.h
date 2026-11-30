#pragma once
#include<vector>
#include"time_transition_method.h"
class Time;

class TimeManager
{
public:

	static TimeManager& GetInstance()
	{
		static TimeManager instance;
		return instance;
	}

	TimeManager(const TimeManager&) = delete;
	TimeManager& operator = (const TimeManager&) = delete;

	void AddResource(Time* time);

	void SetAllScale(const float& scale,const float& stop_time,const TimeTransitionMethod& transition_method);

	void DeleteResource();

private:

	TimeManager();

private:

	std::vector<Time*> times_;

};