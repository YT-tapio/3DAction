#pragma once
#include"attack_range_group_interface.h"

class AttackRangeCircle;
class AttackRangeRectangle;

// UŒ‚”ÍˆÍ‚ğ•`‰æ‚·‚é•¨‚ğ“Š‡‚·‚é
class AttackRangeGroup : public IAttackRangeGroup
{
public:

	AttackRangeGroup();
	
	~AttackRangeGroup() override;

	void Awake();

	void Init();

	void Update();

	void Draw();

	void End();

	/// <summary>
	/// •`‰æ‚ª‚Å‚«‚È‚¢—Ê‚È‚ç-1‚ğ•Ô‚·
	/// </summary>
	/// <param name="scale"></param>
	/// <returns>-1ˆÈŠO‚Í¬Œ÷</returns>
	int CircleDrawRequest(const VECTOR& pos, const VECTOR& scale,const float& time, std::function<bool()>end_function) override;

	/// <summary>
	/// 
	/// </summary>
	/// <param name="pos"></param>
	/// <param name="scale"></param>
	/// <param name="dir"></param>
	/// <param name="time"></param>
	/// <param name="end_function"></param>
	/// <returns></returns>
	int RectangleDrawRequest(const VECTOR& pos, const VECTOR& scale, const VECTOR& dir, const float& time, std::function<bool()> end_function) override;

	/// <summary>
	/// 
	/// </summary>
	/// <param name="pos"></param>
	/// <param name="scale"></param>
	/// <param name="dir"></param>
	/// <param name="time"></param>
	/// <param name="end_function"></param>
	/// <returns></returns>
	int CantAvoidRectangleDrawRequest(const VECTOR& pos, const VECTOR& scale, const VECTOR& dir, const float& time, std::function<bool()> end_function) override;

	/// <summary>
	/// ‰~Œ`‚Ìui‚ğ•\¦
	/// </summary>
	/// <param name="id"></param>
	/// <param name="pos"></param>
	void CircleSetPos(const int& id,const VECTOR& pos) override;

	/// <summary>
	/// êŠ‚ğİ’è
	/// </summary>
	/// <param name="id"></param>
	/// <param name="pos"></param>
	void RectangleSetPos(const int& id, const VECTOR& pos) override;

	/// <summary>
	/// 
	/// </summary>
	/// <param name="id"></param>
	/// <param name="dir"></param>
	void RectangleSetDir(const int& id, const VECTOR& dir) override;

	/// <summary>
	/// êŠ‚ğİ’è
	/// </summary>
	/// <param name="id"></param>
	/// <param name="pos"></param>
	void CantAvoidRectangleSetPos(const int& id, const VECTOR& pos) override;

	/// <summary>
	/// 
	/// </summary>
	/// <param name="id"></param>
	/// <param name="dir"></param>
	void CantAvoidRectangleSetDir(const int& id, const VECTOR& dir) override;


private:

	void SetPos(std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>> uis,const int& id,const VECTOR& pos);

	void SetDir(std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>> uis, const int& id, const VECTOR& pos);

	void CircleUIUpdate(std::vector<std::pair<bool, std::shared_ptr<AttackRangeCircle>>>& uis, std::unordered_map<int, std::function<bool()>> end_functions);
	
	void RectangleUIUpdate(std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>>& uis, std::unordered_map<int, std::function<bool()>> end_functions);

	const void CircleUIDraw(std::vector<std::pair<bool, std::shared_ptr<AttackRangeCircle>>> uis) const;

	const void RectangleUIDraw(std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>> uis) const;

private:

	const int kMaxAttackRangeNum = 5;

	std::vector<std::pair<bool,std::shared_ptr<AttackRangeCircle>>> attack_ranges_circle_ui_;
	std::unordered_map<int,std::function<bool()>> circle_end_functions_;
	
	std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>> attack_range_rectangles_ui_;
	std::unordered_map<int, std::function<bool()>> rectangle_end_functions_;

	std::vector<std::pair<bool, std::shared_ptr<AttackRangeRectangle>>> attack_range_cant_avoid_rectangles_ui_;
	std::unordered_map<int, std::function<bool()>> cant_avoid_rectangle_end_functions_;

};