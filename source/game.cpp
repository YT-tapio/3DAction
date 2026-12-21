#include<iostream>
#include<memory>
#include<unordered_map>
#include<functional>
#include<vector>
#include<string>
#include"DxLib.h"
#include"game.h"
#include"camera.h"
#include"object_base.h"
#include"player.h"
#include"stage.h"
#include"Debug.h"
#include"physics.h"
#include"object_setter.h"
#include"collision.h"
#include"input_manager.h"
#include"brain.h"
#include"enemy_base.h"
#include"minion_base.h"
#include"boss_base.h"
#include"effect_base.h"
#include"effect_manager.h"
#include"effect_id.h"
#include"effect_end_state.h"
#include"player_group.h"
#include"random.h"
#include"skydome.h"
#include"collision_mesh_obj.h"
#include"player_ui_controller.h"
#include"enemy_ui_group.h"
#include"attack_range_group.h"
#include"shadow_map.h"
#include"stat_modifire.h"
#include"stat_modifires.h"
#include"popup_ui_group.h"
#include"stat_modifire_ui_data.h"
#include"player_skill_ui_group.h"
#include"scene_manager.h"
#include"input_base.h"
#include"sound_manager.h"
#include"game_start_timer.h"
#include"fade.h"
#include"won_ui.h"
#include"lose_ui.h"
#include"game_to_next_scene.h"
#include"shadow_circle_controller.h"
#include"popup_ui_group_interface.h"
#include"enemy_group.h"
#include"enemy_controller.h"
#include"input_control_ui.h"
#include"attack_target_repository.h"
#include"time_manager.h"
#include"sub_stage.h"
#include"check_elude_super_attack.h"
#include"lock_on_controller.h"

Game::Game()
	: SceneBase()
{
	attack_range_group_ = std::make_shared<AttackRangeGroup>();
	damage_ui_group_ = std::make_shared<PopupUIGroup>();
	damage_ui_group_->Awake();
	enemy_ui_group_ = std::make_shared<EnemyUIGroup>();
	shadow_circle_controller_ = std::make_shared<ShadowCircleController>();
	attack_target_repository_ = std::make_shared<AttackTargetRepository>();
	InputManager::GetInstance().CreateAIInput(attack_target_repository_);
	InputManager::GetInstance().Init();
	game_start_ = FALSE;
	camera_ = std::make_shared<Camera>(VGet(0.f, 0.f, 0.f), VGet(0.f, 0.f, 15.f),TRUE);
	lock_on_controller_ = std::make_shared<LockOnController>(camera_);
	shadow_map_ = std::make_shared<ShadowMap>();
	objects_.push_back(std::make_shared<Stage>());
	objects_.push_back(std::make_shared<SubStage>());
	player_group_ = std::make_shared<PlayerGroup>();
	InputManager::GetInstance().SetPlayerGroup(player_group_);
	enemy_controller_ = std::make_shared<EnemyController>(&game_start_, shadow_circle_controller_, enemy_ui_group_,
		damage_ui_group_, player_group_, attack_range_group_, attack_target_repository_,lock_on_controller_);
	input_control_ui_ = std::make_shared<InputControlUI>();
	input_control_ui_->Awake();
	won_ui_ = std::make_shared<WonUI>();
	lose_ui_ = std::make_shared<LoseUI>();
	game_to_next_scene_ = std::make_shared<GameToNextScene>();
	
	enemy_controller_->AddBossObserver(won_ui_.get());
	enemy_controller_->AddBossObserver(game_to_next_scene_.get());

	
	player_ui_controller_ = std::make_shared<PlayerUIController>();

	player_group_->Awake(&camera_->dir_, player_ui_controller_, enemy_controller_, shadow_circle_controller_, damage_ui_group_,attack_target_repository_);

	no_shadow_objects_.push_back(std::make_shared<SkyDome>());
	
	game_start_timer_ = std::make_shared<GameStartTimer>(&game_start_);
	
	player_group_->AddPlayerObserver(won_ui_.get());
	player_group_->AddPlayerObserver(lose_ui_.get());
	player_group_->AddPlayerObserver(game_to_next_scene_.get());
	
	//Init();
	is_finished_fade_ = FALSE;
	SoundManager::GetInstance().Play2DSound("game_bgm");
	Fade::GetInstance().StartFadeOut(3.f);
	CheckEludeSuperAttack::GetInstance().Init();
}

Game::~Game()
{
	std::cout << "Game" << std::endl;
	ObjectSetter::GetInstance().DeleteResource();
	InputManager::GetInstance().DeleteAIInput();
	InputManager::GetInstance().DeleteResource();
	objects_.clear();
	no_shadow_objects_.clear();
	Physics::GetInstance().End();
	SoundManager::GetInstance().AllStop();
	Brain::GetInstance().DeleteVirtualCamera();
	TimeManager::GetInstance().DeleteResource();
}

void Game::Init()
{
	attack_range_group_->Init();
	Physics::GetInstance().Init();
	EffectManager::GetInstance().Init();
	player_group_->Init();
	enemy_controller_->Init();
	won_ui_->Init();
	for (auto& obj : objects_)
	{
		obj->Init();
	}

	for (auto obj : no_shadow_objects_)
	{
		obj->Init();
	}

	player_ui_controller_ ->Init();
	//Brain::GetInstance().Init();
	Brain::GetInstance().CreatePlaySceneVirtualCamera(camera_->GetPos(), camera_->GetTargetPos(), enemy_controller_,lock_on_controller_,player_group_);
	damage_ui_group_->Init();
	input_control_ui_->Init();
	camera_->Init();
	shadow_map_->Init();
	game_start_timer_->Init();
}

void Game::Update()
{
	if (Fade::GetInstance().IsFinished())
	{
		is_finished_fade_ = TRUE;
	}

	if (is_finished_fade_)
	{
		game_start_timer_->Update();
	}

	if (game_to_next_scene_->Update()) { return; }

	if (InputManager::GetInstance().GetMainPlayerInput()->GoResult())
	{
		if (SceneManager::GetInstance().LoadScene("title")) { return; }
	}
	
	player_group_->Update();
	enemy_controller_->Update();
	//enemy_group_->Update();
	for (auto& obj : objects_)
	{
		if (!obj->GetIsActive()) { continue; }
		obj->Update();
	}
	for (auto obj : no_shadow_objects_)
	{
		obj->Update();
	}
	lock_on_controller_->Update();
	Brain::GetInstance().Update();
	camera_->Update();

	Physics::GetInstance().Update();
	ObjectSetter::GetInstance().Update();

	player_group_->LateUpdate();
	for (auto& obj : objects_)
	{
		if (!obj->GetIsActive()) { continue; }
		obj->LateUpdate();
	}

	for (auto obj : no_shadow_objects_)
	{
		obj->LateUpdate();
	}

	player_ui_controller_->Update();
	won_ui_->Update();
	lose_ui_->Update();
	enemy_ui_group_->Update();
	damage_ui_group_->Update();
	input_control_ui_->Update();
	EffectManager::GetInstance().Update();
	attack_range_group_->Update();
	shadow_circle_controller_->Update();
}

void Game::Draw()
{
	if (TRUE)
	{
		player_group_->Draw();
		//enemy_group_->Draw();
		enemy_controller_->Draw();
		for (const auto& obj : objects_)
		{
			obj->Draw();
		}
		shadow_circle_controller_->Draw();
		Physics::GetInstance().Debug();
	}
	else
	{
		// 影

		shadow_map_->UpDrawShadowObject();
		player_group_->Draw();
		for (const auto& obj : objects_)
		{
			obj->Draw();
		}
		// DrawTriangle3D(VGet(5.f, -3.f, 5.f), VGet(50.f, -15.f, 5.f), VGet(5.f, -3.f, 50.f), GetColor(255, 255, 255), TRUE);
		shadow_map_->DownDrawShadowObject();

		shadow_map_->UpDrawnShadowObject();
		player_group_->Update();
		for (const auto& obj : objects_)
		{
			obj->Draw();
		}
		// DrawTriangle3D(VGet(5.f, -3.f, 5.f), VGet(50.f, -15.f, 5.f), VGet(5.f, -3.f, 50.f), GetColor(255, 255, 255), TRUE);
		shadow_map_->DownDrawnShadowObject();
	}
	
	attack_range_group_->Draw();

	// DrawSphere3D(VGet(-500.0f, -100.0f, -500.0f), 10, 10, GetColor(255, 255, 255), GetColor(255, 255, 255), TRUE);
	// DrawSphere3D(VGet(500.0f, 50.0f, 500.0f), 10, 10, GetColor(255, 255, 255), GetColor(255, 255, 255), TRUE);

	for (auto obj : no_shadow_objects_)
	{
		obj->Draw();
	}
	EffectManager::GetInstance().Draw();
	
	player_ui_controller_->Draw();
	game_start_timer_->Draw();
	enemy_ui_group_->Draw();
	damage_ui_group_->Draw();
	won_ui_->Draw();
	lose_ui_->Draw();
	input_control_ui_->Draw();

	if (Debug::GetInstance().GetIsDisp())
	{
		camera_->Debug();
		player_group_->Debug();
		enemy_controller_->Debug();
		for (auto& obj : objects_)
		{
			obj->Debug();
		}
		
	}
	// DrawString(1200, 860, "十字 右ボタン、Enterを押してリザルトへ", GetColor(0, 0, 0));
}

const std::string Game::GetName() const
{
	return "game";
}