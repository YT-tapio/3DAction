#pragma once
#include"ui_interface.h"

class LockOnUI : public IUIObject
{
public:

	LockOnUI();

	~LockOnUI() override;

	void Init() override;

	void Update() override;

	const void Draw() const override;

private:

	void LoadFile();

private:

	VECTOR pos_;

	int handle_;
	float size_;
	float rot_;

};