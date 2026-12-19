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

private:

	/// <summary>
	/// ロックオンするターゲットを決める
	/// </summary>
	/// <param name="objects"></param>
	/// <returns></returns>
	const int DecideTarget(std::vector<ILockOnObject*> objects) const;

	/// <summary>
	///  ロックオンをきりかえる
	/// </summary>
	/// <param name="objects"></param>
	/// <returns></returns>
	const int ChangeTarget(std::vector<ILockOnObject*> objects) const;

private:

	// ターゲット対象たち
	std::vector<ILockOnObject*> objects_;
	std::weak_ptr<Camera> camera_;

	int id_;
	bool is_lock_on_;

};