#include<memory>
#include<string>
#include<functional>
#include"DxLib.h"
#include"grab_controller.h"
#include"load_csv_file.h"
#include"condition_timer.h"
#include"input_base.h"

GrabController::GrabController(bool* on_damage)
	: owner_on_damage_(on_damage)
	, is_active_(FALSE)
	, can_release_(FALSE)
{
	LoadFile();
}

GrabController::~GrabController()
{

}

void GrabController::Init()
{
	is_active_ = FALSE;
	can_release_ = FALSE;
	timer_->Init();
}

void GrabController::Update()
{
	if (!is_active_) { return; }
	timer_->Update();
	bool is_end = timer_->GetIsEnd();
	
	if (!is_end)
	{
		is_end = *owner_on_damage_;
	}

	if (is_end)
	{
		// ”²‚¯o‚·‚Ì‚ð‹–‰Â
		can_release_ = TRUE;
		is_active_ = FALSE;
		timer_->Stop();
	}
}

void GrabController::GrabStart()
{
	is_active_ = TRUE;
	can_release_ = FALSE;
	timer_->ReStart();
}

void GrabController::Release()
{
	is_active_ = FALSE;
	can_release_ = FALSE;
	timer_->ReSet();
}

const bool GrabController::GetCanRelease() const
{
	return can_release_;
}

const bool GrabController::GetIsActive() const
{
	return is_active_;
}

void GrabController::LoadFile()
{
	const std::string kFilePath = "data/csv/players/grab/grab_data.csv";
	const int kPassRow = 1;
	auto data = LoadCSVFile::GetInstance().GetData(kFilePath, kPassRow);

	int index = 0;

	float time = std::stof(data.string_datas[index]);
	index++;

	int push_num = std::stoi(data.string_datas[index]);
	index++;

	timer_ = std::make_shared<ConditionTimer>(time);

}