#include<memory>
#include"DxLib.h"
#include"revive_player.h"
#include"condition_timer.h"
#include"load_csv_file.h"
#include"revivable_interface.h"

RevivePlayer::RevivePlayer(IRevivable* owner,bool* can_revive)
	: owner_(owner)
	, can_revive_(can_revive)
	, is_start_(FALSE)
{
	LoadFile();
}

RevivePlayer::~RevivePlayer()
{

}

void RevivePlayer::Init()
{
	is_start_ = FALSE;
	timer_->Init();
}

void RevivePlayer::Update()
{
	// ‘h¶‰Â”\‚©
	if (!*can_revive_) { return; }
	bool owner_is_alive = owner_->GetIsAlive();
	// ¶‚«‚Ä‚¢‚é‚©
	if (owner_is_alive) { return; }
	if (!is_start_)
	{
		timer_->ReStart();
		is_start_ = TRUE;
	}
	timer_->Update();
	if (timer_->GetIsEnd())
	{
		owner_->Revive();
		is_start_ = FALSE;
	}
}

ConditionTimer* RevivePlayer::GetReviveTimer() const
{
	return timer_.get();
}

const bool RevivePlayer::TimerGetIsEnd() const
{
	return timer_->GetIsEnd();
}

void RevivePlayer::LoadFile()
{
	const std::string file_path = "data/csv/players/revive/revive_data.csv";
	auto data = LoadCSVFile::GetInstance().GetData(file_path, 1);
	auto time = data.string_datas[0];		// ŽžŠÔ‚ðŽó‚¯Žæ‚é
	timer_ = std::make_shared<ConditionTimer>(stoi(time));
}