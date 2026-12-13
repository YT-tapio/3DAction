#pragma once
#include"object_3D.h"

class RigidBody;

class SubStage : public Object3D
{
public:

	SubStage();

	~SubStage() override;

	void Init() override;

	void Update() override;

	void Draw() override;

	void Debug() override;

private:

	std::shared_ptr<RigidBody> rigid_body_;

};