#include"DxLib.h"
#include"check_elude_super_attack.h"

void CheckEludeSuperAttack::Init()
{
	is_break_ = FALSE;
	is_create_ = FALSE;
}

void CheckEludeSuperAttack::SetIsCreate(bool is_create)
{
	is_create_ = is_create;
}

void CheckEludeSuperAttack::SetIsBreak(bool is_break)
{
	is_break_ = is_break;
}

bool CheckEludeSuperAttack::IsCreateSubStage()
{
	return is_create_;
}

bool CheckEludeSuperAttack::IsBreakCrystal()
{
	return is_break_;
}

CheckEludeSuperAttack::CheckEludeSuperAttack()
{
	Init();
}