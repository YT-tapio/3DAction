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

	auto isTargetEnemy = [this,movement_enemy,target_pos,my_pos](EnemyBase* enemy)
		{
			auto is_same = (enemy == movement_enemy);
			auto is_active = enemy->GetIsActive();
			auto is_alive = enemy->GetStatusContainer()->GetIsAlive();
			auto is_near = CheckDist(enemy, my_pos, target_pos);
			return !is_same && is_active && is_alive && is_near;
		};

	auto activate_enemies = linq::from(enemies_)
		.where(isTargetEnemy)
		.to_vector();
	if (activate_enemies.empty()) { return support_dir; }
	auto most_near_dist = VectorAssistant::VGetZero();
	auto is_first = TRUE;
	// 距離が一番近い敵を見る
	for (auto enemy : activate_enemies)
	{
		auto other_pos = enemy->GetPosition();
		auto dist = VSub(other_pos, my_pos);
		
		auto is_near = FALSE;

		if (is_first)
		{
			is_near = TRUE;
			is_first = FALSE;
		}
		else
		{
			if (VSize(dist) < VSize(most_near_dist))
			{
				is_near = TRUE;
			}
		}
		if (is_near)
		{
			most_near_dist = dist;
		}
	}

	auto rad = VectorAssistant::GetTwoVectorRad(support_dir, most_near_dist);

	// 範囲内に敵がいるなら回り込む
	if (rad < (kInRad * 0.5f))
	{
		// 右もしくは左に回り込む
		auto cross = VectorAssistant::VGetCross(support_dir, VNorm(most_near_dist));

		// 回り込む角度(何もしないなら右)
		auto rot_rad = 40.f;
		// 変える
		if (cross.y > 0.f)
		{
			// 左
			rot_rad = -rot_rad;
		}
		support_dir = VectorAssistant::VGetRotRadY(support_dir, rot_rad);
		return support_dir;
	}

	return support_dir;
}

const bool EnemyMovementSupporter::CheckDist(EnemyBase* movement_enemy,const VECTOR& my_pos,const VECTOR& target_pos) const
{
	// ターゲットから自身と、ターゲットからほかの敵の距離を比べ近い場合は追加
	auto enemy_pos = movement_enemy->GetPosition();
	auto me_to_target_dist = VSize(VSub(target_pos, my_pos));
	auto enemy_to_target_dist = VSize(VSub(target_pos, enemy_pos));
	// 自分よりも近い
	if (me_to_target_dist > enemy_to_target_dist)
	{
		// 自分との距離も見る
		auto me_to_enemy_dist = VSize(VSub(enemy_pos, my_pos));
		// 近すぎたら除外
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