#pragma once

class ILockOnObject;
class Camera;

class LockOnController
{
public:

	LockOnController(std::weak_ptr<Camera> camera);

	~LockOnController();

	// 対象を追加する
	void AddLockOnObject(ILockOnObject* object);

	void Init();

	void Update();

	const VECTOR GetCurrentTargetPos() const;

private:

	/// <summary>
	/// ロックオンするターゲットを決める
	/// </summary>
	/// <param name="objects"></param>
	/// <returns></returns>
	void DecideTarget(std::vector<ILockOnObject*> objects);

	/// <summary>
	///  ロックオンをきりかえる
	/// </summary>
	/// <param name="objects"></param>
	/// <returns></returns>
	void ChangeTarget(std::vector<ILockOnObject*> objects);

private:

	// ターゲット対象たち
	std::vector<ILockOnObject*> objects_;
	std::weak_ptr<Camera> camera_;
	
	// ロックオンしているターゲット
	ILockOnObject* target_object_;

	int id_;
	bool is_lock_on_;

};