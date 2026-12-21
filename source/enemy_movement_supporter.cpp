#include<memory>
#include<vector>
#include<string>
#include"DxLib.h"
#include"enemy_movement_supporter.h"
#include"enemy_base.h"
#include"status.h"
#include"status_container.h"
#include"vector_assistant.h"
#include"cpplinq.hpp"

EnemyMovementSupporter::EnemyMovementSupporter()
{

}

EnemyMovementSupporter::~EnemyMovementSupporter()
{
	enemies_.clear();
}

void EnemyMovementSupporter::AddResource(EnemyBase* enemy)
{
	enemies_.emplace_back(enemy);
}

VECTOR EnemyMovementSupporter::SupportMovement(EnemyBase* movement_enemy,const VECTOR& target_pos)
{
	auto my_pos = movement_enemy->GetPosition();
	auto support_dir = VNorm(VSub(target_pos, my_pos));

	auto is_target_enemy = [this,movement_enemy,target_pos,my_pos](EnemyBase* enemy)
		{
			// 自分ではなく、アクティブでHPのある敵かつ近いか
			auto is_same = (enemy == movement_enemy);
			auto is_active = enemy->GetIsActive();
			auto is_alive = enemy->GetStatusContainer()->GetIsAlive();
			auto is_near = CheckDist(enemy, my_pos, target_pos);
			return !is_same && is_active && is_alive && is_near;
		};

	// 対象を取得
	auto activate_enemies = linq::from(enemies_)
		.where(is_target_enemy)
		.to_vector();
	if (activate_enemies.empty()) { return support_dir; }
		
	bool is_found = FALSE;		// 見つけた
	auto left_enemy_num = 0;	// 左にどれほどいるか

	// 敵がどこにいるかを取得する
	for (auto enemy : activate_enemies)
	{
		auto other_pos = enemy->GetPosition();
		auto dist = VSub(other_pos, my_pos);
		auto cross = VectorAssistant::VGetCross(support_dir, VNorm(dist));
		// 0より上なら左
		if (cross.y > 0.f)
		{
			left_enemy_num++;
		}

		if (is_found) { continue; }
		auto rad = VectorAssistant::GetTwoVectorRad(support_dir, dist);
		// 範囲内に敵がいるなら回り込む
		if (rad < (kInRad * 0.5f))
		{
			is_found = TRUE;
		}
	}

	// 敵を見つけたら
	if (is_found)
	{
		// 回り込む角度(何もしないなら右)
		auto rot_rad = 40.f;
		// 左右どちらに多いか(一緒の場合は右に)
		if (left_enemy_num > (activate_enemies.size() * 0.5f))
		{
			rot_rad = -rot_rad;
		}
		// 元の移動方向をrad文ずらす
		support_dir = VectorAssistant::VGetRotRadY(support_dir, rot_rad);
	}

	
	return support_dir;
}

const bool EnemyMovementSupporter::CheckDist(EnemyBase* movement_enemy,const VECTOR& my_pos,const VECTOR& target_pos) const
{
	// ターゲットから自身と、ターゲットからほかの敵の距離を比べ近い場合は追加
	auto enemy_pos = movement_enemy->GetPosition();
	auto me_to_target_dist = VSize(VSub(target_pos, my_pos));
	auto enemy_to_target_dist = VSize(VSub(target_pos, enemy_pos));
	// 自分よりもターゲットに近く、自分との距離もターゲットより近いなら
	if (me_to_target_dist > enemy_to_target_dist)
	{
		// 自分との距離も見る
		auto me_to_enemy_dist = VSize(VSub(enemy_pos, my_pos));
		// 
		if (me_to_enemy_dist < me_to_target_dist) { return TRUE; }
	}
	return FALSE;
}

const void EnemyMovementSupporter::Debug() const
{
	for (auto enemy : enemies_)
	{
		if (!enemy->GetIsActive()) { continue; }
		auto pos = enemy->GetPosition();
		//pos.y += 0.2f;
		auto dir = enemy->GetFrontDir();
		dir.y = 0.f;
		const auto kDist = 125.f;
		auto segment = VScale(dir, kDist);
		auto right = VAdd(pos,VectorAssistant::VGetRotRadY(segment, (kInRad * 0.5f)));
		auto left = VAdd(pos,VectorAssistant::VGetRotRadY(segment, -(kInRad * 0.5f)));
		DrawLine3D(pos, right, GetColor(255, 255, 255));
		DrawLine3D(pos, left, GetColor(255, 255, 255));
	}
}