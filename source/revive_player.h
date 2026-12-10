#pragma once

class IRevivable;
class ConditionTimer;

class RevivePlayer
{
public:

	RevivePlayer(IRevivable* owner,bool* can_revive);

	~RevivePlayer();

	void Init();

	void Update();

	/// <summary>
	/// 
	/// </summary>
	const bool TimerGetIsEnd() const;

	ConditionTimer* GetReviveTimer() const;

private:

	void LoadFile();

private:

	IRevivable* owner_;
	std::shared_ptr<ConditionTimer> timer_;

	bool* can_revive_;
	bool is_start_;
};