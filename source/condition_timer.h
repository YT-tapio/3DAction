#pragma once
#include<memory>
class Time;

class ConditionTimer
{
public:

	ConditionTimer(float max_time);

	virtual ~ConditionTimer();

	/// <summary>
	/// 初期化
	/// </summary>
	virtual void Init();

	/// <summary>
	/// タイマー更新
	/// </summary>
	virtual void Update();

	/// <summary>
	/// stopさせる
	/// </summary>
	void Stop();

	/// <summary>
	/// 今の時間から始める
	/// </summary>
	void Start();

	/// <summary>
	/// 初めから
	/// </summary>
	void ReStart();

	/// <summary>
	/// 初期状態に戻す
	/// </summary>
	void ReSet();

	/// <summary>
	/// タイマーをmaxにする
	/// </summary>
	void Max();

	/// <summary>
	/// タイムマネージャーに登録する
	/// </summary>
	void RegistrationTimeManager();

	/// <summary>
	/// 
	/// </summary>
	/// <returns></returns>
	const float GetMaxTime() const;

	/// <summary>
	/// 
	/// </summary>
	/// <returns></returns>
	const float GetRatio() const;

	/// <summary>
	/// is_stop_を返す
	/// </summary>
	/// <returns>タイマーストップを返す</returns>
	const bool GetIsStop() const;

	/// <summary>
	/// is_endを返す
	/// </summary>
	/// <returns>タイマーがマックスまで達しているか</returns>
	const bool GetIsEnd() const;

	/// <summary>
	/// このフレーム内で終了しているかを判断
	/// </summary>
	/// <returns></returns>
	const bool GetIsEndCurrentFrame() const;

protected:

	std::shared_ptr<Time> time_;

	float max_time_;
	float current_time_;

	bool is_stop_;
	bool is_end_;
	bool is_end_current_frame_;

private:

};