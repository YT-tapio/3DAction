#pragma once

// この中に操作のボタンを割り当てる
// intで値を持って置き、カスタマイズしたい時に変えられるように
namespace KeyConfig
{
	static int move_front	= KEY_INPUT_W;
	static int move_back	= KEY_INPUT_S;
	static int move_right	= KEY_INPUT_D;
	static int move_left		= KEY_INPUT_A;
	static int dash			= KEY_INPUT_LSHIFT;		// ダッシュ
	static int punch			= 0;
	static int jump			= KEY_INPUT_F;		// ジャンプ
	static int avoid			= KEY_INPUT_LSHIFT;		// 回避

	static int change_player1 = KEY_INPUT_1;
	static int change_player2 = KEY_INPUT_2;
	static int change_player3 = KEY_INPUT_3;
	static int change_player4 = KEY_INPUT_4;

	static int normal_skill		= 0;
	static int strong_skill		= 1;

	static int lock_on = KEY_INPUT_SPACE;
	static int change_target_left = KEY_INPUT_Q;
	static int change_target_right = KEY_INPUT_E;

	static int go_next = KEY_INPUT_SPACE;
	static int go_result = KEY_INPUT_RETURN;

	static int retry = KEY_INPUT_SPACE;
	static int game_to_title = KEY_INPUT_RETURN;
}