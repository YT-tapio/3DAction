#include"DxLib.h"
#include"lock_on_object_interface.h"

const bool ILockOnObject::CanLockOn() const
{
	return FALSE;
}

const VECTOR ILockOnObject::GetLockOnPosition() const
{
	return VGet(0, 0, 0);
}