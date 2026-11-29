#include<memory>
#include<vector>
#include"time_manager.h"
#include"time.h"

void TimeManager::AddResource(Time* time)
{
	times_.emplace_back(time);
}

void TimeManager::SetAllScale(const float& scale, const float& stop_time, const TimeTransitionMethod& transition_method)
{
	for (auto time : times_)
	{
		time->SetTimeScale(scale, stop_time, transition_method);
	}
}

void TimeManager::DeleteResource()
{
	times_.clear();
}

TimeManager::TimeManager()
{

}