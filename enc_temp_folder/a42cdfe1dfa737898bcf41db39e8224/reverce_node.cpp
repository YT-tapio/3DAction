#include<memory>
#include"reverce_node.h"
#include"behavior_status.h"

ReverceNode::ReverceNode(std::shared_ptr<NodeBase> node)
	: node_(node)
{

}

ReverceNode::~ReverceNode()
{

}

void ReverceNode::Init()
{
	node_->Init();
}

void ReverceNode::Entry()
{
	node_->Entry();
}

BehaviorStatus ReverceNode::Update()
{
	status_ = node_->Update();
	
	switch (status_)
	{
	case BehaviorStatus::kComplete:
		status_ = BehaviorStatus::kFailure;
		break;

	case BehaviorStatus::kFailure:
		status_ = BehaviorStatus::kComplete;
		break;
	}

	return status_;
}

void ReverceNode::Exit()
{
	node_->Exit();
}