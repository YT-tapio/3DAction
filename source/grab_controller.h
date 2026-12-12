#pragma once

class ConditionTimer;

class GrabController
{
public:

	GrabController();

	~GrabController();

	/// <summary>
	/// 初期化
	/// </summary>
	void Init();

	/// <summary>
	/// 更新処理
	/// </summary>
	void Update();
	
	/// <summary>
	/// 処理をを開始する
	/// </summary>
	void GrabStart();

	const bool GetCanRelease() const;

private:

	void LoadFile();

private:

	std::shared_ptr<ConditionTimer> timer_;	// 時間

	bool is_active_;
	bool can_release_;
};