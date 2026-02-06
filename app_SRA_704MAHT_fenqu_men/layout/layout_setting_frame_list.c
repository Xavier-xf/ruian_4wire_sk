#include "layout_define.h"

#define LAYOUT_SETTING_FRAME_LIST_OBJ_ID_TIME 0X01
#define LAYOUT_SETTING_FRAME_LIST_OBJ_ID_CALENDAR 0X02
#define LAYOUT_SETTING_FRAME_LIST_OBJ_ID_PVIEW 0X03
#define LAYOUT_SETTING_FRAME_LIST_OBJ_ID_DOOR1 0x04
#define LAYOUT_SETTING_FRAME_LIST_OBJ_ID_DOOR2 0X05

#define LAYOUT_SETTING_FRAME_LIST_OBJ_ID_BG1 0X06
#define LAYOUT_SETTING_FRAME_LIST_OBJ_ID_BG2 0X07

extern lv_obj_t *btn_bg_create(int x, int y, int w, int h, int id);

static void setting_frame_list_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_frame));
}

static void setting_frame_list_time_btn_up(lv_obj_t *obj)
{
}
static obj_click_data setting_frame_list_click_data = obj_click_data_up_create(setting_frame_list_time_btn_up);

/***
** 日期: 2022-05-07 08:31
** 作者: leo.liu
** 函数作用：时间
** 返回参数说明：
***/
static void setting_frame_list_time_btn_create(void)
{
	lv_obj_t *bg = btn_bg_create(56, 75, 912, 72, LAYOUT_SETTING_FRAME_LIST_OBJ_ID_BG1);
	lv_obj_set_state(bg, LV_STATE_CHECKED);
	lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56+30, 75, 912-30, 72,
						    lang_str_get(SETTING_FRAME_LANG_ID_TIME),
						    &setting_frame_list_click_data,
						    user_data_get()->display.frame_list & 0x01 ? true : false,
						    4);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_LIST_OBJ_ID_TIME);
}

/***
** 日期: 2022-05-07 08:31
** 作者: leo.liu
** 函数作用：日历
** 返回参数说明：
***/
static void setting_frame_list_calendar_btn_create(void)
{
	lv_obj_t *bg = btn_bg_create(56, 150, 912, 72, LAYOUT_SETTING_FRAME_LIST_OBJ_ID_BG2);
	lv_obj_set_state(bg, LV_STATE_DEFAULT);
	lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56+30, 150, 912-30, 72,
						    lang_str_get(SETTING_FRAME_LANG_ID_CALENDAR),
						    &setting_frame_list_click_data,
						    user_data_get()->display.frame_list & 0x02 ? true : false,
						    4);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_LIST_OBJ_ID_CALENDAR);
}

/***
** 日期: 2022-05-07 08:32
** 作者: leo.liu
** 函数作用：预览
** 返回参数说明：
***/
static void setting_frame_list_playback_btn_create(void)
{
	// lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56, 225, 912, 72,
	// 					    lang_str_get(SETTING_FRAME_LANG_ID_PLAYBACK),
	// 					    &setting_frame_list_click_data,
	// 					    user_data_get()->display.frame_list & 0x04 ? true : false,
	// 					    4);
	// lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_LIST_OBJ_ID_PVIEW);
}

/***
** 日期: 2022-05-07 08:33
** 作者: leo.liu
** 函数作用：door1&cctv1
** 返回参数说明：
***/
static void setting_frame_list_door1_btn_create(void)
{
	// lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56, 300, 912, 72,
	// 					    lang_str_get(SETTING_FRAME_LANG_ID_DOOR1_CCTV1),
	// 					    &setting_frame_list_click_data,
	// 					    user_data_get()->display.frame_list & 0x08 ? true : false,
	// 					    4);
	// lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_LIST_OBJ_ID_DOOR1);
}

/***
** 日期: 2022-05-07 08:33
** 作者: leo.liu
** 函数作用：door2&cctv2
** 返回参数说明：
***/
static void setting_frame_list_door2_btn_create(void)
{
	// lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56, 375, 912, 72,
	// 					    lang_str_get(SETTING_FRAME_LANG_ID_DOOR2_CCTV2),
	// 					    &setting_frame_list_click_data,
	// 					    user_data_get()->display.frame_list & 0x10 ? true : false,
	// 					    4);
	// lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_LIST_OBJ_ID_DOOR2);
}



static bool obj_flag = false;
static void layout_setting_frame_list_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);
	lv_obj_t *bg1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_LIST_OBJ_ID_BG1);
	lv_obj_t *bg2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_LIST_OBJ_ID_BG2);
	lv_obj_t *cb1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_LIST_OBJ_ID_TIME);
	lv_obj_t *cb2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_LIST_OBJ_ID_CALENDAR);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		lv_obj_set_state(bg1, LV_STATE_CHECKED);
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
		obj_flag = false;
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if(obj_flag)
		{
			if(lv_checkbox_is_checked(cb2) == true)
			{
				lv_checkbox_set_checked(cb2, false);
			}
			else
			{
				lv_checkbox_set_checked(cb2, true);
			}
		}
		else
		{
			if(lv_checkbox_is_checked(cb1) == true)
			{
				lv_checkbox_set_checked(cb1, false);
			}
			else
			{
				lv_checkbox_set_checked(cb1, true);
			}
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		lv_obj_set_state(bg2, LV_STATE_CHECKED);
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
		obj_flag = true;
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(setting_frame));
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


static void LAYOUT_ENTER_FUNC(setting_frame_list)
{
	LOG_WHITE("enter \n");
	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(setting_frame_list_cancel_btn_up);

	setting_frame_list_time_btn_create();
	setting_frame_list_calendar_btn_create();
	setting_frame_list_playback_btn_create();
	setting_frame_list_door1_btn_create();
	setting_frame_list_door2_btn_create();

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_frame_list_cb);
}

static void LAYOUT_QUIT_FUNC(setting_frame_list)
{
	obj_flag = false;
	layout_button_callback_register(NULL);
	/***** 退出后统一保存 *****/
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_LIST_OBJ_ID_TIME);
	int data = user_data_get()->display.frame_list;
	if (lv_checkbox_get_state(obj) == LV_BTN_STATE_CHECKED_RELEASED)
	{
		data |= 0x01;
	}
	else
	{
		data &= 0x1E;
	}

	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_LIST_OBJ_ID_CALENDAR);
	if (lv_checkbox_get_state(obj) == LV_BTN_STATE_CHECKED_RELEASED)
	{
		data |= 0x02;
	}
	else
	{
		data &= 0x1D;
	}

	// obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_LIST_OBJ_ID_PVIEW);
	// if (lv_checkbox_get_state(obj) == LV_BTN_STATE_CHECKED_RELEASED)
	// {
	// 	data |= 0x04;
	// }
	// else
	// {
	// 	data &= 0x1B;
	// }

	// obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_LIST_OBJ_ID_DOOR1);
	// if (lv_checkbox_get_state(obj) == LV_BTN_STATE_CHECKED_RELEASED)
	// {
	// 	data |= 0x08;
	// }
	// else
	// {
	// 	data &= 0x17;
	// }

	// obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_LIST_OBJ_ID_DOOR2);
	// if (lv_checkbox_get_state(obj) == LV_BTN_STATE_CHECKED_RELEASED)
	// {
	// 	data |= 0x10;
	// }
	// else
	// {
	// 	data &= 0x0F;
	// }

	user_data_get()->display.frame_list = data;
	user_data_save();
}

CREATE_LAYOUT(setting_frame_list);
