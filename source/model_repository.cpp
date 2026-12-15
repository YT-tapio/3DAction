#include<string>
#include<unordered_map>
#include"DxLib.h"
#include"model_repository.h"

void ModelRepository::Load()
{
	models_["player_attacker"] = MV1LoadModel("data/model/player/attacker/Lola_B_Styperek.mv1");
	models_["player_healer"] = MV1LoadModel("data/model/player/healer/PeasantGirl2.mv1");
	models_["zako"] = MV1LoadModel("data/model/enemy/zako/Demon_T_Wiezzorek.mv1");
	models_["ball"] = MV1LoadModel("data/model/ball/ball.mv1");
	models_["crystal"] = MV1LoadModel("data/model/crystal/crystal2.mv1");
	//models_["sub_stage"] = MV1LoadModel("data/model/stage/cylinder/sub_stage.mv1");
	for (const auto model : models_)
	{
		if (model.second == -1)
		{
			printfDx("ƒ‚ƒfƒ‹“Ç‚Ýž‚ÝŽ¸”sF%s\n", model.first);
		}
	}
}

const int ModelRepository::GetHandle(const std::string& name) const
{
	auto model = models_.find(name);
	if (model == models_.end()) { return -1; }
	return MV1DuplicateModel(model->second);
}

ModelRepository::ModelRepository()
{

}