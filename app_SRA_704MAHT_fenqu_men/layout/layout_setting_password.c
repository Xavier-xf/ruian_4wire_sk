#include "layout_define.h"


#define SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_CONT 0X01
#define SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_TXT 0X02
#define SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_NUM 0X03

#define SETTING_PASSWORD_OBJ_ID_INPUT_NEW_PASSWORD_CONT 0X04

#define SETTING_PASSWORD_OBJ_ID_MSG_CONT 0X05
#define SETTING_PASSWORD_OBJ_ID_APPLE_BTN 0X06
#define SETTING_PASSWORD_OBJ_ID_KEYBOARD 0X10

#define SETTING_PASSWORD_OBJ_ID_BTN1 0X40
#define SETTING_PASSWORD_OBJ_ID_BTN2 0X41
#define SETTING_PASSWORD_OBJ_ID_BTN3 0X42
#define SETTING_PASSWORD_OBJ_ID_BTN4 0X43
#define SETTING_PASSWORD_OBJ_ID_BTN5 0X44
#define SETTING_PASSWORD_OBJ_ID_BTN6 0X45
#define SETTING_PASSWORD_OBJ_ID_BTN7 0X46
#define SETTING_PASSWORD_OBJ_ID_BTN8 0X47
#define SETTING_PASSWORD_OBJ_ID_BTN9 0X48
#define SETTING_PASSWORD_OBJ_ID_BTN10 0X49
#define SETTING_PASSWORD_OBJ_ID_BTN11 0X50

static int obj_flag = 0;
static int keyboard_flag = 0;
static const char *obj_char(int flag);

static void setting_password_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_etc));
}
/***
** 日期: 2022-05-07 13:43
** 作者: leo.liu
** 函数作用：创建返回按钮
** 返回参数说明：
***/
static void setting_password_cancel_btn_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_pos(obj, 20, 20);
	lv_obj_set_size(obj, 78, 78);

	static rom_bin_info img = rom_bin_info_get(ROM_UI_02_BTN_BTN_BOTTOM_CANCEL_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);

	static obj_click_data click_data = obj_click_data_up_create(setting_password_cancel_btn_up);
	obj_click_event_listen(obj, &click_data);
}

/***
** 日期: 2022-05-09 11:54
** 作者: leo.liu
** 函数作用：复位输入框
** 返回参数说明：
***/
static void setting_password_not_match_task(lv_task_t *task_t)
{
	lv_obj_t *label = (lv_obj_t *)task_t->user_data;
	lv_label_set_text(label, lang_str_get(SETTING_PASSWORD_LANG_ID_ENTER_PWD));
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_CONT);
	setting_password_input_reset(parent, 4);

	lv_task_del(task_t);
}

/***
** 日期: 2022-05-09 15:19
** 作者: leo.liu
** 函数作用：检测密码是否很简单
** 返回参数说明：
***/
static int setting_password_check_passowrd_easy(lv_obj_t *parent)
{
	char easy_password[3][5] = {{"0000"}, {"1234"}, {"4321"}};
	char buffer[10] = {0};
	memset(buffer, 0, sizeof(buffer));
	setting_password_get_string(parent, buffer);

	char first_num[5] = {0};
	char second_num[5] = {0};
	strncpy(first_num, buffer, 4);
	strncpy(second_num, buffer + 4, 4);

	for (int i = 0; i < 3; i++)
	{
		if (strncmp(easy_password[i], buffer, 4) == 0)
		{
			return 1;
		}
	}

	if (first_num == second_num)
	{
		return 2;
	}

	return 0;
}

/***
** 日期: 2022-05-09 14:16
** 作者: leo.liu
** 函数作用：输入新密码按键事件
** 返回参数说明：
***/
static void setting_password_keyborad_new_password_btn_up(lv_obj_t *obj, lv_event_t ev)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_INPUT_NEW_PASSWORD_CONT);
	if (parent == NULL)
	{
		return;
	}

	if (ev != LV_EVENT_VALUE_CHANGED)
	{
		return;
	}

	const char *txt = lv_btnmatrix_get_active_btn_text(obj);
	if (txt[0] == ' ')
	{
		setting_password_del_string(parent, 8);
		if (setting_password_edit_index_get(parent) == 7)
		{
			lv_obj_t *btn = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_APPLE_BTN);
			lv_obj_set_state(btn, LV_STATE_DISABLED);
		}
	}
	else if (setting_password_input_string(parent, txt, 8) == true)
	{
		if ((setting_password_edit_index_get(parent) == 8))
		{
			int pwd_type = setting_password_check_passowrd_easy(parent);
			if (pwd_type == 0)
			{
				lv_obj_t *btn = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_APPLE_BTN);
				lv_obj_set_state(btn, LV_STATE_DEFAULT);
			}
			else if (pwd_type == 1)
			{
				msg_toast(lang_str_get(THE_PWD_TOO_SIMPLE), 1, 0, 0);
			}
			else
			{
				msg_toast(lang_str_get(THE_PWD_NOT_MATCH), 2, 0, 0);
			}
		}
	}
}

static void setting_password_keyborad_new_password(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_INPUT_NEW_PASSWORD_CONT);
	if (parent == NULL)
	{
		return;
	}

	const char *txt = obj_char(obj_flag);
	if (txt[0] == ' ')
	{
		setting_password_del_string(parent, 8);
		if (setting_password_edit_index_get(parent) == 7)
		{
			lv_obj_t *btn = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_APPLE_BTN);
			lv_obj_set_state(btn, LV_STATE_DISABLED);
		}
	}
	else if (setting_password_input_string(parent, txt, 8) == true)
	{
		if ((setting_password_edit_index_get(parent) == 8))
		{
			int pwd_type = setting_password_check_passowrd_easy(parent);
			if (pwd_type == 0)
			{
				keyboard_flag = 2;
				lv_obj_t *btn = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_APPLE_BTN);
				lv_obj_set_state(btn, LV_STATE_DEFAULT);
			}
			else if (pwd_type == 1)
			{
				msg_toast(lang_str_get(THE_PWD_TOO_SIMPLE), 1, 0, 0);
			}
			else
			{
				msg_toast(lang_str_get(THE_PWD_NOT_MATCH), 2, 0, 0);
			}
		}
	}
}

/***
** 日期: 2022-05-09 11:55
** 作者: leo.liu
** 函数作用：输入键盘事件
** 返回参数说明：
***/
static void setting_password_keyboard_enter_password_btn_up(lv_obj_t *obj, lv_event_t ev)//hlf:
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_CONT);
	if (parent == NULL)
	{
		return;
	}

	if (ev != LV_EVENT_VALUE_CHANGED)
	{
		return;
	}

	const char *txt = lv_btnmatrix_get_active_btn_text(obj);
	
	if (txt[0] == ' ')//
	{
		setting_password_del_string(parent, 4);
	}
	else if (setting_password_input_string(parent, txt, 4) == true)
	{
		if (setting_password_edit_index_get(parent) == 4)
		{
			char buffer[5] = {0};
			setting_password_get_string(parent, buffer);
			LOG_WHITE("input:%s, password:%c%c%c%c \n", buffer, user_data_get()->etc.password[0], user_data_get()->etc.password[1], user_data_get()->etc.password[2], user_data_get()->etc.password[3]);

			if (strncmp(buffer, user_data_get()->etc.password, 4) == 0)
			{
				LOG_GREEN("input password success ! \n");
				lv_obj_t *new_parent = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_INPUT_NEW_PASSWORD_CONT);
				lv_obj_set_hidden(parent, true);
				lv_obj_set_hidden(new_parent, false);

				obj_click_data *click_data = (obj_click_data *)obj->clict_data;
				click_data->anything_func = setting_password_keyborad_new_password_btn_up;
				setting_password_input_reset(new_parent, 8);

				lv_obj_t *btn = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_APPLE_BTN);
				lv_obj_set_state(btn, LV_STATE_DISABLED);
				lv_obj_set_hidden(btn, false);
			}
			else
			{
				LOG_RED("input password failed ! \n");
				msg_toast(lang_str_get(SETTING_PASSWORD_LANG_ID_PWD_NOT_MATCH), 2, 0, 0);
				lv_obj_t *label = lv_obj_get_child_form_id(parent, SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_TXT);
				lv_label_set_text(label, lang_str_get(SETTING_PASSWORD_LANG_ID_PWD_NOT_MATCH));
				lv_layout_task_create(setting_password_not_match_task, 1000, LV_TASK_PRIO_MID, label);
			}
		}
	}
}

static const char *obj_char(int flag)
{
	if(obj_flag == 0)
	{
		const char *txt = "1";
		return txt;
	}
	else if(obj_flag == 1)
	{
		const char *txt = "2";
		return txt;
	}
	else if(obj_flag == 2)
	{
		const char *txt = "3";
		return txt;
	}
	else if(obj_flag == 3)
	{
		const char *txt = "4";
		return txt;
	}
	else if(obj_flag == 4)
	{
		const char *txt = "5";
		return txt;
	}
	else if(obj_flag == 5)
	{
		const char *txt = "6";
		return txt;
	}
	else if(obj_flag == 6)
	{
		const char *txt = "7";
		return txt;
	}
	else if(obj_flag == 7)
	{
		const char *txt = "8";
		return txt;
	}
	else if(obj_flag == 8)
	{
		const char *txt = "9";
		return txt;
	}
	else if(obj_flag == 9)
	{
		const char *txt = "0";
		return txt;
	}
	else if(obj_flag == 10)
	{
		const char *txt = " ";
		return txt;
	}
	return " ";
}
static void setting_password_keyboard_enter_password(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_CONT);
	if (parent == NULL)
	{
		return;
	}
	const char *txt = obj_char(obj_flag);
	if (txt[0] == ' ')
	{
		setting_password_del_string(parent, 4);
	}
	else if (setting_password_input_string(parent, txt, 4) == true)
	{
		if (setting_password_edit_index_get(parent) == 4)
		{
			char buffer[5] = {0};
			setting_password_get_string(parent, buffer);
			LOG_WHITE("input:%s, password:%c%c%c%c \n", buffer, user_data_get()->etc.password[0], user_data_get()->etc.password[1], user_data_get()->etc.password[2], user_data_get()->etc.password[3]);

			if (strncmp(buffer, user_data_get()->etc.password, 4) == 0)
			{
				LOG_GREEN("input password success ! \n");
				lv_obj_t *new_parent = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_INPUT_NEW_PASSWORD_CONT);
				lv_obj_set_hidden(parent, true);
				lv_obj_set_hidden(new_parent, false);

				obj_click_data *click_data = (obj_click_data *)obj->clict_data;
				click_data->anything_func = setting_password_keyborad_new_password_btn_up;
				keyboard_flag = 1;
				setting_password_input_reset(new_parent, 8);

				lv_obj_t *btn = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_APPLE_BTN);
				lv_obj_set_state(btn, LV_STATE_DISABLED);
				lv_obj_set_hidden(btn, true);//hlf:false
			}
			else
			{
				LOG_RED("input password failed ! \n");
				msg_toast(lang_str_get(SETTING_PASSWORD_LANG_ID_PWD_NOT_MATCH), 2, 0, 0);
				lv_obj_t *label = lv_obj_get_child_form_id(parent, SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_TXT);
				lv_label_set_text(label, lang_str_get(SETTING_PASSWORD_LANG_ID_PWD_NOT_MATCH));
				lv_layout_task_create(setting_password_not_match_task, 1000, LV_TASK_PRIO_MID, label);
			}
		}
	}
}
/***
** 日期: 2022-05-07 14:05
** 作者: leo.liu
** 函数作用：数字键盘创建
** 返回参数说明：
***/
static void setting_password_keyboard_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_anything_create(setting_password_keyboard_enter_password_btn_up);

	click_data.anything_func = setting_password_keyboard_enter_password_btn_up;
	lv_obj_t *kb = setting_passowrd_num_keyboard_create(NULL, 152, 80, 302, 420, &click_data);
	lv_obj_set_id(kb, SETTING_PASSWORD_OBJ_ID_KEYBOARD);
}

/***
** 日期: 2022-05-07 16:04
** 作者: leo.liu
** 函数作用：创建输入密码容器
** 返回参数说明：
***/
static void setting_password_enter_pwd_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_CONT);

	lv_obj_set_size(cont, 312, 167);
	lv_obj_align(cont, NULL, LV_ALIGN_IN_RIGHT_MID, -80, 0);

	lv_obj_t *obj = lv_label_create(cont, NULL);
	lv_obj_set_id(obj, SETTING_PASSWORD_OBJ_ID_ENTER_PASSWORD_TXT);
	lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
	lv_obj_set_pos(obj, 0, 0);
	lv_obj_set_size(obj, 312, 56);
	lv_label_set_align(obj, LV_LABEL_ALIGN_CENTER);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_label_set_text(obj, lang_str_get(SETTING_PASSWORD_LANG_ID_ENTER_PWD));
	setting_password_input_label_create(cont, 0, 91, 1);
}

/***
** 日期: 2022-05-09 11:59
** 作者: leo.liu
** 函数作用：输入新密码
** 返回参数说明：
***/
static void setting_password_input_new_pwd_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, SETTING_PASSWORD_OBJ_ID_INPUT_NEW_PASSWORD_CONT);

	lv_obj_set_size(cont, 400, 388);
	lv_obj_align(cont, NULL, LV_ALIGN_IN_RIGHT_MID, -80, -20);
	lv_obj_set_hidden(cont, true);

	lv_obj_t *obj = lv_obj_create(cont, NULL);
	lv_obj_set_pos(obj, 0, 0);
	lv_obj_set_size(obj, 400, 56);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_IN_TOP_LEFT);
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_PASSWORD_LANG_ID_PWD_RESET));

	obj = lv_obj_create(cont, obj);
	lv_obj_set_x(obj, 80);
	lv_obj_set_y(obj, 44);
	lv_obj_set_height(obj, 40);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(20));
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_PASSWORD_LANG_ID_NEW_PWD));

	obj = lv_obj_create(cont, obj);
	lv_obj_set_x(obj, 80);
	lv_obj_set_y(obj, 254);
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_PASSWORD_LANG_ID_CONFIRM_PWD));

	setting_password_input_label_create(cont, 0, 142, 2);
}

/***
** 日期: 2022-05-09 14:29
** 作者: leo.liu
** 函数作用：创建一个满屏容器
** 返回参数说明：
***/
static void setting_password_msg_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_pos(cont, 0, 0);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	lv_obj_set_style_local_bg_opa(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));

	lv_obj_set_id(cont, SETTING_PASSWORD_OBJ_ID_MSG_CONT);
	lv_obj_set_hidden(cont, true);

	lv_obj_t *obj = lv_obj_create(cont, NULL);
	lv_obj_set_pos(obj, 366, 321);
	lv_obj_set_size(obj, 550, 160);
	lv_obj_align(obj, cont, LV_ALIGN_CENTER, 0, 0);

	lv_obj_set_style_local_radius(obj, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, 10);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	lv_obj_set_style_local_value_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_PASSWORD_LANG_ID_PWD_NOT_MATCH));
}

static void lv_setting_password_msg_task(lv_task_t *task_t)
{
	lv_obj_t *cont = (lv_obj_t *)task_t->user_data;
	lv_obj_set_hidden(cont, true);
	lv_task_del(task_t);
}

static void setting_password_apple_btn_up(lv_obj_t *obj)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_MSG_CONT);
	if (lv_obj_get_hidden(cont) == false)
	{
		return;
	}

	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_INPUT_NEW_PASSWORD_CONT);
	if (parent == NULL)
	{
		return;
	}

	if (setting_password_edit_index_get(parent) == 8)
	{
		char buffer[10] = {0};
		setting_password_get_string(parent, buffer);
		if (strncmp(&buffer[0], &buffer[4], 4) == 0)
		{
			strncpy(user_data_get()->etc.password, buffer, 4);
			user_data_save();
			goto_layout(pLAYOUT(setting_etc));
		}
		else
		{
			lv_obj_set_hidden(cont, false);
			lv_layout_task_create(lv_setting_password_msg_task, 1000, LV_TASK_PRIO_MID, cont);
		}
	}
}
/***
** 日期: 2022-05-09 14:42
** 作者: leo.liu
** 函数作用：创建应用按钮
** 返回参数说明：
***/
static void setting_password_apply_btn_create(void)
{
	lv_obj_t *btn = lv_btn_create(lv_scr_act(), NULL);
	lv_obj_set_id(btn, SETTING_PASSWORD_OBJ_ID_APPLE_BTN);
	lv_obj_set_size(btn, LV_HOR_RES_MAX, 75);
	lv_obj_align(btn, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, 0);
	lv_obj_set_hidden(btn, true);

	static obj_click_data click_data = obj_click_data_up_create(setting_password_apple_btn_up);
	obj_click_event_listen(btn, &click_data);

	lv_obj_set_style_local_bg_color(btn, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	lv_obj_set_style_local_bg_color(btn, LV_BTN_PART_MAIN, LV_STATE_DISABLED, lv_color_hex(0x584C36));
	lv_obj_set_style_local_bg_color(btn, LV_BTN_PART_MAIN, LV_STATE_PRESSED, lv_color_hex(0xEBD1A1));

	lv_obj_set_style_local_value_font(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_align(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	lv_obj_set_style_local_value_color(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));
	lv_obj_set_style_local_value_color(btn, LV_OBJ_PART_MAIN, LV_STATE_DISABLED, lv_color_hex(0x888888));
	lv_obj_set_style_local_value_str(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_PASSWORD_LANG_ID_APPLE));

	lv_obj_set_state(btn, LV_STATE_DISABLED);
}

static lv_obj_t *btn_outline_create(lv_obj_t *parent, int x, int y, int obj_id)
{
	lv_obj_t *btn1 = lv_obj_create(parent, NULL);
	lv_obj_set_size(btn1, 84, 84);
	lv_obj_set_pos(btn1, x, y);
	lv_obj_set_id(btn1, obj_id);
	lv_obj_set_style_local_radius(btn1, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, 60);
	
	lv_obj_set_style_local_border_width(btn1, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, 2);//kb->child_ll.head
	lv_obj_set_style_local_border_opa(btn1, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_style_local_border_opa(btn1, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_border_color(btn1, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(THEME_COLOR));
	// lv_obj_set_state(btn1, LV_STATE_CHECKED);
	return btn1;
}

void get_keyboard_btn(lv_obj_t *kb)
{
	lv_obj_set_state(btn_outline_create(kb, 3, 5, SETTING_PASSWORD_OBJ_ID_BTN1), LV_STATE_CHECKED);
	btn_outline_create(kb, 3+82+24, 5, SETTING_PASSWORD_OBJ_ID_BTN2);
	btn_outline_create(kb, 3+(82*2)+(24*2), 5, SETTING_PASSWORD_OBJ_ID_BTN3);

	btn_outline_create(kb, 3, 5+84+24, SETTING_PASSWORD_OBJ_ID_BTN4);
	btn_outline_create(kb, 3+82+24, 5+84+24, SETTING_PASSWORD_OBJ_ID_BTN5);
	btn_outline_create(kb, 3+(82*2)+(24*2), 5+84+24, SETTING_PASSWORD_OBJ_ID_BTN6);

	btn_outline_create(kb, 3, 10+(82*2)+(24*2), SETTING_PASSWORD_OBJ_ID_BTN7);
	btn_outline_create(kb, 3+82+24, 10+(82*2)+(24*2), SETTING_PASSWORD_OBJ_ID_BTN8);
	btn_outline_create(kb, 3+(82*2)+(24*2), 10+(82*2)+(24*2), SETTING_PASSWORD_OBJ_ID_BTN9);
	
	btn_outline_create(kb, 3+82+24, 13+(82*3)+(24*3), SETTING_PASSWORD_OBJ_ID_BTN10);
	btn_outline_create(kb, 3+(82*2)+(24*2), 13+(82*3)+(24*3), SETTING_PASSWORD_OBJ_ID_BTN11);
}

static void keyboard_outline_display(int flag)
{
	lv_obj_t *kb = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_KEYBOARD);
	lv_obj_t *btn1 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN1);
	lv_obj_t *btn2 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN2);
	lv_obj_t *btn3 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN3);
	lv_obj_t *btn4 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN4);
	lv_obj_t *btn5 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN5);
	lv_obj_t *btn6 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN6);
	lv_obj_t *btn7 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN7);
	lv_obj_t *btn8 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN8);
	lv_obj_t *btn9 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN9);
	lv_obj_t *btn10 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN10);
	lv_obj_t *btn11 = lv_obj_get_child_form_id(kb, SETTING_PASSWORD_OBJ_ID_BTN11);

	lv_obj_set_state(btn1, LV_STATE_DEFAULT);
	lv_obj_set_state(btn2, LV_STATE_DEFAULT);
	lv_obj_set_state(btn3, LV_STATE_DEFAULT);
	lv_obj_set_state(btn4, LV_STATE_DEFAULT);
	lv_obj_set_state(btn5, LV_STATE_DEFAULT);
	lv_obj_set_state(btn6, LV_STATE_DEFAULT);
	lv_obj_set_state(btn7, LV_STATE_DEFAULT);
	lv_obj_set_state(btn8, LV_STATE_DEFAULT);
	lv_obj_set_state(btn9, LV_STATE_DEFAULT);
	lv_obj_set_state(btn10, LV_STATE_DEFAULT);
	lv_obj_set_state(btn11, LV_STATE_DEFAULT);
	if(flag == 0)
		lv_obj_set_state(btn1, LV_STATE_CHECKED);
	else if(flag == 1)
		lv_obj_set_state(btn2, LV_STATE_CHECKED);
	else if(flag == 2)
		lv_obj_set_state(btn3, LV_STATE_CHECKED);
	else if(flag == 3)
		lv_obj_set_state(btn4, LV_STATE_CHECKED);
	else if(flag == 4)
		lv_obj_set_state(btn5, LV_STATE_CHECKED);
	else if(flag == 5)
		lv_obj_set_state(btn6, LV_STATE_CHECKED);
	else if(flag == 6)
		lv_obj_set_state(btn7, LV_STATE_CHECKED);
	else if(flag == 7)
		lv_obj_set_state(btn8, LV_STATE_CHECKED);
	else if(flag == 8)
		lv_obj_set_state(btn9, LV_STATE_CHECKED);
	else if(flag == 9)
		lv_obj_set_state(btn10, LV_STATE_CHECKED);
	else if(flag == 10)
		lv_obj_set_state(btn11, LV_STATE_CHECKED);
}

static void obj_btn_up()
{
	lv_obj_t *kb = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_KEYBOARD);
	lv_obj_t *btn = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_APPLE_BTN);
	if(keyboard_flag == 0)
		setting_password_keyboard_enter_password(kb);
	else if(keyboard_flag == 1)
		setting_password_keyborad_new_password(kb);
	else if(keyboard_flag == 2)
		setting_password_apple_btn_up(btn);
}

static void layout_setting_id_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
        obj_flag--;
        if(obj_flag < 0)
            obj_flag = 10;
        keyboard_outline_display(obj_flag);
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
        obj_btn_up();
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
        obj_flag++;
        if(obj_flag > 10)
            obj_flag = 0;
        keyboard_outline_display(obj_flag);
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(setting_etc));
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

static void LAYOUT_ENTER_FUNC(setting_password)
{
	setting_password_cancel_btn_create();

	setting_password_keyboard_btn_create();
	setting_password_enter_pwd_cont_create();
	setting_password_input_new_pwd_cont_create();
	setting_password_apply_btn_create();
	setting_password_msg_cont_create();
	lv_obj_t *kb = lv_obj_get_child_form_id(lv_scr_act(), SETTING_PASSWORD_OBJ_ID_KEYBOARD);
	get_keyboard_btn(kb);

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_LEFT_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_RIGHT_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_id_cb);
}

static void LAYOUT_QUIT_FUNC(setting_password)
{
	obj_flag = 0;
	keyboard_flag = 0;
	layout_button_callback_register(NULL);
}

CREATE_LAYOUT(setting_password);