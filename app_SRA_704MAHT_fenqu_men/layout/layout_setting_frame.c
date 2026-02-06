#include "layout_define.h"

#define LAYOUT_SETTING_FRAME_OBJ_ID_LCD_OFF 0X01
#define LAYOUT_SETTING_FRAME_OBJ_ID_OPEN_FRAME 0X02
#define LAYOUT_SETTING_FRAME_OBJ_ID_CONT 0X03

#define LAYOUT_SETTING_FRAME_OBJ_ID_BG1 0X20
#define LAYOUT_SETTING_FRAME_OBJ_ID_BG2 0X21
#define LAYOUT_SETTING_FRAME_OBJ_ID_BG3 0X22
#define LAYOUT_SETTING_FRAME_OBJ_ID_BG4 0X23
#define LAYOUT_SETTING_FRAME_OBJ_ID_BG5 0X24
#define LAYOUT_SETTING_FRAME_OBJ_ID_BG6 0X25

static void setting_frame_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_display));
}

static void setting_frame_lcd_off_btn_up(lv_obj_t *obj)
{
	lv_checkbox_set_checked(obj, true);
	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_OPEN_FRAME);
	lv_checkbox_set_checked(obj, false);

	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_CONT);
	lv_obj_set_hidden(obj, true);

	user_data_get()->display.standby_mode = 0;
	user_data_save();
}

lv_obj_t *btn_bg_create(int x, int y, int w, int h, int id)
{
	lv_obj_t *bg = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(bg, w, h);
	lv_obj_set_pos(bg, x, y);
	lv_obj_set_id(bg, id);
	lv_obj_set_style_local_bg_opa(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_bg_opa(bg, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_style_local_bg_color(bg, LV_BTN_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0x5b5b5b));
	lv_obj_set_style_local_bg_color(bg, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_border_width(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
	lv_obj_set_style_local_border_color(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x32, 0x32, 0x37));
	lv_obj_set_style_local_border_side(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_BORDER_SIDE_BOTTOM);
	return bg;
}
/***
** 日期: 2022-05-06 15:39
** 作者: leo.liu
** 函数作用：创建lcd  off 按钮
** 返回参数说明：
***/
static void setting_frame_lcd_off_btn_create(void)
{
	lv_obj_set_state(btn_bg_create(55, 77, 888, 77, LAYOUT_SETTING_FRAME_OBJ_ID_BG1), LV_STATE_CHECKED);
	static obj_click_data click_data = obj_click_data_up_create(setting_frame_lcd_off_btn_up);
	lv_obj_t *obj = setting_sub_btn_base_create(NULL, 55 + 30, 77, 888-30, 77,
												lang_str_get(SETTING_DISPLAY_LANG_ID_LCD_OFF),
												&click_data,
												user_data_get()->display.standby_mode == 0 ? true : false,
												2);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_OBJ_ID_LCD_OFF);
}

static void setting_frame_open_frame_btn_up(lv_obj_t *obj)
{
	lv_checkbox_set_checked(obj, true);
	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_LCD_OFF);
	lv_checkbox_set_checked(obj, false);

	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_CONT);
	lv_obj_set_hidden(obj, false);

	user_data_get()->display.standby_mode = 1;
	user_data_save();
}

static void setting_open_frame_btn_create(void)
{
	btn_bg_create(55, 149, 888, 68, LAYOUT_SETTING_FRAME_OBJ_ID_BG2);
	static obj_click_data click_data = obj_click_data_up_create(setting_frame_open_frame_btn_up);
	lv_obj_t *obj = setting_sub_btn_base_create(NULL, 55 + 30, 149, 888-30, 68,
												lang_str_get(SETTING_DISPLAY_LANG_ID_OPEN_FRAME),
												&click_data,
												user_data_get()->display.standby_mode == 0 ? false : true,
												2);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_OBJ_ID_OPEN_FRAME);
}

/***
** 日期: 2022-05-05 16:23
** 作者: leo.liu
** 函数作用：frame设置的容器
** 返回参数说明：
***/
static lv_obj_t *setting_frame_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	if (cont == NULL)
	{
		printf("motion detect setting cont create failed \n");
		return NULL;
	}

	lv_obj_set_id(cont, LAYOUT_SETTING_FRAME_OBJ_ID_CONT);
	lv_obj_set_pos(cont, 124, 221);
	lv_obj_set_size(cont, 820, 356);

	lv_obj_set_style_local_bg_color(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_bg_opa(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);

	lv_obj_set_hidden(cont, user_data_get()->display.standby_mode == 0 ? true : false);
	return cont;
}

static const char *setting_open_frame_time_string_get(void)
{
	if (user_data_get()->display.frame_time_en == 0)
	{
		return lang_str_get(SETTING_FRAME_LANG_ID_ALWAYS);
	}
	else
	{
		static char string[12] = {0};
		int s_hour = user_data_get()->display.frame_time_start / 60;
		int s_min = user_data_get()->display.frame_time_start % 60;
		int e_hour = user_data_get()->display.frame_time_end / 60;
		int e_min = user_data_get()->display.frame_time_end % 60;
		sprintf(string, "%02d:%02d-%02d:%02d", s_hour, s_min, e_hour, e_min);
		return string;
	}
}

static void setting_open_frame_time_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_frame_time));
}
/***
** 日期: 2022-05-06 16:24
** 作者: leo.liu
** 函数作用：设置帧时间按钮创建
** 返回参数说明：
***/
static void setting_open_frame_time_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_open_frame_time_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(parent, 0, 0, lv_obj_get_width(parent), 68,
												  lang_str_get(SETTING_FRAME_LANG_ID_OPEN_FRAME_TIME),
												  NULL,
												  &click_data,
												  0);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_OBJ_ID_BG3);
	lv_obj_set_hidden(obj, true);
}

static const char *setting_night_mode_string_get(void)
{
	return lang_str_get(user_data_get()->display.night_mode == true ? LAN_ON : LAN_OFF);
}

static void setting_night_mode_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_night_mode));
}
/***
** 日期: 2022-05-06 16:24
** 作者: leo.liu
** 函数作用：设置夜间模式
** 返回参数说明：
***/
static void setting_night_mode_btn_create(lv_obj_t *parent)
{

	static obj_click_data click_data = obj_click_data_up_create(setting_night_mode_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(parent, 0, 68, lv_obj_get_width(parent), 68,
												  lang_str_get(SETTING_FRAME_LANG_ID_NIGHT_MODE),
												  NULL,
												  &click_data,
												  0);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_OBJ_ID_BG4);
	lv_obj_set_hidden(obj, true);
}

static const char *setting_frame_list_string_get(void)
{
	static char buffer[4] = {0};

	// int data = user_data_get()->display.frame_list;
	// int count = 0;
	// for (int i = 0; i < 5; i++)
	// {
	// 	if (data & (0x01 << i))
	// 	{
	// 		count++;
	// 	}
	// }
	// sprintf(buffer, "%d/5", count);
	return buffer;
}
static void setting_frame_list_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_frame_list));
}
/***
** 日期: 2022-05-06 16:24
** 作者: leo.liu
** 函数作用：帧列表按钮创建
** 返回参数说明：
***/
static void setting_frame_list_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_frame_list_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(parent, 0, 0, lv_obj_get_width(parent), 68,
												  lang_str_get(SETTING_FRAME_LANG_ID_LIST_OF_DISPLAY),
												  setting_frame_list_string_get(),
												  &click_data,
												  0);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_OBJ_ID_BG5);
}

static const char *setting_frame_background_string_get(void)
{
	return lang_str_get(user_data_get()->display.frame_background == true ? SETTING_FRAME_LANG_ID_BASIC_IMAGE : SETTING_FRAME_LANG_ID_NO_BACKGROUND_IMAGE);
}

static void setting_frame_background_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_background));
}
/***
** 日期: 2022-05-06 16:24
** 作者: leo.liu
** 函数作用：帧背景显示
** 返回参数说明：
***/
static void setting_frame_background_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_frame_background_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(parent, 0, 68, lv_obj_get_width(parent), 68,
												  lang_str_get(SETTING_FRAME_LANG_ID_IMAGE_OF_BACKGROUND),
												  setting_frame_background_string_get(),
												  &click_data,
												  0);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_OBJ_ID_BG6);
}

static void obj_bg_color_display(int flag)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_CONT);
	lv_obj_t *bg1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_BG1);
	lv_obj_t *bg2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_BG2);
	// lv_obj_t *bg3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_OBJ_ID_BG3);
	// lv_obj_t *bg4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_OBJ_ID_BG4);
	lv_obj_t *bg5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_OBJ_ID_BG5);
	lv_obj_t *bg6 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_OBJ_ID_BG6);

	if (flag == 0)
	{
		lv_obj_set_state(bg6, LV_STATE_DEFAULT);
		lv_obj_set_state(bg1, LV_STATE_CHECKED);
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
	}
	else if (flag == 1)
	{
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
		lv_obj_set_state(bg2, LV_STATE_CHECKED);
		lv_obj_set_state(bg5, LV_STATE_DEFAULT);
	}
	// else if (flag == 2)
	// {
	// 	lv_obj_set_state(bg2, LV_STATE_DEFAULT);
	// 	lv_obj_set_state(bg3, LV_STATE_CHECKED);
	// 	lv_obj_set_state(bg4, LV_STATE_DEFAULT);
	// }
	// else if (flag == 3)
	// {
	// 	lv_obj_set_state(bg3, LV_STATE_DEFAULT);
	// 	lv_obj_set_state(bg4, LV_STATE_CHECKED);
	// 	lv_obj_set_state(bg5, LV_STATE_DEFAULT);
	// }
	else if (flag == 2)
	{
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
		lv_obj_set_state(bg5, LV_STATE_CHECKED);
		lv_obj_set_state(bg6, LV_STATE_DEFAULT);
	}
	else if (flag == 3)
	{
		lv_obj_set_state(bg5, LV_STATE_DEFAULT);
		lv_obj_set_state(bg6, LV_STATE_CHECKED);
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
	}
}

static void obj_btn_up(int flag)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_LCD_OFF);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_OPEN_FRAME);
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_CONT);
	lv_obj_t *bg3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_OBJ_ID_BG3);
	lv_obj_t *bg4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_OBJ_ID_BG4);
	lv_obj_t *bg5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_OBJ_ID_BG5);
	lv_obj_t *bg6 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_OBJ_ID_BG6);
	if (flag == 0)
	{
		setting_frame_lcd_off_btn_up(obj1);
	}
	else if (flag == 1)
	{
		setting_frame_open_frame_btn_up(obj2);
	}
	// else if (flag == 2)
	// {
	// 	setting_open_frame_time_btn_up(bg3);
	// }
	// else if (flag == 3)
	// {
	// 	setting_night_mode_btn_up(bg4);
	// }
	else if (flag == 2)
	{
		setting_frame_list_btn_up(bg5);
	}
	else if (flag == 3)
	{
		setting_frame_background_btn_up(bg6);
	}
}

static int obj_flag = 0;
static void layout_setting_standby_mode_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_OBJ_ID_CONT);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		obj_flag--;
		if (lv_obj_get_hidden(cont) == true)
		{
			if (obj_flag < 0)
				obj_flag = 1;
			obj_bg_color_display(obj_flag);
		}
		else
		{
			if (obj_flag < 0)
				obj_flag = 3;
			obj_bg_color_display(obj_flag);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		obj_btn_up(obj_flag);
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		obj_flag++;
		if (lv_obj_get_hidden(cont) == true)
		{
			if (obj_flag > 1)
				obj_flag = 0;
			obj_bg_color_display(obj_flag);
		}
		else
		{
			if (obj_flag > 3)
				obj_flag = 0;
			obj_bg_color_display(obj_flag);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(setting_display));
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
static void LAYOUT_ENTER_FUNC(setting_frame)
{
	LOG_WHITE("enter \n");
	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(setting_frame_cancel_btn_up);

	setting_frame_lcd_off_btn_create();
	setting_open_frame_btn_create();

	lv_obj_t *cont = setting_frame_cont_create();
	setting_open_frame_time_btn_create(cont);
	setting_night_mode_btn_create(cont);
	setting_frame_list_btn_create(cont);
	setting_frame_background_btn_create(cont);

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_standby_mode_cb);
}

static void LAYOUT_QUIT_FUNC(setting_frame)
{
	obj_flag = 0;
	layout_button_callback_register(NULL);
}

CREATE_LAYOUT(setting_frame);