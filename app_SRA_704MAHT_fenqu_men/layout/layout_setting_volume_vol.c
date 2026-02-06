#include "layout_define.h"
#include "ringplay.h"
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1 0x10
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_2 0x20
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3 0x30
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_4 0x40

#define LAYOUT_SETTING_VOLUME_VOL_OBJ_BG1 0x60
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_BG2 0x61
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_BG3 0x62
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_BG4 0x63

static void volume_vol_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_volume));
}

/***
** 日期: 2022-05-06 13:58
** 作者: leo.liu
** 函数作用：音量设置进度条的基础函数
** 返回参数说明：
***/
static lv_obj_t *setting_volume_vol_bar_base_create(int x, int y, bool is_tone, const char *title, obj_click_data *left_click, obj_click_data *right_click, int bar_id, int vol)
{
	/***** bar *****/
	lv_obj_t *bar = lv_bar_create(lv_scr_act(), NULL);
	lv_obj_set_id(bar, bar_id);
	lv_obj_set_pos(bar, x, y);
	lv_obj_set_size(bar, 300, 12);
	lv_bar_set_range(bar, 0, 4);
	lv_bar_set_value(bar, vol, false);

	lv_obj_set_style_local_bg_opa(bar, LV_BAR_PART_BG, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_opa(bar, LV_BAR_PART_BG, LV_STATE_CHECKED, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(bar, LV_BAR_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0x1e1e1e)); // 0x666666
	lv_obj_set_style_local_bg_color(bar, LV_BAR_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0x818181));
	lv_obj_set_style_local_bg_color(bar, LV_BAR_PART_INDIC, LV_STATE_CHECKED, lv_color_hex(THEME_COLOR));

	/***** btn "-"*****/
	lv_obj_t *left_obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(left_obj, bar_id + 2);
	lv_obj_set_size(left_obj, 60, 60);
	lv_obj_align(left_obj, bar, LV_ALIGN_OUT_LEFT_MID, -18, 0);
	static rom_bin_info left_img = rom_bin_info_get(ROM_UI_SMALL_VOL_SUB_PNG);
	// lv_obj_set_style_local_bg_opa(left_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);
	lv_obj_set_style_local_pattern_image(left_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &left_img);
	lv_obj_set_style_local_pattern_align(left_obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	obj_click_event_listen(left_obj, left_click);

	/* btn "+" */
	lv_obj_t *right_obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(right_obj, bar_id + 3);
	lv_obj_set_size(right_obj, 60, 60);
	lv_obj_align(right_obj, bar, LV_ALIGN_OUT_RIGHT_MID, 18, 0);
	static rom_bin_info right_img = rom_bin_info_get(ROM_UI_SMALL_VOL_ADD_PNG);
	lv_obj_set_style_local_pattern_image(right_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &right_img);
	lv_obj_set_style_local_pattern_align(right_obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	obj_click_event_listen(right_obj, right_click);

	/***** label *****/
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_id(label, bar_id + 1);
	lv_obj_set_style_local_text_font(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_label_set_text_fmt(label, "%d", vol);
	lv_obj_align(label, left_obj, LV_ALIGN_OUT_LEFT_MID, -18, 0);
	lv_obj_set_auto_realign(label, true);

	/*****  icon *****/
	lv_obj_t *icon = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_click(icon, false);
	lv_obj_set_size(icon, 40, 40);
	lv_obj_set_id(icon, bar_id + 6);
	lv_obj_align(icon, label, LV_ALIGN_OUT_LEFT_MID, -18, 0);

	static rom_bin_info tone_img = rom_bin_info_get(ROM_UI_SMALL_VOL_PNG);
	static rom_bin_info talk_img = rom_bin_info_get(ROM_UI_SMALL_MIC_PNG);
	lv_obj_set_style_local_bg_opa(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);
	lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, is_tone ? &tone_img : &talk_img);

	if (title != NULL)
	{
		lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
		lv_label_set_text(label, title);
		lv_label_set_align(label, LV_LABEL_ALIGN_LEFT);
		lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);

		lv_obj_set_size(label, 370, 40);
		lv_obj_align(label, icon, LV_ALIGN_OUT_LEFT_MID, -42, 0);

		lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));

		// lv_obj_set_style_local_bg_opa(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_20);
		// lv_obj_set_style_local_bg_color(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));
	}

	return bar;
}
/***
** 日期: 2022-05-21 08:12
** 作者: leo.liu
** 函数作用：门口机铃声开始
** 返回参数说明：
***/
void layout_volume_vol_ringplay_doorcall_start_default_func(int index)
{
	ring_output_gpio_ctrl_volume(user_data_get()->audio.door_ring_volume);
}
/***
** 日期: 2022-05-21 08:12
** 作者: leo.liu
** 函数作用：门口机铃声结束
** 返回参数说明：
***/
void layout_volume_vol_ringplay_doorcall_finish_default_func(int index)
{
	/***** 开启功放 *****/
	power_amplifier_enable(false);
}

static void setting_volume_vol_door_tone_volume_bar_left_up(lv_obj_t *obj)
{
	lv_obj_t *bar = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1 + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol > 0)
		{
			vol--;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			user_data_get()->audio.door_ring_volume = vol;
			user_data_save();
			static rom_bin_info ring_img = rom_bin_info_get(ROM_UI_SMALL_VOL_MUTE_PNG);
			lv_obj_t *icon = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1 +6);
			if (user_data_get()->audio.door_ring_volume == 0)
				lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &ring_img);
			ringplay_play_form_index(user_data_get()->audio.door1_tone, 100, layout_volume_vol_ringplay_doorcall_start_default_func, layout_volume_vol_ringplay_doorcall_finish_default_func, false, user_data_get()->audio.door_ring_volume);
		}
	}
}
static void setting_volume_vol_door_tone_volume_bar_right_up(lv_obj_t *obj)
{
	lv_obj_t *bar = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1 + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol < 4)
		{
			vol++;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);
			user_data_get()->audio.door_ring_volume = vol;
			user_data_save();
			static rom_bin_info ring_img = rom_bin_info_get(ROM_UI_SMALL_VOL_PNG);
			lv_obj_t *icon = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1 +6);
			if (user_data_get()->audio.door_ring_volume > 0)
				lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &ring_img);
			ringplay_play_form_index(user_data_get()->audio.door1_tone, 100, layout_volume_vol_ringplay_doorcall_start_default_func, layout_volume_vol_ringplay_doorcall_finish_default_func, false, user_data_get()->audio.door_ring_volume);
		}
	}
}

static lv_obj_t *btn_bg_create(int y, int id)
{
	lv_obj_t *bg = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(bg, 1024, 75);
	lv_obj_set_pos(bg, 0, y);
	lv_obj_set_id(bg, id);
	lv_obj_set_style_local_bg_opa(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_bg_opa(bg, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_style_local_bg_color(bg, LV_BTN_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0x5B5B5B));
	lv_obj_set_style_local_bg_color(bg, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_border_width(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
	lv_obj_set_style_local_border_color(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x32, 0x32, 0x37));
	lv_obj_set_style_local_border_side(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_BORDER_SIDE_BOTTOM);
	return bg;
}
/***
** 日期: 2022-05-06 14:03
** 作者: leo.liu
** 函数作用：创建call机铃声音量大小设置
** 返回参数说明：
***/
static void setting_volume_vol_door_tone_volume_bar_create(void)
{
	lv_obj_t *bg = btn_bg_create(138 - 30, LAYOUT_SETTING_VOLUME_VOL_OBJ_BG1);
	lv_obj_set_state(bg, LV_STATE_CHECKED);

	static obj_click_data left = obj_click_data_up_create(setting_volume_vol_door_tone_volume_bar_left_up);
	static obj_click_data right = obj_click_data_up_create(setting_volume_vol_door_tone_volume_bar_right_up);
	setting_volume_vol_bar_base_create(600, 171 - 30, true, lang_str_get(LAN_RING_VOLUME), &left, &right, LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1, user_data_get()->audio.door_ring_volume);

	static rom_bin_info ring_img = rom_bin_info_get(ROM_UI_SMALL_VOL_MUTE_PNG);
	lv_obj_t *icon = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1 +6);
	if (user_data_get()->audio.door_ring_volume == 0)
		lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &ring_img);
}

static void setting_volume_vol_door_talk_volume_bar_left_up(lv_obj_t *obj)
{
	lv_obj_t *bar = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_2);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_2 + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol > 0)
		{
			vol--;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			user_data_get()->audio.door_talk_volume = vol;
			user_data_save();
		}
	}
}
static void setting_volume_vol_door_talk_volume_bar_right_up(lv_obj_t *obj)
{
	lv_obj_t *bar = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_2);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_2 + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol < 4)
		{
			vol++;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			user_data_get()->audio.door_talk_volume = vol;
			user_data_save();
		}
	}
}
/***
** 日期: 2022-05-06 14:39
** 作者: leo.liu
** 函数作用：创建门口机通话音量设置
** 返回参数说明：
***/
static void setting_volume_vol_door_talk_volume_bar_create(void)
{
	lv_obj_t *bg2 = btn_bg_create(213 - 30, LAYOUT_SETTING_VOLUME_VOL_OBJ_BG2);
	lv_obj_t *bg1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BG1);
	lv_obj_align(bg2, bg1, LV_ALIGN_OUT_BOTTOM_MID, 0, 0);
	lv_obj_set_state(bg2, LV_STATE_DEFAULT);

	static obj_click_data left = obj_click_data_up_create(setting_volume_vol_door_talk_volume_bar_left_up);
	static obj_click_data right = obj_click_data_up_create(setting_volume_vol_door_talk_volume_bar_right_up);
	setting_volume_vol_bar_base_create(600, 246 - 30, false, lang_str_get(LAN_CALL_VOLUME), &left, &right, LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_2, user_data_get()->audio.door_talk_volume);
}

static void setting_volume_vol_inter_tone_volume_bar_left_up(lv_obj_t *obj)
{
	lv_obj_t *bar = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3 + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol > 0)
		{
			vol--;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			user_data_get()->audio.inter_ring_volume = vol;
			user_data_save();
			static rom_bin_info ring_img = rom_bin_info_get(ROM_UI_SMALL_VOL_MUTE_PNG);
			lv_obj_t *icon = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3 +6);
			if (user_data_get()->audio.inter_ring_volume == 0)
			{
				lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &ring_img);
			}

			ringplay_play_form_index(user_data_get()->audio.inter_tone, 100, ringplay_intercom_start_default_func, ringplay_intercom_finish_default_func, false, user_data_get()->audio.inter_ring_volume);
		}
		LOG_WHITE("ring volume:%d\n", vol);
	}
}

static void setting_volume_vol_inter_tone_volume_bar_right_up(lv_obj_t *obj)
{
	lv_obj_t *bar = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3 + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol < 4)
		{
			vol++;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);
			user_data_get()->audio.inter_ring_volume = vol;
			user_data_save();
			static rom_bin_info ring_img = rom_bin_info_get(ROM_UI_SMALL_VOL_PNG);
			lv_obj_t *icon = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3 +6);
			if (user_data_get()->audio.inter_ring_volume > 0)
			{
				lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &ring_img);
			}

			ringplay_play_form_index(user_data_get()->audio.inter_tone, 100, ringplay_intercom_start_default_func, ringplay_intercom_finish_default_func, false, user_data_get()->audio.inter_ring_volume);
		}
		LOG_WHITE("ring volume:%d\n", vol);
	}
}

/***
** 日期: 2022-05-06 14:03
** 作者: leo.liu
** 函数作用：创建call机铃声音量大小设置
** 返回参数说明：
***/
static void setting_volume_vol_inter_tone_volume_bar_create(void)
{
	lv_obj_t *bg3 = btn_bg_create(288 - 30, LAYOUT_SETTING_VOLUME_VOL_OBJ_BG3);
	lv_obj_set_state(bg3, LV_STATE_DEFAULT);

	static obj_click_data left = obj_click_data_up_create(setting_volume_vol_inter_tone_volume_bar_left_up);
	static obj_click_data right = obj_click_data_up_create(setting_volume_vol_inter_tone_volume_bar_right_up);
	setting_volume_vol_bar_base_create(600, 321 - 30, true, lang_str_get(LAN_INTER_RING_VOL), &left, &right, LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3, user_data_get()->audio.inter_ring_volume);

	static rom_bin_info ring_img = rom_bin_info_get(ROM_UI_SMALL_VOL_MUTE_PNG);
	lv_obj_t *icon = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3 +6);
	if (user_data_get()->audio.inter_ring_volume == 0)
		lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &ring_img);
}

static void setting_volume_vol_inter_talk_volume_bar_left_up(lv_obj_t *obj)
{
	lv_obj_t *bar = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_4);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_4 + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol > 0)
		{
			vol--;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			user_data_get()->audio.inter_talk_volume = vol;
			user_data_save();
		}
	}
}

static void setting_volume_vol_inter_talk_volume_bar_right_up(lv_obj_t *obj)
{
	lv_obj_t *bar = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_4);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_4 + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol < 4)
		{
			vol++;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			user_data_get()->audio.inter_talk_volume = vol;
			user_data_save();
		}
	}
}
/***
** 日期: 2022-05-06 14:39
** 作者: leo.liu
** 函数作用：创建门口机通话音量设置
** 返回参数说明：
***/
static void setting_volume_vol_inter_talk_volume_bar_create(void)
{
	lv_obj_t *bg4 = btn_bg_create(363 - 30, LAYOUT_SETTING_VOLUME_VOL_OBJ_BG4);
	lv_obj_set_state(bg4, LV_STATE_DEFAULT);

	static obj_click_data left = obj_click_data_up_create(setting_volume_vol_inter_talk_volume_bar_left_up);
	static obj_click_data right = obj_click_data_up_create(setting_volume_vol_inter_talk_volume_bar_right_up);
	setting_volume_vol_bar_base_create(600, 396 - 30, false, lang_str_get(LAN_INTER_RING_CALL), &left, &right, LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_4, user_data_get()->audio.inter_talk_volume);
}

static void bar_bg_display(int falg)
{
	lv_obj_t *bg1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BG1);
	lv_obj_t *bg2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BG2);
	lv_obj_t *bg3 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BG3);
	lv_obj_t *bg4 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BG4);

	if (falg == 0)
	{
		lv_obj_set_state(bg1, LV_STATE_CHECKED);
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
		lv_obj_set_state(bg3, LV_STATE_DEFAULT);
		lv_obj_set_state(bg4, LV_STATE_DEFAULT);
	}
	else if (falg == 1)
	{
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
		lv_obj_set_state(bg2, LV_STATE_CHECKED);
		lv_obj_set_state(bg3, LV_STATE_DEFAULT);
		lv_obj_set_state(bg4, LV_STATE_DEFAULT);
	}
	else if (falg == 2)
	{
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
		lv_obj_set_state(bg3, LV_STATE_CHECKED);
		lv_obj_set_state(bg4, LV_STATE_DEFAULT);
	}
	else if (falg == 3)
	{
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
		lv_obj_set_state(bg3, LV_STATE_DEFAULT);
		lv_obj_set_state(bg4, LV_STATE_CHECKED);
	}
}

static void selete_bar_display(int flag)
{
	lv_obj_t *bar1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1);
	lv_obj_t *bar2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_2);
	lv_obj_t *bar3 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3);
	lv_obj_t *bar4 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_4);

	if (flag == 0)
	{
		lv_obj_set_state(bar1, LV_STATE_CHECKED);
		lv_obj_set_state(bar2, LV_STATE_DEFAULT);
		lv_obj_set_state(bar3, LV_STATE_DEFAULT);
		lv_obj_set_state(bar4, LV_STATE_DEFAULT);
	}
	else if (flag == 1)
	{
		lv_obj_set_state(bar1, LV_STATE_DEFAULT);
		lv_obj_set_state(bar2, LV_STATE_CHECKED);
		lv_obj_set_state(bar3, LV_STATE_DEFAULT);
		lv_obj_set_state(bar4, LV_STATE_DEFAULT);
	}
	else if (flag == 2)
	{
		lv_obj_set_state(bar1, LV_STATE_DEFAULT);
		lv_obj_set_state(bar2, LV_STATE_DEFAULT);
		lv_obj_set_state(bar3, LV_STATE_CHECKED);
		lv_obj_set_state(bar4, LV_STATE_DEFAULT);
	}
	else if (flag == 3)
	{
		lv_obj_set_state(bar1, LV_STATE_DEFAULT);
		lv_obj_set_state(bar2, LV_STATE_DEFAULT);
		lv_obj_set_state(bar3, LV_STATE_DEFAULT);
		lv_obj_set_state(bar4, LV_STATE_CHECKED);
	}
	else
	{
		lv_obj_set_state(bar1, LV_STATE_DEFAULT);
		lv_obj_set_state(bar2, LV_STATE_DEFAULT);
		lv_obj_set_state(bar3, LV_STATE_DEFAULT);
		lv_obj_set_state(bar4, LV_STATE_DEFAULT);
	}
}

static void bar_btn_up(int flag, bool type) // true: right   false:left
{
	if (flag == 0 && type == false)
	{
		lv_obj_t *left1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1 + 2);
		setting_volume_vol_door_tone_volume_bar_left_up(left1);
	}
	else if (flag == 0 && type == true)
	{
		lv_obj_t *right1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_1 + 3);
		setting_volume_vol_door_tone_volume_bar_right_up(right1);
	}
	else if (flag == 1 && type == false)
	{
		lv_obj_t *left2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_2 + 2);
		setting_volume_vol_door_talk_volume_bar_left_up(left2);
	}
	else if (flag == 1 && type == true)
	{
		lv_obj_t *right2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_2 + 3);
		setting_volume_vol_door_talk_volume_bar_right_up(right2);
	}
	else if (flag == 2 && type == false)
	{
		lv_obj_t *left3 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3 + 2);
		setting_volume_vol_inter_tone_volume_bar_left_up(left3);
	}
	else if (flag == 2 && type == true)
	{
		lv_obj_t *right3 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_3 + 3);
		setting_volume_vol_inter_tone_volume_bar_right_up(right3);
	}
	else if (flag == 3 && type == false)
	{
		lv_obj_t *left4 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_4 + 2);
		setting_volume_vol_inter_talk_volume_bar_left_up(left4);
	}
	else if (flag == 3 && type == true)
	{
		lv_obj_t *right4 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_VOL_OBJ_BAR_4 + 3);
		setting_volume_vol_inter_talk_volume_bar_right_up(right4);
	}
}

static bool selete_bar_flag = false;
static int bar_flag = 0;
static void layout_setting_volume_vol_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if (selete_bar_flag == false)
		{
			bar_flag--;
			if (bar_flag < 0)
				bar_flag = 3;
			bar_bg_display(bar_flag);
		}
		else
		{
			bar_btn_up(bar_flag, false);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if (selete_bar_flag == false)
		{
			selete_bar_flag = true;
			selete_bar_display(bar_flag);
		}
		else
		{
			selete_bar_flag = false;
			selete_bar_display(4);
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if (selete_bar_flag == false)
		{
			bar_flag++;
			if (bar_flag > 3)
				bar_flag = 0;
			bar_bg_display(bar_flag);
		}
		else
		{
			bar_btn_up(bar_flag, true);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(setting_volume));
	}
	if (key == KEY_5)
	{
		lv_obj_set_state(obj5, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(home));
	}
	if (key == KEY_UP)
	{
		lv_obj_set_state(obj1, LV_STATE_DEFAULT);
		lv_obj_set_state(obj2, LV_STATE_DEFAULT);
		lv_obj_set_state(obj3, LV_STATE_DEFAULT);
		lv_obj_set_state(obj4, LV_STATE_DEFAULT);
		lv_obj_set_state(obj5, LV_STATE_DEFAULT);
	}
}

static void LAYOUT_ENTER_FUNC(setting_volume_vol)
{

	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(volume_vol_cancel_btn_up);

	setting_volume_vol_door_tone_volume_bar_create();
	setting_volume_vol_door_talk_volume_bar_create();

	setting_volume_vol_inter_tone_volume_bar_create();
	setting_volume_vol_inter_talk_volume_bar_create();

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_LEFT_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_RIGHT_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_volume_vol_cb);
}

static void LAYOUT_QUIT_FUNC(setting_volume_vol)
{
	selete_bar_flag = false;
	bar_flag = 0;
	layout_button_callback_register(NULL);
	ringplay_play_stop();
}

CREATE_LAYOUT(setting_volume_vol);