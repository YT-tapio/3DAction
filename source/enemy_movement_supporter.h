#pragma once

class EnemyBase;

/// <summary>
/// “G‚ÌˆÚ“®‚ğƒTƒ|[ƒg
/// </summary>
class EnemyMovementSupporter
{
public:

	EnemyMovementSupporter();

	~EnemyMovementSupporter();

	/// <summary>
	/// “o˜^
	/// </summary>
	/// <param name="enemy"></param>
	void AddResource(EnemyBase* enemy);


	/// <summary>
	/// •ÏŠ·
	/// </summary>
	/// <param name="move_dir">ÀÛ‚É“®‚±‚¤‚Æ‚µ‚Ä‚¢‚é•ûŒü</param>
	/// <returns>“®‚­•ûŒü‚ğ•ÏŠ·‚µ‚½‚à‚Ì</returns>
	VECTOR SupportMovement(EnemyBase* movement_enemy, const VECTOR& target_pos);

	const void Debug() const;

private:

	const bool CheckDist(EnemyBase* movement_enemy, const VECTOR& my_pos, const VECTOR& target_pos) const;

private:

	const float kInRad = 7.5f;
	
	std::vector<EnemyBase*> enemies_;

};