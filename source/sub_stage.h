#pragma once
#include"object_3D.h"
#include"physics_interface.h"

class RigidBody;

class SubStage : public Object3D , public IPhysicsEventReceiver
{
public:

	SubStage();

	~SubStage() override;

	void Init() override;

	void Update() override;

	void Draw() override;

	void Debug() override;

	std::shared_ptr<RigidBody> GetRigidBody() override;

	const float GetDeltaTime() const override;

private:

	std::shared_ptr<RigidBody> rigid_body_;
	bool is_disp_;
};