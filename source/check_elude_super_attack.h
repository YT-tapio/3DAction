#pragma once

class CheckEludeSuperAttack
{
public:

	static CheckEludeSuperAttack& GetInstance()
	{
		static CheckEludeSuperAttack instance;
		return instance;
	}

	CheckEludeSuperAttack(const CheckEludeSuperAttack&) = default;
	CheckEludeSuperAttack& operator = (const CheckEludeSuperAttack&) = delete;

	void Init();

	void SetIsCreate(bool is_create);

	void SetIsBreak(bool is_break);

	bool IsCreateSubStage();

	bool IsBreakCrystal();

private:

	CheckEludeSuperAttack();

private:

	bool is_create_;
	bool is_break_;	// 

};