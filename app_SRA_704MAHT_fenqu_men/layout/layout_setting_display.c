#include "layout_define.h"

typedef enum
{
	LAYOUT_SETTING_DISPLAY_OBJ_OPEN_FRAME_ID = 1,
	LAYOUT_SETTING_DISPLAY_OBJ_PROGRESS_ID,
	LAYOUT_SETTING_DISPLAY_OBJ_PROGRESS_LABEL_ID,
	LAYOUT_SETTING_DISPLAY_OBJ_ID,
	DISPLAY_CHANNEL_1_FORMAT_ID,
	DISPLAY_CHANNEL_2_FORMAT_ID,

	DISPLAY_CHANNEL_3_FORMAT_ID,
	DISPLAY_CHANNEL_4_FORMAT_ID,

	LAYOUT_SETTING_DISPLAY_STANDBY_MODE,
	LAYOUT_SETTING_DISPLAY_CLEAN_MODE,
	LAYOUT_SETTING_DISPLAY_DISPLAY,
	LAYOUT_SETTING_DISPLAY_DOOR1,
	LAYOUT_SETTING_DISPLAY_DOOR2,
	LAYOUT_SETTING_DISPLAY_CCTV1,
	LAYOUT_SETTING_DISPLAY_CCTV2,

} LAYOUT_SETTING_DISPLAY_OBJ_INDEX;

const char *tp9950_fmt_str_get(int num)
{
	char *format_str[] = {"Auto", "CVBS-PAL", "CVBS-NTSC", "AHD-720P-25FPS", "AHD-720P-30FPS", "AHD-1080P-25FPS", "AHD-1080P-30FPS"};
	// TP9950_FORMAT format_type[] = {INVALID_FORMAT, TP2802_PAL, TP2802_NTSC, TP2802_720P25V2, TP2802_720P30V2, TP2802_1080P25, TP2802_1080P30};
	if (-1 < num && num < 7)
	{
		return format_str[num];
	}
	else
	{
		return NULL;
	}
}

static void setting_display_enter_standby_mode_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_frame));
}

/***
** 日期: 2022-05-04 10:10
** 作者: leo.liu
** 函数作用：进入待机模式设置按钮创建
** 返回参数说明：
***/
static bool setting_display_enter_standby_mode_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_display_enter_standby_mode_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75, 622, 75, lang_str_get(SETTING_DISPLAY_LANG_ID_STANDBY_MODE),
												  NULL, &click_data, LAYOUT_SETTING_DISPLAY_OBJ_OPEN_FRAME_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_DISPLAY_STANDBY_MODE);
	return true;
}

static void setting_display_display_clean_mode_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(clear_screen));
}
/***
** 日期: 2022-05-04 10:11
** 作者: leo.liu
** 函数作用：屏幕清除按钮创建
** 返回参数说明：
***/
static bool setting_display_display_clean_mode_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_display_display_clean_mode_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 2, 622, 75,
												  lang_str_get(SETTING_DISPLAY_LANG_ID_DISPLAY_CLEAN),
												  NULL, &click_data, 0);
	lv_obj_set_id(obj, LAYOUT_SETTING_DISPLAY_CLEAN_MODE);
	return true;
}

/***
** 日期: 2022-05-04 11:55
** 作者: leo.liu
** 函数作用：进度条事件
** 返回参数说明：
***/
static void setting_bright_progress_click(lv_obj_t *obj, lv_event_t ev)
{
	if (ev == LV_EVENT_VALUE_CHANGED)
	{
		lv_obj_t *lebel = lv_obj_get_child_form_id(lv_obj_get_parent(obj), LAYOUT_SETTING_DISPLAY_OBJ_PROGRESS_LABEL_ID);
		int value = lv_slider_get_value(obj);
		lv_label_set_text_fmt(lebel, "%02d", value);

		user_data_get()->display.lcd_brigtness = value;
		user_data_save();
		// backlight_brightness_set(value);
	}
}
/***
** 日期: 2022-05-04 11:24
** 作者: leo.liu
** 函数作用：创建亮度设置的进度条
** 返回参数说明：
***/
static bool setting_bright_progress_create(void)
{
	/* slider */
	lv_obj_t *slider = lv_slider_create(lv_scr_act(), NULL);
	if (slider == NULL)
	{
		return false;
	}
	lv_obj_set_id(slider, LAYOUT_SETTING_DISPLAY_OBJ_PROGRESS_ID);
	lv_obj_set_size(slider, 240, 12);
	lv_obj_align(slider, lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_DISPLAY_OBJ_ID), LV_ALIGN_IN_RIGHT_MID, -160, -40); /* FIXME 控制条的位置没对好 */

	lv_obj_set_hidden(slider, true); // hlf
	lv_slider_set_range(slider, 0, 100);
	lv_slider_set_value(slider, user_data_get()->display.lcd_brigtness, false);

	static obj_click_data click_data = obj_click_data_anything_create(setting_bright_progress_click);
	obj_click_event_listen(slider, &click_data);

	lv_obj_set_style_local_bg_color(slider, LV_SLIDER_PART_BG, LV_STATE_DEFAULT, lv_color_make(0xb6, 0xb6, 0xb6));
	lv_obj_set_style_local_bg_color(slider, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));

	/* label */
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	if (label == NULL)
	{
		return false;
	}
	lv_obj_set_id(label, LAYOUT_SETTING_DISPLAY_OBJ_PROGRESS_LABEL_ID);
	lv_obj_set_style_local_text_font(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_label_set_text_fmt(label, "%02d", user_data_get()->display.lcd_brigtness);
	lv_obj_align(label, slider, LV_ALIGN_OUT_RIGHT_MID, 30, 0);
	lv_obj_set_auto_realign(label, true);
	lv_obj_set_hidden(label, true); // hlf

	return true;
}

/***
** 日期: 2022-05-04 10:11
** 作者: leo.liu
** 函数作用：画面亮度调整按钮创建
** 返回参数说明：
***/
static bool setting_dipslay_display_bright_btn_create(void)
{
	lv_obj_t *btn = setting_right_btn_base_create(NULL, 346, 75 * 3, 622, 75,
												  lang_str_get(SETTING_DISPLAY_LANG_ID_DISPLAY_BRIGHTNESS),
												  NULL, NULL, LAYOUT_SETTING_DISPLAY_OBJ_ID);
	lv_obj_set_id(btn, LAYOUT_SETTING_DISPLAY_DISPLAY);
	lv_obj_t *obj = lv_obj_create(btn, NULL);
	lv_obj_set_size(obj, 17, 34);
	lv_obj_align_y(obj, btn, LV_ALIGN_IN_RIGHT_MID, 0);
	lv_obj_align_x(obj, btn, LV_ALIGN_IN_RIGHT_MID, -20);

	static rom_bin_info img = rom_bin_info_get(ROM_UI_SMALL_ARROW_RIGHT_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);

	setting_bright_progress_create();

	return true;
}

static void door1_tp9950_format_func(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_1_FORMAT_ID);
	if (label == NULL)
	{
		LOG_RED("find label[%d] failed \n", DISPLAY_CHANNEL_1_FORMAT_ID);
		return;
	}

	user_data_get()->display.door1_fmt += 1;
	if (!((-1 < user_data_get()->display.door1_fmt) && (user_data_get()->display.door1_fmt < 7)))
	{
		LOG_YELLOW("err\n");
		user_data_get()->display.door1_fmt = 0;
	}

	LOG_WHITE("%d  %s\n", user_data_get()->display.door1_fmt, tp9950_fmt_str_get(user_data_get()->display.door1_fmt));
	user_data_save();

	lv_obj_set_style_local_value_str(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, tp9950_fmt_str_get(user_data_get()->display.door1_fmt));
}

static void door1_tp9950_format_create(void)
{
	static obj_click_data click_cb = obj_click_data_create(NULL, door1_tp9950_format_func);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 4, 622, 75, lang_str_get(LAN_DOOR1_FMT_SETTING), tp9950_fmt_str_get(user_data_get()->display.door1_fmt), &click_cb, DISPLAY_CHANNEL_1_FORMAT_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_DISPLAY_DOOR1);
}

static void door2_tp9950_format_func(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_2_FORMAT_ID);
	if (label == NULL)
	{
		LOG_RED("find label[%d] failed \n", DISPLAY_CHANNEL_2_FORMAT_ID);
		return;
	}

	user_data_get()->display.door2_fmt += 1;
	if (!((-1 < user_data_get()->display.door2_fmt) && (user_data_get()->display.door2_fmt < 7)))
	{
		user_data_get()->display.door2_fmt = 0;
	}

	LOG_WHITE("%d  %s\n", user_data_get()->display.door2_fmt, tp9950_fmt_str_get(user_data_get()->display.door2_fmt));
	user_data_save();

	lv_obj_set_style_local_value_str(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, tp9950_fmt_str_get(user_data_get()->display.door2_fmt));
}

static void door2_tp9950_format_create(void)
{
	static obj_click_data click_cb = obj_click_data_create(NULL, door2_tp9950_format_func);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 5, 622, 75, lang_str_get(LAN_DOOR2_FMT_SETTING), tp9950_fmt_str_get(user_data_get()->display.door2_fmt), &click_cb, DISPLAY_CHANNEL_2_FORMAT_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_DISPLAY_DOOR2);
}

static void cctv1_tp9950_format_func(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_3_FORMAT_ID);
	if (label == NULL)
	{
		LOG_RED("find label[%d] failed \n", DISPLAY_CHANNEL_3_FORMAT_ID);
		return;
	}

	user_data_get()->display.cctv1_fmt += 1;
	if (!((-1 < user_data_get()->display.cctv1_fmt) && (user_data_get()->display.cctv1_fmt < 7)))
	{
		LOG_YELLOW("err\n");
		user_data_get()->display.cctv1_fmt = 0;
	}

	LOG_WHITE("%d  %s\n", user_data_get()->display.cctv1_fmt, tp9950_fmt_str_get(user_data_get()->display.cctv1_fmt));
	user_data_save();

	lv_obj_set_style_local_value_str(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, tp9950_fmt_str_get(user_data_get()->display.cctv1_fmt));
}

static void cctv1_tp9950_format_create(void)
{
	static obj_click_data click_cb = obj_click_data_create(NULL, cctv1_tp9950_format_func);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 6, 622, 75, lang_str_get(LAN_CCTV1_FMT_SETTING), tp9950_fmt_str_get(user_data_get()->display.cctv1_fmt), &click_cb, DISPLAY_CHANNEL_3_FORMAT_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_DISPLAY_CCTV1);
}

static void cctv2_tp9950_format_func(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_4_FORMAT_ID);
	if (label == NULL)
	{
		LOG_RED("find label[%d] failed \n", DISPLAY_CHANNEL_4_FORMAT_ID);
		return;
	}

	user_data_get()->display.cctv2_fmt += 1;
	if (!((-1 < user_data_get()->display.cctv2_fmt) && (user_data_get()->display.cctv2_fmt < 7)))
	{
		LOG_YELLOW("err\n");
		user_data_get()->display.cctv2_fmt = 0;
	}

	LOG_WHITE("%d  %s\n", user_data_get()->display.cctv2_fmt, tp9950_fmt_str_get(user_data_get()->display.cctv2_fmt));
	user_data_save();

	lv_obj_set_style_local_value_str(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, tp9950_fmt_str_get(user_data_get()->display.cctv2_fmt));
}

static void cctv2_tp9950_format_create(void)
{
	static obj_click_data click_cb = obj_click_data_create(NULL, cctv2_tp9950_format_func);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 6, 622, 75, lang_str_get(LAN_CCTV2_FMT_SETTING), tp9950_fmt_str_get(user_data_get()->display.cctv2_fmt), &click_cb, DISPLAY_CHANNEL_4_FORMAT_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_DISPLAY_CCTV2);
	lv_obj_set_hidden(obj, true);

	lv_obj_t *cctv2_label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_4_FORMAT_ID);
	lv_obj_set_hidden(cctv2_label, true);
}

static void right_obj_bg_color_display(int right_obj_flag, lv_obj_t *display1, lv_obj_t *display2, lv_obj_t *display3,
									   lv_obj_t *display4, lv_obj_t *display5, lv_obj_t *display6, lv_obj_t *display7)
{
	lv_obj_t *door1_label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_1_FORMAT_ID);
	lv_obj_t *door2_label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_2_FORMAT_ID);
	lv_obj_t *cctv1_label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_3_FORMAT_ID);
	lv_obj_t *cctv2_label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_4_FORMAT_ID);
	if (right_obj_flag == 0)
	{
		lv_obj_set_state(display1, LV_STATE_CHECKED);
		lv_obj_set_state(display2, LV_STATE_DEFAULT);
		lv_obj_set_state(display7, LV_STATE_DEFAULT);

		lv_obj_set_y(display2, 75 * 2);
		lv_obj_set_y(display3, 75 * 3);
		lv_obj_set_y(display4, 75 * 4);
		lv_obj_set_y(display5, 75 * 5);
		lv_obj_set_y(display6, 75 * 6);
		lv_obj_set_hidden(display7, true);
		lv_obj_set_hidden(display1, false);
		// lv_obj_set_hidden(cctv2_label, true);

		// lv_obj_t *label1 = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_1_FORMAT_ID);
		// lv_obj_t *label2 = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_2_FORMAT_ID);
		// lv_obj_t *label3 = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_3_FORMAT_ID);
		// lv_obj_t *label4 = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_4_FORMAT_ID);
		lv_obj_set_y(door1_label, 75 * 4);
		lv_obj_set_y(door2_label, 75 * 5);
		lv_obj_set_y(cctv1_label, 75 * 6);
		lv_obj_set_hidden(cctv2_label, true);
		lv_obj_set_style_local_value_color(cctv2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (right_obj_flag == 1)
	{
		lv_obj_set_state(display1, LV_STATE_DEFAULT);
		lv_obj_set_state(display2, LV_STATE_CHECKED);
		lv_obj_set_state(display3, LV_STATE_DEFAULT);
	}
	if (right_obj_flag == 2)
	{
		lv_obj_set_state(display2, LV_STATE_DEFAULT);
		lv_obj_set_state(display3, LV_STATE_CHECKED);
		lv_obj_set_state(display4, LV_STATE_DEFAULT);

		lv_obj_set_style_local_value_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (right_obj_flag == 3)
	{
		lv_obj_set_state(display3, LV_STATE_DEFAULT);
		lv_obj_set_state(display4, LV_STATE_CHECKED);
		lv_obj_set_state(display5, LV_STATE_DEFAULT);

		lv_obj_set_style_local_value_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		lv_obj_set_style_local_value_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (right_obj_flag == 4)
	{
		lv_obj_set_state(display4, LV_STATE_DEFAULT);
		lv_obj_set_state(display5, LV_STATE_CHECKED);
		lv_obj_set_state(display6, LV_STATE_DEFAULT);

		lv_obj_set_style_local_value_color(cctv1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}
	if (right_obj_flag == 5)
	{
		lv_obj_set_state(display5, LV_STATE_DEFAULT);
		lv_obj_set_state(display6, LV_STATE_CHECKED);
		lv_obj_set_state(display7, LV_STATE_DEFAULT);

		lv_obj_set_style_local_value_color(cctv1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		lv_obj_set_style_local_value_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(cctv2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (right_obj_flag == 6)
	{
		lv_obj_set_state(display7, LV_STATE_CHECKED);
		lv_obj_set_state(display6, LV_STATE_DEFAULT);
		lv_obj_set_state(display1, LV_STATE_DEFAULT);

		lv_obj_set_y(display2, 75 * 1);
		lv_obj_set_y(display3, 75 * 2);
		lv_obj_set_y(display4, 75 * 3);
		lv_obj_set_y(display5, 75 * 4);
		lv_obj_set_y(display6, 75 * 5);
		lv_obj_set_hidden(display1, true);
		lv_obj_set_hidden(display7, false);

		// lv_obj_t *label1 = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_1_FORMAT_ID);
		// lv_obj_t *label2 = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_2_FORMAT_ID);
		// lv_obj_t *label3 = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_3_FORMAT_ID);
		// lv_obj_t *label4 = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_4_FORMAT_ID);
		lv_obj_set_y(door1_label, 75 * 3);
		lv_obj_set_y(door2_label, 75 * 4);
		lv_obj_set_y(cctv1_label, 75 * 5);
		lv_obj_set_hidden(cctv2_label, false);

		lv_obj_set_style_local_value_color(cctv2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		lv_obj_set_style_local_value_color(cctv1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
}

static void display_right_obj_btn_up(int right_obj_flag, lv_obj_t *display1, lv_obj_t *display2, lv_obj_t *display3,
									 lv_obj_t *display4, lv_obj_t *display5, lv_obj_t *display6, lv_obj_t *display7)
{
	if (right_obj_flag == 0)
	{
		setting_display_enter_standby_mode_btn_up(display1);
	}
	if (right_obj_flag == 1)
	{
		setting_display_display_clean_mode_btn_up(display2);
	}
	if (right_obj_flag == 2)
	{
		if (intercom_data_busy_get() == true)
		{
			msg_toast(lang_str_get(DEVICE_IS_BUSY), 1, 0, 0);
			return;
		}

		if (OWNID == 1)
		{
			monitor_channel_set(MON_CH_DOOR1);
			intercom_mastar_id_set(OWNID);

			LOG_WHITE("monitor btn up and set intercom to busy...\n");
			intercom_data_busy_enbale(true);
			intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
			monitor_enter_mask_set(MON_ENTER_MANUAL_DOOR);
		}
		else
		{
			intercom_cmd_send(1, CMD_DOOR_ENTER);
		}
		goto_layout(pLAYOUT(display2));
	}
	if (right_obj_flag == 3)
	{
		door1_tp9950_format_func(display4);
	}
	if (right_obj_flag == 4)
	{
		door2_tp9950_format_func(display5);
	}
	if (right_obj_flag == 5)
	{
		cctv1_tp9950_format_func(display6);
	}
	if (right_obj_flag == 6)
	{
		cctv2_tp9950_format_func(display7);
	}
}

static bool selete_right_flag = false;
static int right_obj_flag = 0;
extern int setting_modules_flag; // 设置界面模块选择标志
static void layout_setting_display_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *display1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_DISPLAY_STANDBY_MODE);
	lv_obj_t *display2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_DISPLAY_CLEAN_MODE);
	lv_obj_t *display3 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_DISPLAY_DISPLAY);
	lv_obj_t *display4 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_DISPLAY_DOOR1);
	lv_obj_t *display5 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_DISPLAY_DOOR2);
	lv_obj_t *display6 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_DISPLAY_CCTV1);
	lv_obj_t *display7 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_DISPLAY_CCTV2);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if (selete_right_flag == false)
		{
			setting_modules_flag--;
			if (setting_modules_flag < 0)
				setting_modules_flag = 5;
			setting_goto_layout(setting_modules_flag);
		}
		else
		{
			right_obj_flag--;
			if (right_obj_flag < 0)
				right_obj_flag = 6;
			right_obj_bg_color_display(right_obj_flag, display1, display2, display3, display4, display5, display6, display7);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if (selete_right_flag == false)
		{
			selete_right_flag = true;
			lv_obj_set_state(display1, LV_STATE_CHECKED);
		}
		else
		{
			display_right_obj_btn_up(right_obj_flag, display1, display2, display3, display4, display5, display6, display7);
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if (selete_right_flag == false)
		{
			setting_modules_flag++;
			if (setting_modules_flag > 5)
				setting_modules_flag = 0;
			setting_goto_layout(setting_modules_flag);
		}
		else
		{
			right_obj_flag++;
			if (right_obj_flag > 6)
				right_obj_flag = 0;
			right_obj_bg_color_display(right_obj_flag, display1, display2, display3, display4, display5, display6, display7);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		selete_right_flag = false;
		right_obj_flag = 0;
		lv_obj_set_state(display1, LV_STATE_DEFAULT);
		lv_obj_set_state(display2, LV_STATE_DEFAULT);
		lv_obj_set_state(display3, LV_STATE_DEFAULT);
		lv_obj_set_state(display4, LV_STATE_DEFAULT);
		lv_obj_set_state(display5, LV_STATE_DEFAULT);
		lv_obj_set_state(display6, LV_STATE_DEFAULT);
		lv_obj_set_state(display7, LV_STATE_DEFAULT);

		lv_obj_t *door1_label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_1_FORMAT_ID);
		lv_obj_t *door2_label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_2_FORMAT_ID);
		lv_obj_t *cctv1_label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_3_FORMAT_ID);
		lv_obj_t *cctv2_label = lv_obj_get_child_form_id(lv_scr_act(), DISPLAY_CHANNEL_4_FORMAT_ID);

		lv_obj_set_style_local_value_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(cctv1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(cctv2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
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

static void LAYOUT_ENTER_FUNC(setting_display)
{

	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(NULL);

	setting_main_btn_create(4);

	setting_display_enter_standby_mode_btn_create();
	setting_display_display_clean_mode_btn_create();
	setting_dipslay_display_bright_btn_create();
	door1_tp9950_format_create();
	door2_tp9950_format_create();
	cctv1_tp9950_format_create();
	cctv2_tp9950_format_create();

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);

	layout_button_callback_register(layout_setting_display_cb);
}

static void LAYOUT_QUIT_FUNC(setting_display)
{
	// intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY_NORMAL);
	
	// video_display_preview_enable(false);
	// video_input_skip_frame_count_set(1000);
	// fb_gui_layer_rect_fill(0x00, 0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	// screen_force_refresh();

	selete_right_flag = false;
	right_obj_flag = 0;
	layout_button_callback_register(NULL);
}

CREATE_LAYOUT(setting_display);