#pragma once

class IRevivable
{
public:

	virtual ~IRevivable() = default;

	virtual void Revive() = 0;

	virtual const bool GetIsAlive() const { return FALSE; }

};