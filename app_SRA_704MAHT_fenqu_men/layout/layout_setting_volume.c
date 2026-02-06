#include "layout_define.h"
#include "ringplay.h"

#define LAYOUT_SETTING_VOLUME_OBJ_TOUCH_TONE_ID 0X01
#define LAYOUT_SETTING_VOLUME_OBJ_DOOR1_TONE_ID 0X02
#define LAYOUT_SETTING_VOLUME_OBJ_DOOR2_TONE_ID 0X03
#define LAYOUT_SETTING_VOLUME_OBJ_INTER_TONE_ID 0X04
#define LAYOUT_SETTING_VOLUME_OBJ_RING_TIME_ID 0x05

#define LAYOUT_SETTING_VOLUME_OBJ_ID 0x06
#define LAYOUT_SETTING_VOLUME_OBJ_DOOR1_ID 0X07
#define LAYOUT_SETTING_VOLUME_OBJ_DOOR2_ID 0X08
#define LAYOUT_SETTING_VOLUME_OBJ_INTER_ID 0X09
#define LAYOUT_SETTING_VOLUME_OBJ_TIME_ID 0x0a
#define LAYOUT_SETTING_VOLUME_OBJ_TOUCH_ID 0X0b
static void setting_volume_volume_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_volume_vol));
}

/***
** 日期: 2022-04-29 08:19
** 作者: leo.liu
** 函数作用：创建volme 音量设置按钮
** 返回参数说明：
***/
static bool setting_volume_volume_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_volume_volume_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 1, 622, 75,
												  lang_str_get(LAN_VOLUME),
												  NULL,
												  &click_data,
												  0);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_OBJ_ID);
	return true;
}

static void setting_volume_touch_tone_btn_up(lv_obj_t *obj)
{

	lv_obj_t *touch_obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_TOUCH_TONE_ID);
	if (touch_obj == NULL)
	{
		LOG_RED("find touch obj failed \n");
		return;
	}

	bool en = user_data_get()->audio.key_sound ? false : true;
	lv_obj_set_style_local_value_str(touch_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(en ? LAN_ON : LAN_OFF));

	user_data_get()->audio.key_sound = en;
	user_data_save();

	ringplay_touchsound_mute_set(en ? false : true);
}
/***
** 日期: 2022-04-29 08:19
** 作者: leo.liu
** 函数作用：触摸音使能开关按钮创建
** 返回参数说明：
***/
static bool setting_volume_touch_tone_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_volume_touch_tone_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 2, 622, 75,
												  lang_str_get(LAN_TOUCH_TONE),
												  lang_str_get(user_data_get()->audio.key_sound == true ? LAN_ON : LAN_OFF),
												  &click_data,
												  LAYOUT_SETTING_VOLUME_OBJ_TOUCH_TONE_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_OBJ_TOUCH_ID);
	return true;
}

/***
** 日期: 2022-04-29 08:35
** 作者: leo.liu
** 函数作用：获取door铃声状态字符串
** 返回参数说明：
***/
const char *setting_volume_door_tone_status_string_get(int door)
{

	int index = door == 1 ? user_data_get()->audio.door1_tone : door == 2 ? user_data_get()->audio.door2_tone
																		  : user_data_get()->audio.inter_tone;
	if ((index < 1) || (index > 6))
	{
		printf("door1 tone index failed \n");
		return NULL;
	}

	return lang_str_get(LAN_RING1 + index - 1);
}

static void setting_volume_door1_tone_btn_up(lv_obj_t *obj)
{
	lv_obj_t *door1_obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_DOOR1_TONE_ID);
	if (door1_obj == NULL)
	{
		printf("find door1 obj failed \n");
		return;
	}

	user_data_get()->audio.door1_tone++;
	if (user_data_get()->audio.door1_tone > 6)
	{
		user_data_get()->audio.door1_tone = 1;
	}
	lv_obj_set_style_local_value_str(door1_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, setting_volume_door_tone_status_string_get(1));

	user_data_save();

	ringplay_play_form_index(user_data_get()->audio.door1_tone, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, 1);
}
/***
** 日期: 2022-04-29 08:20
** 作者: leo.liu
** 函数作用：door1 铃声按钮创建
** 返回参数说明：
***/
static bool setting_volume_door1_tone_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_volume_door1_tone_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 3, 622, 75,
												  lang_str_get(LAN_DOOR1_TONE),
												  setting_volume_door_tone_status_string_get(1),
												  &click_data,
												  LAYOUT_SETTING_VOLUME_OBJ_DOOR1_TONE_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_OBJ_DOOR1_ID);
	return true;
}

static void setting_volume_door2_tone_btn_up(lv_obj_t *obj)
{
	lv_obj_t *door2_obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_DOOR2_TONE_ID);
	if (door2_obj == NULL)
	{
		printf("find door2 obj failed \n");
		return;
	}

	user_data_get()->audio.door2_tone++;
	if (user_data_get()->audio.door2_tone > 6)
	{
		user_data_get()->audio.door2_tone = 1;
	}
	lv_obj_set_style_local_value_str(door2_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, setting_volume_door_tone_status_string_get(2));

	user_data_save();

	ringplay_play_form_index(user_data_get()->audio.door2_tone, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, 1);
}
/***
** 日期: 2022-04-29 08:20
** 作者: leo.liu
** 函数作用：door2铃声按钮创建
** 返回参数说明：
***/
static bool setting_volume_door2_tone_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_volume_door2_tone_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 4, 622, 75,
												  lang_str_get(LAN_DOOR2_TONE),
												  setting_volume_door_tone_status_string_get(2),
												  &click_data,
												  LAYOUT_SETTING_VOLUME_OBJ_DOOR2_TONE_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_OBJ_DOOR2_ID);
	return true;
}
/***
**   日期:2022-06-18 10:02:47
**   作者: leo.liu
**   函数作用：intercom
**   参数说明:
***/
static void setting_volume_intercom_tone_btn_up(lv_obj_t *obj)
{
	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_INTER_TONE_ID);
	if (obj == NULL)
	{
		LOG_RED("find intercom obj failed \n");
		return;
	}

	user_data_get()->audio.inter_tone++;
	if (user_data_get()->audio.inter_tone > 6)
	{
		user_data_get()->audio.inter_tone = 1;
	}

	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, setting_volume_door_tone_status_string_get(3));

	user_data_save();

	ringplay_play_form_index(user_data_get()->audio.inter_tone, 100, ringplay_intercom_start_default_func, ringplay_intercom_finish_default_func, false, 1);
}

/***
** 日期: 2022-04-29 08:20
** 作者: leo.liu
** 函数作用：intercom铃声按钮创建
** 返回参数说明：
***/
static bool setting_volume_intercom_tone_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_volume_intercom_tone_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 5, 622, 75, lang_str_get(LAN_INTERCOM_RING), setting_volume_door_tone_status_string_get(3), &click_data, LAYOUT_SETTING_VOLUME_OBJ_INTER_TONE_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_OBJ_INTER_ID);
	return true;
}

/*************************************************************************
 * @brief  刷新响铃时间显示
 * @date   2022-12-05 19:46
 * @author xiaoele
 **************************************************************************/
static void setting_volume_ring_time_refresh(void)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_RING_TIME_ID);
	if (obj == NULL)
	{
		LOG_RED("obj not found\n");
		return;
	}

	static char buf[5] = {0};
	memset(buf, 0, sizeof(buf));
	sprintf(buf, "%ds", user_data_get()->audio.ring_time);

	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, (const char *)buf);
}

static void setting_volume_ring_time_click(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	user_data_get()->audio.ring_time += 10;
	if (user_data_get()->audio.ring_time > 60)
	{
		user_data_get()->audio.ring_time = 10;
	}
	user_data_save();

	setting_volume_ring_time_refresh();
}

static bool setting_volume_ring_time_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_volume_ring_time_click);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 6, 622, 75, lang_str_get(LAN_RING_TIME), "10s", &click_data, LAYOUT_SETTING_VOLUME_OBJ_RING_TIME_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_OBJ_TIME_ID);
	setting_volume_ring_time_refresh();
	return true;
}

static void volume_right_obj_selete(int right_obj_flag, lv_obj_t *volume1, lv_obj_t *volume2, lv_obj_t *volume3,
									lv_obj_t *volume4, lv_obj_t *volume5, lv_obj_t *volume6)
{
	lv_obj_t *touch_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_TOUCH_TONE_ID);
	lv_obj_t *door1_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_DOOR1_TONE_ID);
	lv_obj_t *door2_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_DOOR2_TONE_ID);
	lv_obj_t *intercom_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_INTER_TONE_ID);
	lv_obj_t *ring_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_RING_TIME_ID);

	if (right_obj_flag == 0)
	{
		lv_obj_set_state(volume1, LV_STATE_CHECKED);
		lv_obj_set_state(volume2, LV_STATE_DEFAULT);
		lv_obj_set_state(volume3, LV_STATE_DEFAULT);
		lv_obj_set_state(volume4, LV_STATE_DEFAULT);
		lv_obj_set_state(volume5, LV_STATE_DEFAULT);
		lv_obj_set_state(volume6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(touch_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(ring_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	else if (right_obj_flag == 1)
	{
		lv_obj_set_state(volume2, LV_STATE_CHECKED);
		lv_obj_set_state(volume1, LV_STATE_DEFAULT);
		lv_obj_set_state(volume3, LV_STATE_DEFAULT);
		lv_obj_set_state(volume4, LV_STATE_DEFAULT);
		lv_obj_set_state(volume5, LV_STATE_DEFAULT);
		lv_obj_set_state(volume6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(touch_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}
	else if (right_obj_flag == 2)
	{
		lv_obj_set_state(volume3, LV_STATE_CHECKED);
		lv_obj_set_state(volume2, LV_STATE_DEFAULT);
		lv_obj_set_state(volume1, LV_STATE_DEFAULT);
		lv_obj_set_state(volume4, LV_STATE_DEFAULT);
		lv_obj_set_state(volume5, LV_STATE_DEFAULT);
		lv_obj_set_state(volume6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(touch_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}
	else if (right_obj_flag == 3)
	{
		lv_obj_set_state(volume4, LV_STATE_CHECKED);
		lv_obj_set_state(volume2, LV_STATE_DEFAULT);
		lv_obj_set_state(volume3, LV_STATE_DEFAULT);
		lv_obj_set_state(volume1, LV_STATE_DEFAULT);
		lv_obj_set_state(volume5, LV_STATE_DEFAULT);
		lv_obj_set_state(volume6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(intercom_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}
	else if (right_obj_flag == 4)
	{
		lv_obj_set_state(volume5, LV_STATE_CHECKED);
		lv_obj_set_state(volume2, LV_STATE_DEFAULT);
		lv_obj_set_state(volume3, LV_STATE_DEFAULT);
		lv_obj_set_state(volume4, LV_STATE_DEFAULT);
		lv_obj_set_state(volume1, LV_STATE_DEFAULT);
		lv_obj_set_state(volume6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(ring_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(intercom_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}
	else if (right_obj_flag == 5)
	{
		lv_obj_set_state(volume6, LV_STATE_CHECKED);
		lv_obj_set_state(volume2, LV_STATE_DEFAULT);
		lv_obj_set_state(volume3, LV_STATE_DEFAULT);
		lv_obj_set_state(volume4, LV_STATE_DEFAULT);
		lv_obj_set_state(volume5, LV_STATE_DEFAULT);
		lv_obj_set_state(volume1, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(intercom_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(ring_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}
}

static void right_obj_btn_up(int right_obj_flag, lv_obj_t *volume1, lv_obj_t *volume2, lv_obj_t *volume3,
							 lv_obj_t *volume4, lv_obj_t *volume5, lv_obj_t *volume6)
{
	if (right_obj_flag == 0)
	{
		setting_volume_volume_btn_up(volume1);
	}
	else if (right_obj_flag == 1)
	{
		setting_volume_touch_tone_btn_up(volume2);
	}
	else if (right_obj_flag == 2)
	{
		setting_volume_door1_tone_btn_up(volume3);
	}
	else if (right_obj_flag == 3)
	{
		setting_volume_door2_tone_btn_up(volume4);
	}
	else if (right_obj_flag == 4)
	{
		setting_volume_intercom_tone_btn_up(volume5);
	}
	else if (right_obj_flag == 5)
	{
		setting_volume_ring_time_click(volume6);
	}
}

static bool selete_right_flag = false;
static int right_obj_flag = 0;
extern int setting_modules_flag; // 设置界面模块选择标志
static void layout_setting_volume_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *volume1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_ID);
	lv_obj_t *volume2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_TOUCH_ID);
	lv_obj_t *volume3 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_DOOR1_ID);
	lv_obj_t *volume4 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_DOOR2_ID);
	lv_obj_t *volume5 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_INTER_ID);
	lv_obj_t *volume6 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_TIME_ID);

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
		else if (selete_right_flag == true)
		{
			right_obj_flag--;
			if (right_obj_flag < 0)
				right_obj_flag = 5;
			volume_right_obj_selete(right_obj_flag, volume1, volume2, volume3, volume4, volume5, volume6);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if (selete_right_flag == false)
		{
			selete_right_flag = true;
			lv_obj_set_state(volume1, LV_STATE_CHECKED);
		}
		else if (selete_right_flag == true)
		{
			right_obj_btn_up(right_obj_flag, volume1, volume2, volume3, volume4, volume5, volume6);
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
		else if (selete_right_flag == true)
		{
			right_obj_flag++;
			if (right_obj_flag > 5)
				right_obj_flag = 0;
			volume_right_obj_selete(right_obj_flag, volume1, volume2, volume3, volume4, volume5, volume6);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		selete_right_flag = false;
		right_obj_flag = 0;
		lv_obj_set_state(volume6, LV_STATE_DEFAULT);
		lv_obj_set_state(volume2, LV_STATE_DEFAULT);
		lv_obj_set_state(volume3, LV_STATE_DEFAULT);
		lv_obj_set_state(volume4, LV_STATE_DEFAULT);
		lv_obj_set_state(volume5, LV_STATE_DEFAULT);
		lv_obj_set_state(volume1, LV_STATE_DEFAULT);

		lv_obj_t *touch_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_TOUCH_TONE_ID);
		lv_obj_t *door1_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_DOOR1_TONE_ID);
		lv_obj_t *door2_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_DOOR2_TONE_ID);
		lv_obj_t *intercom_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_INTER_TONE_ID);
		lv_obj_t *ring_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_VOLUME_OBJ_RING_TIME_ID);
		lv_obj_set_style_local_value_color(touch_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(intercom_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(ring_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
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

static void LAYOUT_ENTER_FUNC(setting_volume)
{

	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(NULL);

	setting_main_btn_create(1);

	setting_volume_volume_btn_create();
	setting_volume_touch_tone_btn_create();
	setting_volume_door1_tone_btn_create();
	setting_volume_door2_tone_btn_create();
	setting_volume_intercom_tone_btn_create();
	setting_volume_ring_time_create();

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_volume_cb);
}

static void LAYOUT_QUIT_FUNC(setting_volume)
{
	ringplay_play_stop();
	selete_right_flag = false;
	right_obj_flag = 0;
	layout_button_callback_register(NULL);
}

CREATE_LAYOUT(setting_volume);