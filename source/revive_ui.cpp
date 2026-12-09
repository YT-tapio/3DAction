#include<memory>
#include<string>
#include<functional>
#include"DxLib.h"
#include"revive_ui.h"
#include"load_csv_file.h"
#include"draw_2d.h"
#include"condition_timer.h"
#include<unordered_map>
#include"image_repository.h"
#include"font_data.h"

ReviveUI::ReviveUI(ConditionTimer* timer, std::function<int()>get_owner_hp)
	: owner_revive_timer_(timer)
	, center_pos_(VGet(0,0,0))
	, font_name_("")
	, background_name_("")
	, get_owner_hp_(get_owner_hp)
	, current_time_(0)
	, body_color_(-1)
	, edge_color_(-1)
{
	LoadFile();
}

ReviveUI::~ReviveUI()
{

}

void ReviveUI::Init()
{

}

void ReviveUI::Update()
{
	if (owner_revive_timer_ == nullptr) { return; }
	// タイマーの目指している時間を受け取る
	float max_time = owner_revive_timer_->GetMaxTime();
	current_time_ = static_cast<int>(max_time - (max_time * owner_revive_timer_->GetRatio()));
}

void ReviveUI::Draw()
{
	// 生きているときは描画されない
	if (get_owner_hp_ == nullptr) { return; }
	if (get_owner_hp_() != 0) { return; }
	// 背景
	Draw2D::RotaGraph(center_pos_, 0.35f, 0.f, ImageRepository::GetInstance().GetHandle(background_name_), TRUE);
	// 文字列を描画
	auto up_pos = VAdd(center_pos_, VGet(-50, -35, 0));
	Draw2D::StringToHandle(up_pos, "ふっかつまで", body_color_, FontData::GetInstance().GetHandle(font_name_),edge_color_);
	auto under_pos = VAdd(center_pos_, VGet(-33, -8, 0));
	Draw2D::ExtendFormatStringToHandleEdge(under_pos, 3.f, 3.f, "%d", body_color_, edge_color_, FontData::GetInstance().GetHandle(font_name_), current_time_);
	auto offset_pos = VAdd(under_pos, VGet(70, 23, 0));
	Draw2D::StringToHandle(offset_pos, "秒", body_color_, FontData::GetInstance().GetHandle(font_name_), edge_color_);
}

void ReviveUI::LoadFile()
{
	const std::string kFilePath = "data/csv/ui/player/revive/revive_ui_data.csv";
	const int kPassRow = 2;
	auto data = LoadCSVFile::GetInstance().GetData(kFilePath, kPassRow);

	int index = 0;

	background_name_ = data.string_datas[index];
	index++;
	font_name_ = data.string_datas[index];
	index++;
	// ポジション
	center_pos_.x = stof(data.string_datas[index]);
	index++;
	center_pos_.y = stof(data.string_datas[index]);
	index++;

	// 本体の色
	int body_red = std::stoi(data.string_datas[index]);
	index++;
	int body_green = std::stoi(data.string_datas[index]);
	index++;
	int body_blue = std::stoi(data.string_datas[index]);
	index++;
	body_color_ = GetColor(body_red, body_green, body_blue);

	// 本体の色
	int edge_red = std::stoi(data.string_datas[index]);
	index++;
	int edge_green = std::stoi(data.string_datas[index]);
	index++;
	int edge_blue = std::stoi(data.string_datas[index]);
	index++;
	edge_color_ = GetColor(edge_red, edge_green, edge_blue);

}