#include "layout_define.h"
typedef enum
{
	alarm_scr_act_obj_id_alarm_cont,
	alarm_scr_act_obj_id_alarm_password,
	alarm_scr_act_obj_id_msgdialog,
} alarm_scr_act_obj_id;
typedef enum
{
	alarm_alarm_cont_obj_id_alarm_id_label,
	alarm_alarm_cont_obj_id_time_label,
	alarm_alarm_cont_obj_id_apple_btn,
} alarm_alarm_cont_obj_id;
typedef enum
{
	alarm_alarm_password_obj_id_enter_pwd_cont,
	alarm_alarm_password_obj_id_enter_pwd_cont_to_label,
} alarm_alarm_password_obj_id;

#define alarm_cont_keyboard_id  0x10
static int obj_flag = 0;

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
/***
**   日期:2022-05-28 14:56:15
**   作者: leo.liu
**   函数作用：标记进入触发是否时call机后进入，客户需求触发过的不需要再次记录
**   参数说明:
***/
static bool is_alarm_trigger_call = false;
void alarm_trigger_call_set(bool en)
{
	is_alarm_trigger_call = en;
}
/***
**   日期:2022-07-18 09:05:06
**   作者: leo.liu
**   函数作用：获取触发call机的警报状态
**   参数说明:
***/
bool alarm_trigger_call_get(void)
{
	return is_alarm_trigger_call;
}
/***
**   日期:2022-05-28 11:54:57
**   作者: leo.liu
**   函数作用：交替变换显示
**   参数说明:
***/
static void alarm_alarm_cont_display(lv_task_t *task_t)
{
	lv_obj_t *cont = (lv_obj_t *)task_t->user_data;
	lv_color_t color = lv_obj_get_style_bg_color(cont, LV_CONT_PART_MAIN);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, (color.full == lv_color_hex(0xdb3535).full) ? lv_color_hex(0xff4040) : lv_color_hex(0xdb3535));
}

/***
**   日期:2022-05-28 10:13:24
**   作者: leo.liu
**   函数作用：红色的大背景
**   参数说明:
***/
static lv_obj_t *alarm_alarm_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, alarm_scr_act_obj_id_alarm_cont);
	lv_obj_set_pos(cont, 0, 0);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	//	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));
	static int trigger_sensor = 0;

	LOG_WHITE("alarm 1:[%d], alarm 2:[%d] \n", user_data_get()->alarm.alarm_1_trigger, user_data_get()->alarm.alarm_2_trigger);

	if(OWNID == 1)
	{
		if ((user_data_get()->alarm.alarm_1_enable == false) && (user_data_get()->alarm.alarm_1_trigger == true))
		{
			user_data_get()->alarm.alarm_1_trigger = false;
		}

		if ((user_data_get()->alarm.alarm_2_enable == false) && (user_data_get()->alarm.alarm_2_trigger == true))
		{
			user_data_get()->alarm.alarm_2_trigger = false;
		}

		if ((user_data_get()->alarm.alarm_1_enable == true) && (user_data_get()->alarm.alarm_1_trigger == true))
		{
			trigger_sensor = 1;
		}
		else if ((user_data_get()->alarm.alarm_2_enable == true) && (user_data_get()->alarm.alarm_2_trigger == true))
		{
			trigger_sensor = 2;
		}
	}


	if(OWNID != 1)
	{
		LOG_WHITE("ID != 1 \n");
		if(user_data_get()->alarm.alarm_1_trigger == true)
		{
			LOG_WHITE("sensor 1 \n");
			trigger_sensor = 1;
		}
		else if(user_data_get()->alarm.alarm_2_trigger == true)
		{
			LOG_WHITE("sensor 2 \n");
			trigger_sensor = 2;
		}
	}

	LOG_WHITE("trigger sensor is :[%d] \n", trigger_sensor);
	cont->user_data = &trigger_sensor;


	lv_task_t *task_t = lv_layout_task_create(alarm_alarm_cont_display, 2000, LV_TASK_PRIO_MID, cont);
	lv_task_ready(task_t);
	return cont;
}
/***
**   日期:2022-05-28 10:13:44
**   作者: leo.liu
**   函数作用：创建警报图标显示
**   参数说明:
***/
static void alarm_security_icon_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	// lv_obj_set_pos(obj, 490, 100);
	lv_obj_set_size(obj, 300, 200);
	lv_obj_set_y(obj, 162);
	lv_obj_align_x(obj, parent, LV_ALIGN_CENTER, -LV_HOR_RES_MAX/4);


	static rom_bin_info img = rom_bin_info_get(ROM_UI_24_EMERGENCY_OCCUR_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
}
/***
**   日期:2022-05-28 10:14:06
**   作者: leo.liu
**   函数作用：创建警报文本显示
**   参数说明:
***/
static void alarm_security_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(obj, 420, 112);
	lv_obj_set_y(obj, 115);
	lv_obj_align_x(obj, parent, LV_ALIGN_CENTER, LV_HOR_RES_MAX/4);

	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(40));
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAYOUT_SECURITY_LANGUAGE_ID_SECURITY_EMERGENCY));
}

/***
**   日期:2022-05-28 11:35:43
**   作者: leo.liu
**   函数作用：警报id显示
**   参数说明:
***/
static void alarm_alarm_id_label_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, alarm_alarm_cont_obj_id_alarm_id_label);
	int sensor_id = *((int *)parent->user_data);

	switch (sensor_id)
	{
	case 0:
		lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, "");
		break;
	case 1:
		lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAYOUT_SECURITY_LANGUAGE_ID_SECURITY_EMERGENCY_1));
		
		break;
	case 2:
		lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAYOUT_SECURITY_LANGUAGE_ID_SECURITY_EMERGENCY_2));
		break;
	default:
		break;
	}

	
}
/***
**   日期:2022-05-28 10:17:39
**   作者: leo.liu
**   函数作用：创建警报id
**   参数说明:
***/
static void alarm_alarm_id_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_id(obj, alarm_alarm_cont_obj_id_alarm_id_label);
	lv_obj_set_size(obj, 240, 56);
	lv_obj_set_y(obj, 236);
	lv_obj_align_x(obj, parent, LV_ALIGN_CENTER, LV_HOR_RES_MAX/4);

	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	alarm_alarm_id_label_display();
}

/***
**   日期:2022-05-28 11:42:05
**   作者: leo.liu
**   函数作用：警报时间
**   参数说明:
***/
static void alarm_alarm_time_label_display(void)
{
	struct tm tm;
	user_time_read(&tm);
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, alarm_alarm_cont_obj_id_time_label);
	lv_label_set_text_fmt(obj, "%04d.%02d.%02d  %02d:%02d:%02d", tm.tm_year, tm.tm_mon, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
}
/***
**   日期:2022-05-28 10:18:06
**   作者: leo.liu
**   函数作用：创建警报时间
**   参数说明:
***/
static void alarm_alarm_time_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_label_create(parent, NULL);
	lv_obj_set_id(obj, alarm_alarm_cont_obj_id_time_label);
	lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
	lv_obj_set_size(obj, 414, 54);
	lv_obj_set_y(obj, 357);
	lv_obj_align_x(obj, parent, LV_ALIGN_CENTER, LV_HOR_RES_MAX/4);

	lv_label_set_align(obj, LV_LABEL_ALIGN_CENTER);
	lv_obj_set_style_local_text_color(obj, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xD9D9D9));
	alarm_alarm_time_label_display();
}

static void alarm_apple_btn_up(lv_obj_t *obj)
{
	ringplay_play_stop();
	intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_RING_STOP);
	if (OWNID != 1)
	{
		msg_toast(lang_str_get(YOUR_ID_IS_INCORRECT), 2, 0, 0);
		return;
	}
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
	int sensor_id = *((int *)cont->user_data);

	if ((sensor_id == 1) && (sercurity_sensor1_normal_check()) == false)
	{
		msg_toast(lang_str_get(PLEASE_CHECK_SENSOR_1), 2, 0, 0);
		LOG_WHITE("false\n");
		return;
	}

	if ((sensor_id == 2) && (sercurity_sensor2_normal_check() == false))
	{
		msg_toast(lang_str_get(PLEASE_CHECK_SENSOR_2), 2, 0, 0);
		LOG_WHITE("false\n");
		return;
	}

	lv_obj_set_hidden(cont, true);
	cont = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_password);
	lv_obj_set_hidden(cont, false);
}
/***
**   日期:2022-05-28 10:18:28
**   作者: leo.liu
**   函数作用：创建应用按钮
**   参数说明:
***/
static void alarm_apply_btn_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_id(obj, alarm_alarm_cont_obj_id_apple_btn);
	// lv_obj_set_pos(obj, 0, 712);
	lv_obj_set_size(obj, LV_HOR_RES_MAX, 75);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, 0);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAYOUT_SECURITY_LANGUAGE_ID_END));
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xff6b64));
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	static obj_click_data click_data = obj_click_data_up_create(alarm_apple_btn_up);
	obj_click_event_listen(obj, &click_data);
	lv_obj_set_hidden(obj, true);
}

/***
**   日期:2022-05-28 10:18:52
**   作者: leo.liu
**   函数作用：创建键盘容器
**   参数说明:
***/
static lv_obj_t *alarm_password_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, alarm_scr_act_obj_id_alarm_password);
	lv_obj_set_pos(cont, 0, 0);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xd62e2e));

	lv_obj_set_hidden(cont, true);

	return cont;
}



static void alarm_password_keyboard_up(lv_obj_t *obj, lv_state_t ev)
{
	lv_obj_t *dialog = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_msgdialog);
	if (dialog != NULL)
	{
		return;
	}

	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_password);
	parent = lv_obj_get_child_form_id(parent, alarm_alarm_password_obj_id_enter_pwd_cont);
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
		setting_password_del_string(parent, 4);
	}
	else if (setting_password_input_string(parent, txt, 4) == true)
	{
		if (setting_password_edit_index_get(parent) == 4)
		{
			char buffer[5] = {0};
			setting_password_get_string(parent, buffer);

			LOG_WHITE("password:%c%c%c%c \n", user_data_get()->etc.password[0], user_data_get()->etc.password[1], user_data_get()->etc.password[2], user_data_get()->etc.password[3]);
			if (strncmp(buffer, user_data_get()->etc.password, 4) == 0)
			{
				LOG_WHITE("input password success ! \n");
				lv_obj_t *alarm_cont = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
				int sensor_id = *((int *)alarm_cont->user_data);
				if (sensor_id == 1)
				{
					LOG_WHITE("set alarm 1 to false \n");
					user_data_get()->alarm.alarm_1_trigger = false;
				}
				else
				{
					LOG_WHITE("set alarm 2 to false \n");
					user_data_get()->alarm.alarm_2_trigger = false;
				}
				
				user_data_save();

				if (((user_data_get()->alarm.alarm_1_enable == true) && (user_data_get()->alarm.alarm_1_trigger == true)) || ((user_data_get()->alarm.alarm_2_enable == true) && (user_data_get()->alarm.alarm_2_trigger == true)))
				{
					goto_layout(pLAYOUT(alarm));
					if (user_data_get()->alarm.alarm_1_trigger == true)
					{
						LOG_WHITE("send CMD_ALARM_SENSOR1_AGAIN -> all \n");
						intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_SENSOR1_AGAIN);
					}
					else if (user_data_get()->alarm.alarm_2_trigger == true)
					{
						LOG_WHITE("send CMD_ALARM_SENSOR2_AGAIN -> all \n");
						intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_SENSOR2_AGAIN);
					}
				}
				else
				{
					goto_layout(pLAYOUT(home));
					intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_QUIT);
				}
			}
			else
			{
				LOG_RED("input password failed ! \n");
				msg_toast(lang_str_get(SETTING_PASSWORD_LANG_ID_PWD_NOT_MATCH), 2, 0, 0);
				
			}
		}
	}
}

static void alarm_password_keyboard(lv_obj_t *obj)
{
	lv_obj_t *dialog = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_msgdialog);
	if (dialog != NULL)
	{
		return;
	}

	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_password);
	parent = lv_obj_get_child_form_id(parent, alarm_alarm_password_obj_id_enter_pwd_cont);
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

			LOG_WHITE("password:%c%c%c%c \n", user_data_get()->etc.password[0], user_data_get()->etc.password[1], user_data_get()->etc.password[2], user_data_get()->etc.password[3]);
			if (strncmp(buffer, user_data_get()->etc.password, 4) == 0)
			{
				obj_flag = 0;
				LOG_WHITE("input password success ! \n");
				lv_obj_t *alarm_cont = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
				int sensor_id = *((int *)alarm_cont->user_data);
				if (sensor_id == 1)
				{
					LOG_WHITE("set alarm 1 to false \n");
					user_data_get()->alarm.alarm_1_trigger = false;
				}
				else
				{
					LOG_WHITE("set alarm 2 to false \n");
					user_data_get()->alarm.alarm_2_trigger = false;
				}
				
				user_data_save();

				if (((user_data_get()->alarm.alarm_1_enable == true) && (user_data_get()->alarm.alarm_1_trigger == true)) || ((user_data_get()->alarm.alarm_2_enable == true) && (user_data_get()->alarm.alarm_2_trigger == true)))
				{
					goto_layout(pLAYOUT(alarm));
					if (user_data_get()->alarm.alarm_1_trigger == true)
					{
						LOG_WHITE("send CMD_ALARM_SENSOR1_AGAIN -> all \n");
						intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_SENSOR1_AGAIN);
					}
					else if (user_data_get()->alarm.alarm_2_trigger == true)
					{
						LOG_WHITE("send CMD_ALARM_SENSOR2_AGAIN -> all \n");
						intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_SENSOR2_AGAIN);
					}
				}
				else
				{
					goto_layout(pLAYOUT(home));
					intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_QUIT);
				}
			}
			else
			{
				LOG_RED("input password failed ! \n");
				msg_toast(lang_str_get(SETTING_PASSWORD_LANG_ID_PWD_NOT_MATCH), 2, 0, 0);
				
			}
		}
	}
}
/***
**   日期:2022-05-28 10:19:18
**   作者: leo.liu
**   函数作用：创建键盘
**   参数说明:
***/
static void alarm_password_keyboard_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_anything_create(alarm_password_keyboard_up);
	lv_obj_t *kb = setting_passowrd_num_keyboard_create(parent, 152, 100, 302, 420, &click_data);
	lv_obj_set_id(kb, alarm_cont_keyboard_id);
	extern void get_keyboard_btn(lv_obj_t *kb);
	get_keyboard_btn(kb);
}

static void alarm_password_cancel_btn_up(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
	lv_obj_set_hidden(parent, false);

	parent = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_password);
	lv_obj_set_hidden(parent, true);

	setting_msgdialog_msg_bg_delete(alarm_scr_act_obj_id_msgdialog);
}
/***
**   日期:2022-05-28 10:19:55
**   作者: leo.liu
**   函数作用：创建键盘返回按钮
**   参数说明:
***/
static void alarm_password_cancel_btn_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_pos(obj, 20, 20);
	lv_obj_set_size(obj, 78, 78);
	lv_obj_set_hidden(obj, true);

	static rom_bin_info img = rom_bin_info_get(ROM_UI_02_BTN_BTN_BOTTOM_CANCEL_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	static obj_click_data click_data = obj_click_data_up_create(alarm_password_cancel_btn_up);
	obj_click_event_listen(obj, &click_data);
}
/***
**   日期:2022-05-28 10:20:51
**   作者: leo.liu
**   函数作用：创建密码容器
**   参数说明:
***/
static void alarm_password_enter_pwd_cont_create(lv_obj_t *parent)
{
	lv_obj_t *cont = lv_cont_create(parent, NULL);
	lv_obj_set_id(cont, alarm_alarm_password_obj_id_enter_pwd_cont);

	// lv_obj_set_y(cont, 260);
	lv_obj_set_size(cont, 312, 167);
	lv_obj_align(cont, parent, LV_ALIGN_CENTER, LV_HOR_RES_MAX/4, 0);

	lv_obj_t *obj = lv_label_create(cont, NULL);
	lv_obj_set_id(obj, alarm_alarm_password_obj_id_enter_pwd_cont_to_label);
	lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
	lv_obj_set_pos(obj, 0, 0);
	lv_obj_set_size(obj, 312, 56);
	lv_label_set_align(obj, LV_LABEL_ALIGN_CENTER);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_label_set_text(obj, lang_str_get(SETTING_PASSWORD_LANG_ID_ENTER_PWD));
	setting_password_input_label_create(cont, 0, 91, 1);
}

/***
**   日期:2022-05-28 14:21:18
**   作者: leo.liu
**   函数作用：警报1在alarm页面触发
**   参数说明:
***/
static void layout_alarm_trigger_1_func(void)
{
	if (OWNID == 1)
	{
		if (user_data_get()->alarm.alarm_1_trigger == true)
		{
			return;
		}
		alarm_trigger_call_set(false);
		user_data_get()->alarm.alarm_1_trigger = true;
		user_data_save();
	}
	else
	{
		user_data_get()->alarm.alarm_1_trigger = true;
		user_data_get()->alarm.alarm_2_trigger = false;
		goto_layout(pLAYOUT(alarm));
	}
}

static void layout_alarm_trigger_2_func(void)
{
	if (OWNID == 1)
	{
		if (user_data_get()->alarm.alarm_2_trigger == true)
		{
			return;
		}
		alarm_trigger_call_set(false);
		user_data_get()->alarm.alarm_2_trigger = true;
		user_data_save();
	}
	else
	{
		user_data_get()->alarm.alarm_1_trigger = false;
		user_data_get()->alarm.alarm_2_trigger = true;
		goto_layout(pLAYOUT(alarm));
	}
}

static void layout_alarm_alarm_ring_start(int index)
{
	/***** 开启功放 *****/
	tuya_spk_sw_pin_enable(false);
}
static void layout_alarm_alarm_ring_end(int index)
{
	/***** 关闭功放 *****/
	power_amplifier_enable(false);
}

static void alram_ring_timeout_task(lv_task_t *task_t)
{
	if (ringplay_ing_check() == true)
	{
		ringplay_play_stop();
	}
	lv_task_del(task_t);
	LOG_WHITE("ring play finish \n");
}

/***
**   日期:2022-05-28 16:05:17
**   作者: leo.liu
**   函数作用：开启警报监控
**   参数说明:
***/
static void layout_alarm_monitor_open(void)
{
	lv_obj_t *alarm_cont = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
	int sensor_id = *((int *)alarm_cont->user_data);
	if (sensor_id == 1)
	{
		monitor_channel_set(MON_CH_CCTV1);
	}
	else
	{
		monitor_channel_set(MON_CH_CCTV2);
	}
	monitor_open(false, 0x03);
}

/***
**   日期:2022-05-28 16:26:11
**   作者: leo.liu
**   函数作用：创建后台录制任务
**   参数说明:
***/
static void alarm_auto_record_task(lv_task_t *task_t)
{
	int *prec_mode = (int *)task_t->user_data;
	int rec_mode = (*prec_mode);

	if (video_input_state_get() == false)
	{
		if (rec_mode == 0)
		{
			lv_obj_t *alarm_cont = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
			int sensor_id = *((int *)alarm_cont->user_data);
			tuya_api_alarm_event(sensor_id + 2, (char *)&sensor_id, 1);
		}
		else if (video_record_status_get() == true)
		{
			video_record_stop();
			monitor_close();
		}
		lv_task_del(task_t);
		LOG_RED("sensor video input failed \n");
		return ;
	}

	if (rec_mode == 0)
	{
		if ((media_sdcard_insert_check() == false) || (user_data_get()->alarm.auto_record == false))
		{
			(*prec_mode) = REC_MODE_TUYA_ALARM;
			rec_mode = REC_MODE_TUYA_ALARM;
			if (user_data_get()->alarm.auto_record != false)
			{
				rec_mode |= REC_MODE_ALARM;
			}
			record_jpeg_start(rec_mode);
			LOG_WHITE("#### alarm record jpeg %d \n",rec_mode);
		}
		else
		{
			(*prec_mode) = REC_MODE_ALARM;
			record_video_start(REC_MODE_ALARM);
			record_jpeg_start(REC_MODE_TUYA_ALARM);
			LOG_WHITE("##### alarm start record ##### \n");
		}
		lv_task_set_period(task_t, 1000);
	}
	else if (rec_mode == REC_MODE_TUYA_ALARM)
	{
		if (mjpeg_encode_status_get() == false)
		{
			monitor_close();
			lv_task_del(task_t);
		}
	}
	else if (rec_mode == REC_MODE_ALARM)
	{
		int duration = 0;
		if (((video_record_duration_get(&duration) == true) && (duration >= 10000)) || (media_sdcard_insert_check() == false))
		{
			video_record_stop();
			monitor_close();
			lv_task_del(task_t);
			LOG_WHITE("##### alarm finish record ##### \n");
		}
	}
}

/***
**   日期:2022-06-20 10:24:14
**   作者: leo.liu
**   函数作用：增加到列表
**   参数说明:
***/
static void layout_alarm_list_add(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
	int sensor_id = *((int *)parent->user_data);

	struct tm tm;
	user_time_read(&tm);
	alarm_list_add(sensor_id, &tm);
}

static void keyboard_outline_display(int flag)
{
	lv_obj_t *kb_cont = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_password);
	lv_obj_t *kb = lv_obj_get_child_form_id(kb_cont, alarm_cont_keyboard_id);
	lv_obj_t *btn1 = lv_obj_get_child_form_id(kb, 0x40);
	lv_obj_t *btn2 = lv_obj_get_child_form_id(kb, 0x41);
	lv_obj_t *btn3 = lv_obj_get_child_form_id(kb, 0x42);
	lv_obj_t *btn4 = lv_obj_get_child_form_id(kb, 0x43);
	lv_obj_t *btn5 = lv_obj_get_child_form_id(kb, 0x44);
	lv_obj_t *btn6 = lv_obj_get_child_form_id(kb, 0x45);
	lv_obj_t *btn7 = lv_obj_get_child_form_id(kb, 0x46);
	lv_obj_t *btn8 = lv_obj_get_child_form_id(kb, 0x47);
	lv_obj_t *btn9 = lv_obj_get_child_form_id(kb, 0x48);
	lv_obj_t *btn10 = lv_obj_get_child_form_id(kb, 0x49);
	lv_obj_t *btn11 = lv_obj_get_child_form_id(kb, 0x50);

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


static void layout_button_alarm_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);
	lv_obj_t *kb_cont = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_password);
	lv_obj_t *kb = lv_obj_get_child_form_id(kb_cont, alarm_cont_keyboard_id);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if(lv_obj_get_hidden(kb_cont) == false)
		{
			obj_flag--;
			if(obj_flag < 0)
				obj_flag = 10;
			keyboard_outline_display(obj_flag);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if(lv_obj_get_hidden(kb_cont) == true)
		{
			lv_obj_t *cont1 = lv_obj_get_child_form_id(lv_scr_act(), alarm_scr_act_obj_id_alarm_cont);
			lv_obj_t *end = lv_obj_get_child_form_id(cont1, alarm_alarm_cont_obj_id_apple_btn);
			alarm_apple_btn_up(end);
		}
		else
		{
			alarm_password_keyboard(kb);
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if(lv_obj_get_hidden(kb_cont) == false)
		{
			obj_flag++;
			if(obj_flag > 10)
				obj_flag = 0;
			keyboard_outline_display(obj_flag);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		// goto_layout(pLAYOUT(setting_etc));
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

static void LAYOUT_ENTER_FUNC(alarm)
{
	LOG_WHITE("enter\n");
	lv_obj_t *cont = alarm_alarm_cont_create();
	alarm_security_icon_create(cont);
	alarm_security_label_create(cont);
	alarm_alarm_id_label_create(cont);
	alarm_alarm_time_label_create(cont);
	alarm_apply_btn_create(cont);

	cont = alarm_password_cont_create();
	alarm_password_keyboard_create(cont);
	alarm_password_cancel_btn_create(cont);
	alarm_password_enter_pwd_cont_create(cont);

	layout_alarm1_trigger_callback_register(layout_alarm_trigger_1_func);
	layout_alarm2_trigger_callback_register(layout_alarm_trigger_2_func);

	standby_timer_close();

	ringplay_play_form_index(ALARM_MP3, 100, layout_alarm_alarm_ring_start, layout_alarm_alarm_ring_end, true, 1);
	/*****  创建一个3分钟的定时器 *****/
	lv_layout_task_create(alram_ring_timeout_task, 1 * 60 * 1000, LV_TASK_PRIO_MID, NULL);

	if (is_alarm_trigger_call == false)
	{
		layout_alarm_list_add();

		h264_encode_capture_enable(true);
		layout_alarm_monitor_open();
		static int rec_mode = 0;
		rec_mode = 0;
		lv_task_t* task =  lv_layout_task_create(alarm_auto_record_task, 3000, LV_TASK_PRIO_MID, &rec_mode);
		lv_task_reset(task);
	}

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_LEFT_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_RIGHT_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_button_alarm_cb);
}
static void LAYOUT_QUIT_FUNC(alarm)
{
	obj_flag = 0;
	layout_button_callback_register(NULL);
	record_video_close();
	h264_encode_capture_enable(false);
	monitor_close();
	layout_alarm1_trigger_callback_register(layout_alarm1_trigger_default);
	layout_alarm2_trigger_callback_register(layout_alarm2_trigger_default);
	standby_timer_restart(true);
}

CREATE_LAYOUT(alarm);

/***
**   日期:2022-05-31 15:24:51
**   作者: leo.liu
**   函数作用：检测是否需要警报触发
**   参数说明:
***/
bool alarm_trigger_check(void)
{
	bool reslut = false;
	if (OWNID != 1)
	{
		return false;
	}
	if (user_data_get()->alarm.alarm_1_trigger == true)
	{
		if (user_data_get()->alarm.alarm_1_enable == false)
		{
			user_data_get()->alarm.alarm_1_trigger = false;
			user_data_save();
		}
		else
		{
			lv_msg_send_cmd(MSG_EVENT_CMD_SENSOR1_TRIGGER, 0, 0);
			reslut = true;
		}
	}
	if (user_data_get()->alarm.alarm_2_trigger == true)
	{
		if (user_data_get()->alarm.alarm_2_enable == false)
		{
			user_data_get()->alarm.alarm_2_trigger = false;
			user_data_save();
		}
		else
		{
			lv_msg_send_cmd(MSG_EVENT_CMD_SENSOR2_TRIGGER, 0, 0);
			reslut = true;
		}
	}
	return reslut;
}