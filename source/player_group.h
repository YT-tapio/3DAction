#pragma once
#include"skill_type.h"
#include"player_group_interface.h"

class Player;
class IPlayerUIGroup;
class IPlayerUIController;
class PlayerSkillUIGroup;
class EnemyBase;
class IPlayerObserver;
class IShadowCreater;
class IPopupUIGroup;
class IEnemyController;
class AttackTargetRepository;

class PlayerGroup : public IPlayerGroup
{
public:

	PlayerGroup();

	~PlayerGroup();
	
	void AddPlayerObserver(IPlayerObserver* observer);

	void Awake(VECTOR* camera_dir, std::shared_ptr<IPlayerUIController> player_ui_controller,std::shared_ptr<IEnemyController> enemy_controller,
		std::shared_ptr<IShadowCreater> shadow_creater,std::shared_ptr<IPopupUIGroup> damage_ui_group, std::shared_ptr<AttackTargetRepository> attack_target_repository);

	void Init();

	void Update();

	void End();

	void LateUpdate();

	void Stop();

	void Draw();

	void Debug();

	VECTOR GetCurrentPlayerPos();

	VECTOR* GetCurrentPlayerHeadPos() override;

	VECTOR* GetCurrentPlayerFrontDir() override;

	VECTOR GetPlayerPos(const std::string& name) override;

	/// <summary>
	/// à¯êîÇ…àÍî‘ãﬂÇ¢playerÇÃà íuÇï‘Ç∑
	/// </summary>
	/// <param name="pos">objectÇÃpos</param>
	/// <returns></returns>
	VECTOR MostNearPlayerPos(const VECTOR& pos) override;

	std::string MostNearPlayerName(const VECTOR& pos) override;

	/// <summary>
	/// åªç›ÇÃSkillIDÇéÊìæ
	/// </summary>
	/// <param name="type"></param>
	/// <returns></returns>
	const int GetCurrentPlayerSkillID(SkillType type) const;

	/// <summary>
	/// 
	/// </summary>
	/// <param name="type"></param>
	/// <returns></returns>
	const float GetCurrentPlayerSkillCoolTime(SkillType type) const;

	/// <summary>
	/// 
	/// </summary>
	/// <param name="type"></param>
	/// <returns></returns>
	const bool GetCurrentPlayerSkillCanUse(SkillType type) const;

private:

	void CheckCurrentPlayerInfo();

	bool CheckDeathPlayer(std::shared_ptr<Player> player);

private:

	std::vector<std::shared_ptr<Player>> players_;
	std::vector<IPlayerObserver*> player_observers_;

	VECTOR current_player_head_pos_;
	VECTOR current_player_front_dir_;
	VECTOR* camera_dir_;

	int current_player_skill_id_;
	float current_player_skill_cool_time_;
	bool current_player_skill_can_use_;
	bool is_death_all_player_;
	bool can_revive_;
};