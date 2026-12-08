#pragma once
#include"node_base.h"

class ReverceNode : public NodeBase
{
public:

	ReverceNode(std::shared_ptr<NodeBase> node);

	~ReverceNode() override;

	void Init() override;

	void Entry() override;

	BehaviorStatus Update() override;

	void Exit() override;

private:

	std::shared_ptr<NodeBase> node_;

};