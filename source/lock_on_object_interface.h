#pragma once

class ILockOnObject
{
public:

	virtual ~ILockOnObject() = default;

	virtual const bool CanLockOn() const;

	virtual const VECTOR GetLockOnPosition() const;

};