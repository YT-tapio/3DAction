#pragma once

class ConditionTimer;

class GrabController
{
public:

	GrabController(bool* on_damage);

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

	/// <summary>
	///  話された時の処理
	/// </summary>
	void Release();

	const bool GetCanRelease() const;

	const bool GetIsActive() const;
	
private:

	void LoadFile();

private:

	std::shared_ptr<ConditionTimer> timer_;	// 時間

	bool* owner_on_damage_;
	bool is_active_;
	bool can_release_;
};