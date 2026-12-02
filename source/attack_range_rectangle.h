#pragma once
#include"attack_range.h"

class AttackRangeRectangle : public AttackRange
{
public:

	AttackRangeRectangle(const std::string& name);

	~AttackRangeRectangle() override;

	void Update() override;

	void Active(const VECTOR& base_pos, const VECTOR& scale, const VECTOR& dir, const float& time);

	void SetPos(const VECTOR& pos);

	void SetDir(const VECTOR& dir);

private:

	void LoadFile(const std::string& name);

	/// <summary>
	/// dir‚©‚ç‰ñ“]—Ê‚ğŠ„‚èo‚·
	/// </summary>
	/// <param name="dir"></param>
	void RotToDir(const VECTOR& dir);

private:

};