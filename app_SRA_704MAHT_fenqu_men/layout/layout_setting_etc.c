#include "layout_define.h"
#include "wifi_api.h"

typedef enum
{
	DOOR_1_OPEN_TIME_TEXT_ID = 0X01,
	DOOR_2_OPEN_TIME_TEXT_ID,
	LAYOUT_SETTING_ETC_OBJ_DEVICE_ID_ID,

	LAYOUT_SETTING_ETC_OBJ_MSG_ID,
	LAYOUT_SETTING_ETC_OBJ_MSG_CONT_ID,

	LAYOUT_SETTING_ETC_OBJ_PAGE_ID,

	LAYOUT_SETTING_ETC_VERSION_INFO_ID,
	LAYOUT_SETTING_ETC_TUYA_INFO_ID,
	LAYOUT_SETTING_ETC_TUYA_MSG_ID,

	LAYOUT_SETTING_ETC_BTN1_ID,
	LAYOUT_SETTING_ETC_BTN2_ID,
	LAYOUT_SETTING_ETC_BTN3_ID,
	LAYOUT_SETTING_ETC_BTN4_ID,
	LAYOUT_SETTING_ETC_BTN5_ID,
	LAYOUT_SETTING_ETC_BTN6_ID,
	LAYOUT_SETTING_ETC_BTN7_ID,
	LAYOUT_SETTING_ETC_BTN8_ID,
	LAYOUT_SETTING_ETC_BTN9_ID,
	LAYOUT_SETTING_ETC_HOME_MODE_TEXT_ID,
	LAYOUT_SETTING_ETC_LANGUAGE_TEXT_ID,
	LAYOUT_SETTING_ETC_DOOR1_TEXT_ID,
	LAYOUT_SETTING_ETC_DOOR2_TEXT_ID,
	SETTING_DATE_SYSTEM_TIME_OBJ_ID,

	LAYOUT_SETTING_ETC_OBJ_DOOR_POWER,
	LAYOUT_SETTING_ETC_OBJ_DOOR2_POWER,
	LAYOUT_SETTING_ETC_OBJ_NOBODY_AT_HOME

} LAYOUT_SETTING_ETC_OBJ_ID;

static lv_obj_t *door1_sw = NULL;
static lv_obj_t *door2_sw = NULL;
static lv_obj_t *nobody_tip_sw = NULL;
// static lv_obj_t *OFF_label = NULL;

static void setting_etc_language_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_language));
}
/***
** 日期: 2022-05-04 14:14
** 作者: leo.liu
** 函数作用：语言按钮创建
** 返回参数说明：
***/
static void setting_etc_language_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_etc_language_btn_up);
	lv_obj_t *btn = setting_right_btn_base_create(parent, 0, 75 * 0, 622, 75,
												  lang_str_get(SETTING_ETC_LANG_ID_LANGUAGE),
												  lang_str_get(LAN_LANGUAGE),
												  &click_data,
												  LAYOUT_SETTING_ETC_LANGUAGE_TEXT_ID);
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN1_ID);
	// lv_page_glue_obj(btn, true);
}

static void setting_etc_door_open_time_btn_label_create(lv_obj_t *btn, int obj_id)
{
	lv_obj_t *text = lv_label_create(btn->parent, NULL);
	lv_obj_set_id(text, obj_id);
	lv_obj_set_click(text, false);
	lv_label_set_long_mode(text, LV_LABEL_LONG_EXPAND);
	lv_label_set_align(text, LV_LABEL_ALIGN_RIGHT);

	lv_obj_align(text, btn, LV_ALIGN_IN_RIGHT_MID, -48, 0);
	lv_obj_set_auto_realign(text, true);

	lv_obj_set_style_local_text_font(text, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(20));
	lv_obj_set_style_local_text_color(text, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
}

static void setting_etc_door1_open_time_btn_up(lv_obj_t *obj)
{
	lv_obj_t *text = lv_obj_get_child_form_id(obj->parent, DOOR_1_OPEN_TIME_TEXT_ID);
	if (text == NULL)
	{
		LOG_RED("text not found \n");
		return;
	}

	if (user_data_get()->etc.door_1_open_time < 15)
	{
		user_data_get()->etc.door_1_open_time += 1;
	}
	else if (user_data_get()->etc.door_1_open_time < 60)
	{
		user_data_get()->etc.door_1_open_time += 5;
	}
	else
	{
		user_data_get()->etc.door_1_open_time = 1;
	}

	user_data_save();

	lv_label_set_text_fmt(text, "%ds", user_data_get()->etc.door_1_open_time);
}

/***
** 日期: 2022-05-04 14:19
** 作者: leo.liu
** 函数作用：开锁模式按钮创建
** 返回参数说明：
***/
static void setting_etc_door1_open_time_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_etc_door1_open_time_btn_up);
	lv_obj_t *btn = setting_right_btn_base_create(parent, 0, 75 * 2, 622, 75,
												  lang_str_get(SETTING_ETC_LANG_ID_DOOR_1_OPEN_TIME),
												  NULL,
												  &click_data,
												  0);
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN3_ID);
	// lv_page_glue_obj(btn, true);

	setting_etc_door_open_time_btn_label_create(btn, DOOR_1_OPEN_TIME_TEXT_ID);

	lv_obj_t *text = lv_obj_get_child_form_id(btn->parent, DOOR_1_OPEN_TIME_TEXT_ID);
	if (text == NULL)
	{
		LOG_RED("obj not found \n");
	}
	lv_label_set_text_fmt(text, "%ds", user_data_get()->etc.door_1_open_time);
}

static void setting_etc_door2_open_time_btn_up(lv_obj_t *obj)
{
	lv_obj_t *text = lv_obj_get_child_form_id(obj->parent, DOOR_2_OPEN_TIME_TEXT_ID);
	if (text == NULL)
	{
		LOG_RED("obj not found \n");
		return;
	}

	if (user_data_get()->etc.door_2_open_time < 15)
	{
		user_data_get()->etc.door_2_open_time += 1;
	}
	else if (user_data_get()->etc.door_2_open_time < 60)
	{
		user_data_get()->etc.door_2_open_time += 5;
	}
	else
	{
		user_data_get()->etc.door_2_open_time = 1;
	}

	user_data_save();

	lv_label_set_text_fmt(text, "%ds", user_data_get()->etc.door_2_open_time);
}

/***
** 日期: 2022-05-04 14:20
** 作者: leo.liu
** 函数作用：door1 开锁模式创建
** 返回参数说明：
***/
static void setting_etc_door2_open_time_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_etc_door2_open_time_btn_up);
	lv_obj_t *btn = setting_right_btn_base_create(parent, 0, 75 * 3, 622, 75,
												  lang_str_get(SETTING_ETC_LANG_ID_DOOR_2_OPEN_TIME),
												  NULL,
												  &click_data,
												  0);
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN4_ID);
	// lv_page_glue_obj(btn, true);

	setting_etc_door_open_time_btn_label_create(btn, DOOR_2_OPEN_TIME_TEXT_ID);
	lv_obj_t *text = lv_obj_get_child_form_id(btn->parent, DOOR_2_OPEN_TIME_TEXT_ID);
	if (text == NULL)
	{
		LOG_RED("obj not found \n");
	}
	lv_label_set_text_fmt(text, "%ds", user_data_get()->etc.door_2_open_time);
}

static const char *setting_etc_device_id_string_get(void)
{
	char device_id = user_data_get()->etc.deive_id;
	return lang_str_get(SETTING_ETC_LANG_ID_DEVICE_ID1 + device_id);
}

static void setting_etc_id_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_id));
}
/***
** 日期: 2022-05-04 15:21
** 作者: leo.liu
** 函数作用：设置设备ID按钮创建
** 返回参数说明：
***/
static void setting_etc_id_btn_create(lv_obj_t *parent)
{

	static obj_click_data click_data = obj_click_data_up_create(setting_etc_id_btn_up);
	lv_obj_t *btn = setting_right_btn_base_create(parent, 0, 75 * 1, 622, 75,
												  lang_str_get(SETTING_ETC_LANG_ID_SET_ID),
												  setting_etc_device_id_string_get(),
												  &click_data,
												  LAYOUT_SETTING_ETC_OBJ_DEVICE_ID_ID);

	// lv_page_glue_obj(btn, true);
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN2_ID);
}

static void setting_etc_security_password_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_password));
}
/***
** 日期: 2022-05-04 14:21
** 作者: leo.liu
** 函数作用：修改密码按钮创建72
** 返回参数说明：
***/
static void setting_etc_security_password_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_etc_security_password_btn_up);
	lv_obj_t *btn = setting_right_btn_base_create(parent, 0, 75 * 4, 622, 75,
												  lang_str_get(SETTING_ETC_LANG_ID_SECURITY_PASSWORD),
												  NULL,
												  &click_data,
												  0);
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN5_ID);
	// lv_page_glue_obj(btn, true);
}

static void setting_etc_msg_reset_system_confirm_btn_up(lv_obj_t *obj)
{
	user_data_reset();
	tuay_api_data_reset();

	alarm_list_del_all();
	wifi_api_reset_default();
	if(IPS_ENABLE)
	{
		usleep(1000 * 1000);
		exit(-1);

	}
	else
	{
		usleep(1000 * 1000);
		system("reboot");
	}
}

/***
** 日期: 2022-05-04 17:30
** 作者: leo.liu
** 函数作用：消息框返回按钮点击事件
** 返回参数说明：
***/
static void setting_etc_msg_cancel_btn_up(lv_obj_t *obj)
{
	setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_ETC_OBJ_MSG_ID);
}

static void setting_etc_system_reset_btn_up(lv_obj_t *obj)
{
	/***** 消息框存在，则不再做任何处理 *****/
	lv_obj_t *msg_obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_ETC_OBJ_MSG_ID);
	if (msg_obj != NULL)
	{
		return;
	}

	msg_obj = setting_msgdialog_msg_bg_create(LAYOUT_SETTING_ETC_OBJ_MSG_ID);
	setting_msgdialog_msg_confirm_and_cancel_btn_create(msg_obj, setting_etc_msg_cancel_btn_up, setting_etc_msg_reset_system_confirm_btn_up);

	obj = lv_obj_create(msg_obj, NULL);
	lv_obj_align(obj, msg_obj, LV_ALIGN_CENTER, 0, -30);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_ETC_LANG_ID_SYSTIME_RESET_SUB));
}

/***
** 日期: 2022-05-04 14:21
** 作者: leo.liu
** 函数作用：系统复位的按钮创建
** 返回参数说明：
***/
static void setting_etc_system_reset_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_etc_system_reset_btn_up);
	lv_obj_t *btn = setting_right_btn_base_create(parent, 0, 75 * 5, 622, 75,
												  lang_str_get(SETTING_ETC_LANG_ID_SYSTEM_RESET),
												  NULL,
												  &click_data,
												  0);
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN6_ID);
	// lv_page_glue_obj(btn, true);
}

static void setting_etc_alarm_btn_up(lv_obj_t *obj)
{
	LOG_WHITE("click\n\r");
	security_enter_flag = 1;
	goto_layout(pLAYOUT(security));
}

static void setting_etc_alarm_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_etc_alarm_btn_up);
	lv_obj_t *btn = setting_right_btn_base_create(parent, 0, 75 * 6, 622, 75,
												  lang_str_get(LAYOUT_SECURITY_LANGUAGE_ID_SECURITY),
												  NULL,
												  &click_data,
												  0);
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN7_ID);
	lv_obj_set_hidden(btn,true);
	// lv_page_glue_obj(btn, true);
}

static void setting_etc_system_click_func(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(system_info));
}

static void setting_etc_system_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_etc_system_click_func);
	lv_obj_t *btn = setting_right_btn_base_create(parent, 0, OWNID == 1 ? 75 * 7 : 75 * 4, 622, 75,
												  lang_str_get(LAN_SYSTEM),
												  NULL,
												  &click_data,
												  LAYOUT_SETTING_ETC_VERSION_INFO_ID);
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN8_ID);
}

static void setting_etc_home_mode_btn_label_create(lv_obj_t *btn, int obj_id)
{
	lv_obj_t *text = lv_label_create(btn->parent, NULL);
	lv_obj_set_id(text, obj_id);
	lv_obj_set_click(text, false);
	lv_label_set_long_mode(text, LV_LABEL_LONG_EXPAND);
	lv_label_set_align(text, LV_LABEL_ALIGN_RIGHT);

	if (user_data_get()->home_mode == 0)
		lv_label_set_text(text, lang_str_get(LAN_AT_HOME));
	else if (user_data_get()->home_mode == 1)
		lv_label_set_text(text, lang_str_get(LAN_LEAVE_HOME));
	else if (user_data_get()->home_mode == 2)
		lv_label_set_text(text, lang_str_get(LAN_DORMANCY));

	lv_obj_align(text, btn, LV_ALIGN_IN_RIGHT_MID, -48, 0);
	lv_obj_set_auto_realign(text, true);

	lv_obj_set_style_local_text_font(text, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(20));
	lv_obj_set_style_local_text_color(text, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
}
// setting home mode
static void setting_etc_home_mode_btn_up(lv_obj_t *obj)
{
	int home_mode_lan = 0;
	// lv_obj_t *text = lv_obj_get_child_form_id(obj->parent, LAYOUT_SETTING_ETC_HOME_MODE_TEXT_ID);
	user_data_get()->home_mode += 1;
	if (user_data_get()->home_mode >= 3)
	{
		user_data_get()->home_mode = 0;
	}
	user_data_save();
	lv_msg_send_cmd(MSG_EVENT_CMD_TUYA, TUYA_EVENT_CMD_UPDATE_MODE, 0);

	if (user_data_get()->home_mode == 0)
		home_mode_lan = 16;
	else if (user_data_get()->home_mode == 1)
		home_mode_lan = 17;
	else if (user_data_get()->home_mode == 2)
		home_mode_lan = 18;

	// lv_label_set_text(text, lang_str_get(home_mode_lan));
}

static void setting_etc_home_mode_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_etc_home_mode_btn_up);
	lv_obj_t *btn = setting_right_btn_base_create(parent, 0, OWNID == 1 ? 75 * 8 : 75 * 5, 622, 75,
												  lang_str_get(LANGUAGE_HOME_MODE),
												  NULL,
												  &click_data,
												  0); // lang_str_get(LAN_AT_HOME)
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN9_ID);
	// setting_etc_home_mode_btn_label_create(btn, LAYOUT_SETTING_ETC_HOME_MODE_TEXT_ID);
	lv_obj_set_hidden(btn ,true);
}

static void setting_system_time_set_btn_up(lv_obj_t* obj)
{
    setting_time_enter_flag_set(0x02);
    goto_layout(pLAYOUT(setting_time));
}

static void setting_time_system_time_btn_create(lv_obj_t *parent)
{
    static obj_click_data click_data = obj_click_data_up_create(setting_system_time_set_btn_up);
    lv_obj_t * obj = setting_right_btn_base_create(parent, 0, OWNID == 1 ? 75 * 8 : 75 * 5, 622, 72, lang_str_get(SETTING_DATE_LANG_ID_SYS_TIME), NULL, &click_data, 0); 
	lv_obj_set_id(obj, SETTING_DATE_SYSTEM_TIME_OBJ_ID);
}

/***
** 日期: 2022-05-04 15:40
** 作者: leo.liu
** 函数作用：创建页面控件
** 返回参数说明：
***/
static lv_obj_t *setting_page_obj_create(void)
{
	lv_obj_t *page = lv_obj_create(lv_scr_act(), NULL); // page
	if (page == NULL)
	{
		printf("create page failed \n");
		return NULL;
	}

	lv_obj_set_pos(page, 346, 75);
	lv_obj_set_size(page, 670, 519);
	lv_obj_set_id(page, LAYOUT_SETTING_ETC_OBJ_PAGE_ID);

	// lv_page_set_scrollbar_mode(page, LV_SCROLLBAR_MODE_DRAG);
	lv_obj_set_style_local_pad_top(page, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
	lv_obj_set_style_local_pad_left(page, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
	lv_obj_set_style_local_pad_right(page, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);
	lv_obj_set_style_local_pad_bottom(page, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 0);

	// lv_obj_set_style_local_bg_opa(page, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	// lv_obj_set_style_local_bg_color(page, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x223344));
	return page;
}

lv_obj_t *OFF_label1;
lv_obj_t *OFF_label2;
lv_obj_t *OFF_label3;
static void layout_setting_door1_record_enable_btn_up(lv_obj_t *obj)
{
	lv_switch_toggle(obj, LV_ANIM_ON);
	bool state = lv_switch_get_state(obj); // lv_checkbox_is_checked
	user_data_get()->door1_reach_enable = state;
	user_data_save();
	if (state == true)
	{
		door1_power_enable(true);
		// door2_power_enable(true);
	}
	else
	{
		door1_power_enable(false);
		// door2_power_enable(false);
	}
	lv_label_set_text(OFF_label1, (user_data_get()->door1_reach_enable == true) ? lang_str_get(LAN_ON) : lang_str_get(LAN_OFF));
}

static void layout_setting_door2_record_enable_btn_up(lv_obj_t *obj)
{
	lv_switch_toggle(obj, LV_ANIM_ON);
	bool state = lv_switch_get_state(obj); // lv_checkbox_is_checked
	user_data_get()->door2_reach_enable = state;
	user_data_save();
	if (state == true)
	{
		// door1_power_enable(true);
		door2_power_enable(true);
	}
	else
	{
		// door1_power_enable(false);
		door2_power_enable(false);
	}
	lv_label_set_text(OFF_label3, (user_data_get()->door2_reach_enable == true) ? lang_str_get(LAN_ON) : lang_str_get(LAN_OFF));
}

static void layout_setting_nobody_at_home_btn_up(lv_obj_t *obj)
{
	lv_switch_toggle(obj, LV_ANIM_ON);
	bool state = lv_switch_get_state(obj); // lv_checkbox_is_checked
	user_data_get()->nobody_message= state;
	user_data_save();
	lv_label_set_text(OFF_label2, (user_data_get()->nobody_message == true) ? lang_str_get(LAN_ON) : lang_str_get(LAN_OFF));
}

static lv_obj_t *setting_btn_sub_switch_create(lv_obj_t *parent, lv_obj_t **label, bool flag,int x, int y, int w, int h,obj_click_data *click_data)
{
	lv_obj_t *lv_switch = lv_switch_create(parent == NULL ? lv_scr_act() : parent, NULL);
	if (lv_switch == NULL)
	{
		printf("create setting right lv_switch failed \n");
		return NULL;
	}
	lv_obj_set_pos(lv_switch, x + w - 105, y + (h - 44) / 2); // 95-->105
	lv_obj_set_size(lv_switch, 80, 40);
	// lv_obj_set_id(lv_switch, LAYOUT_SETTING_RECORD_SWITCH_ID);

	lv_obj_set_ext_click_area(lv_switch, w - 160, 0, (h - 44) / 2, (h - 44) / 2);
	lv_obj_set_style_local_bg_opa(lv_switch, LV_SWITCH_PART_BG, LV_STATE_DEFAULT, LV_OPA_COVER);

	lv_obj_set_style_local_bg_color(lv_switch, LV_SWITCH_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0x808080));
	lv_obj_set_style_local_bg_color(lv_switch, LV_SWITCH_PART_INDIC, LV_STATE_CHECKED, lv_color_hex(THEME_COLOR));

	if (flag)
	{
		lv_switch_on(lv_switch, false);
	}
	else
	{
		lv_switch_off(lv_switch, false);
	}

	/*底下横线*/
	lv_obj_t *obj = lv_obj_create(parent == NULL ? lv_scr_act() : parent, NULL);
	lv_obj_set_pos(obj, x, y + h );
	lv_obj_set_size(obj, w, 0);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x32, 0x32, 0x37)); /* 灰黑 */
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_PRESSED, lv_color_make(0x22, 0x22, 0x27)); /* 灰黑 */
	lv_obj_set_click(obj, false);

	*label = lv_label_create(parent == NULL ? lv_scr_act() : parent, NULL);
	lv_label_set_long_mode(*label, LV_LABEL_LONG_CROP);
	// lv_obj_set_id(*label, LAYOUT_SETTING_RECORD_DOOR_POWER_LABEL_ID);
	lv_obj_set_size(*label, 100, 35);
	lv_obj_set_pos(*label, x + w - 200, y + (h - 34) / 2);
	lv_label_set_align(*label, LV_LABEL_ALIGN_CENTER);
	lv_label_set_text(*label, (flag == true) ? lang_str_get(LAN_ON) : lang_str_get(LAN_OFF));

	if (click_data != NULL)
	{
		obj_click_event_listen(lv_switch, click_data);
	}
	else
	{
		lv_obj_set_click(lv_switch, false);
	}

	return lv_switch;
}

static void layout_setting_door1_record_enable_btn_create(lv_obj_t *par)
{
	lv_obj_t *parent = lv_obj_create(par, NULL); // hlf
	lv_obj_set_size(parent, 622, 72);
	lv_obj_set_pos(parent, 0, 75 * 9);
	lv_obj_set_style_local_bg_opa(parent, LV_BTN_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_style_local_bg_color(parent, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_obj_set_style_local_bg_color(parent, LV_BTN_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0x5b5b5b));
	lv_obj_set_style_local_value_str(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LANGUAGE_DOOR1_POWER));
	lv_obj_set_style_local_value_font(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_align(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_IN_LEFT_MID);
	lv_obj_set_style_local_value_ofs_x(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 30);
	lv_obj_set_style_local_value_color(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff)); /* 白色 */
	lv_obj_set_id(parent, LAYOUT_SETTING_ETC_OBJ_DOOR_POWER);
	lv_obj_set_style_local_border_width(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
	lv_obj_set_style_local_border_color(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x32, 0x32, 0x37));
	lv_obj_set_style_local_border_color(parent, LV_OBJ_PART_MAIN, LV_STATE_PRESSED, lv_color_make(0x22, 0x22, 0x27));
	lv_obj_set_style_local_border_side(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_BORDER_SIDE_BOTTOM);
	
	static obj_click_data click_data = obj_click_data_up_create(layout_setting_door1_record_enable_btn_up);
	door1_sw = setting_btn_sub_switch_create(parent, &OFF_label1, user_data_get()->door1_reach_enable, 0, 0, 622, 75, &click_data);
}

static void layout_setting_door2_record_enable_btn_create(lv_obj_t *par)
{
	lv_obj_t *parent = lv_obj_create(par, NULL); // hlf
	lv_obj_set_size(parent, 622, 72);
	lv_obj_set_pos(parent, 0, 75 * 10);
	lv_obj_set_style_local_bg_opa(parent, LV_BTN_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_style_local_bg_color(parent, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_obj_set_style_local_bg_color(parent, LV_BTN_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0x5b5b5b));
	lv_obj_set_style_local_value_str(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LANGUAGE_DOOR2_POWER));
	lv_obj_set_style_local_value_font(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_align(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_IN_LEFT_MID);
	lv_obj_set_style_local_value_ofs_x(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 30);
	lv_obj_set_style_local_value_color(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff)); /* 白色 */
	lv_obj_set_id(parent, LAYOUT_SETTING_ETC_OBJ_DOOR2_POWER);
	lv_obj_set_style_local_border_width(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
	lv_obj_set_style_local_border_color(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x32, 0x32, 0x37));
	lv_obj_set_style_local_border_color(parent, LV_OBJ_PART_MAIN, LV_STATE_PRESSED, lv_color_make(0x22, 0x22, 0x27));
	lv_obj_set_style_local_border_side(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_BORDER_SIDE_BOTTOM);
	
	static obj_click_data click_data = obj_click_data_up_create(layout_setting_door2_record_enable_btn_up);
	door2_sw = setting_btn_sub_switch_create(parent, &OFF_label3, user_data_get()->door2_reach_enable, 0, 0, 622, 75, &click_data);
}

static void layout_setting_nobody_at_home_btn_create(lv_obj_t *par)
{
	lv_obj_t *parent = lv_obj_create(par, NULL); // hlf
	lv_obj_set_size(parent, 622, 72);
	lv_obj_set_pos(parent, 0, 75 * 11);
	lv_obj_set_style_local_bg_opa(parent, LV_BTN_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_style_local_bg_color(parent, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff));
	lv_obj_set_style_local_bg_color(parent, LV_BTN_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0x5b5b5b));
	lv_obj_set_style_local_value_str(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAYOUT_NOBODY_AT_HOME_ID));
	lv_obj_set_style_local_value_font(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_align(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_IN_LEFT_MID);
	lv_obj_set_style_local_value_ofs_x(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 30);
	lv_obj_set_style_local_value_color(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0xff, 0xff, 0xff)); /* 白色 */
	lv_obj_set_id(parent, LAYOUT_SETTING_ETC_OBJ_NOBODY_AT_HOME);
	lv_obj_set_style_local_border_width(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
	lv_obj_set_style_local_border_color(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x32, 0x32, 0x37));
	lv_obj_set_style_local_border_color(parent, LV_OBJ_PART_MAIN, LV_STATE_PRESSED, lv_color_make(0x22, 0x22, 0x27));
	lv_obj_set_style_local_border_side(parent, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_BORDER_SIDE_BOTTOM);
	
	static obj_click_data click_data = obj_click_data_up_create(layout_setting_nobody_at_home_btn_up);
	nobody_tip_sw = setting_btn_sub_switch_create(parent, &OFF_label2, user_data_get()->nobody_message, 0, 0, 622, 75, &click_data);
}

static void right_btn_bg_color_display(int right_obj_flag, lv_obj_t *btn1, lv_obj_t *btn2, lv_obj_t *btn3, lv_obj_t *btn4, lv_obj_t *btn5, lv_obj_t *btn6, 
lv_obj_t *btn7, lv_obj_t *btn8, lv_obj_t *btn9, lv_obj_t *btn10, lv_obj_t *btn11, lv_obj_t *btn12)
{
	lv_obj_t *page = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_ETC_OBJ_PAGE_ID);
	lv_obj_t *language_text = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_LANGUAGE_TEXT_ID);
	lv_obj_t *room_text = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_OBJ_DEVICE_ID_ID);
	lv_obj_t *door1_text = lv_obj_get_child_form_id(page, DOOR_1_OPEN_TIME_TEXT_ID);
	lv_obj_t *door2_text = lv_obj_get_child_form_id(page, DOOR_2_OPEN_TIME_TEXT_ID);

	lv_obj_t *door1_label = lv_obj_get_child_form_id(page, DOOR_1_OPEN_TIME_TEXT_ID);
	lv_obj_t *door2_label = lv_obj_get_child_form_id(page, DOOR_2_OPEN_TIME_TEXT_ID);
	if (right_obj_flag == 0)
	{
		if (OWNID == 1)
		{
			lv_obj_set_hidden(language_text, false);
			lv_obj_set_hidden(room_text, false);
			lv_obj_set_hidden(door1_text, false);
			// lv_obj_set_hidden(home_mode_text, true);
			lv_obj_set_y(door2_text, (75 * 3)+22);

			lv_obj_set_hidden(btn1, false);
			lv_obj_set_hidden(btn2, false);
			lv_obj_set_hidden(btn3, false);
			lv_obj_set_hidden(btn4, false);
			lv_obj_set_hidden(btn5, false);
			lv_obj_set_hidden(btn6, false);
			lv_obj_set_y(btn4, 75 * 3);
			lv_obj_set_y(btn5, 75 * 4);
			lv_obj_set_y(btn6, 75 * 5);
			lv_obj_set_y(btn7, 75 * 6);
			lv_obj_set_y(btn8, 75 * 7);
			lv_obj_set_y(btn9, 75 * 8);
			lv_obj_set_y(btn10, 75 * 9);
			lv_obj_set_state(btn1, LV_STATE_CHECKED);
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
			lv_obj_set_hidden(btn7, true);
			lv_obj_set_hidden(btn11, true);
			lv_obj_set_hidden(btn12, true);
		}
		else
		{
			lv_obj_set_state(btn1, LV_STATE_CHECKED);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn12, LV_STATE_DEFAULT);

			lv_obj_set_hidden(btn1, false);
			lv_obj_set_hidden(btn2, false);
			lv_obj_set_hidden(btn3, false);
			lv_obj_set_hidden(btn4, false);
			lv_obj_set_hidden(btn8, false);
			lv_obj_set_hidden(btn9, false);
			// lv_obj_set_hidden(btn11, true);
			lv_obj_set_hidden(btn12, true);


			lv_obj_set_hidden(language_text, false);
			lv_obj_set_hidden(room_text, false);
			lv_obj_set_hidden(door1_text, false);
			lv_obj_set_y(door2_text, (75 * 3)+22);
		}
	}
	if (right_obj_flag == 1)
	{
		if (OWNID == 1)
		{
			lv_obj_set_hidden(language_text, false);
			lv_obj_set_hidden(room_text, false);
			lv_obj_set_hidden(door1_text, false);
			// lv_obj_set_hidden(home_mode_text, true);
			lv_obj_set_y(door2_text, (75 * 3)+22);

			lv_obj_set_hidden(btn1, false);
			lv_obj_set_hidden(btn2, false);
			lv_obj_set_hidden(btn3, false);
			lv_obj_set_hidden(btn4, false);
			lv_obj_set_y(btn4, 75 * 3);
			lv_obj_set_y(btn5, 75 * 4);
			lv_obj_set_y(btn6, 75 * 5);
			lv_obj_set_y(btn7, 75 * 6);
			lv_obj_set_y(btn8, 75 * 7);
			lv_obj_set_y(btn9, 75 * 8);
			lv_obj_set_y(btn10, 75 * 9);
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_CHECKED);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn5, LV_STATE_DEFAULT);
			lv_obj_set_state(btn6, LV_STATE_DEFAULT);
			lv_obj_set_state(btn7, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn10, LV_STATE_DEFAULT);
			lv_obj_set_state(btn11, LV_STATE_DEFAULT);
		}
		else
		{
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_CHECKED);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn12, LV_STATE_DEFAULT);
		}
		lv_obj_set_style_local_text_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (right_obj_flag == 2)
	{
		if (OWNID == 1)
		{
			lv_obj_set_hidden(language_text, false);
			lv_obj_set_hidden(room_text, false);
			lv_obj_set_hidden(door1_text, false);
			// lv_obj_set_hidden(home_mode_text, true);
			lv_obj_set_y(door2_text, (75 * 3)+22);

			lv_obj_set_hidden(btn1, false);
			lv_obj_set_hidden(btn2, false);
			lv_obj_set_hidden(btn3, false);
			lv_obj_set_hidden(btn4, false);
			lv_obj_set_y(btn4, 75 * 3);
			lv_obj_set_y(btn5, 75 * 4);
			lv_obj_set_y(btn6, 75 * 5);
			lv_obj_set_y(btn7, 75 * 6);
			lv_obj_set_y(btn8, 75 * 7);
			lv_obj_set_y(btn9, 75 * 8);
			lv_obj_set_y(btn10, 75 * 9);
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_CHECKED);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn5, LV_STATE_DEFAULT);
			lv_obj_set_state(btn6, LV_STATE_DEFAULT);
			lv_obj_set_state(btn7, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn10, LV_STATE_DEFAULT);
			lv_obj_set_state(btn11, LV_STATE_DEFAULT);
			lv_obj_set_hidden(btn7, true);
		}
		else
		{
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_CHECKED);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn12, LV_STATE_DEFAULT);
		}

		lv_obj_set_style_local_text_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		lv_obj_set_style_local_text_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (right_obj_flag == 3)
	{
		if (OWNID == 1)
		{
			lv_obj_set_hidden(language_text, false);
			lv_obj_set_hidden(room_text, false);
			lv_obj_set_hidden(door1_text, false);
			// lv_obj_set_hidden(home_mode_text, true);
			lv_obj_set_y(door2_text, (75 * 3)+22);

			lv_obj_set_hidden(btn1, false);
			lv_obj_set_hidden(btn2, false);
			lv_obj_set_hidden(btn3, false);
			lv_obj_set_hidden(btn4, false);
			lv_obj_set_y(btn4, 75 * 3);
			lv_obj_set_y(btn5, 75 * 4);
			lv_obj_set_y(btn6, 75 * 5);
			lv_obj_set_y(btn7, 75 * 6);
			lv_obj_set_y(btn8, 75 * 7);
			lv_obj_set_y(btn9, 75 * 8);
			lv_obj_set_y(btn10, 75 * 9);
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_CHECKED);
			lv_obj_set_state(btn5, LV_STATE_DEFAULT);
			lv_obj_set_state(btn6, LV_STATE_DEFAULT);
			lv_obj_set_state(btn7, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn10, LV_STATE_DEFAULT);
			lv_obj_set_state(btn11, LV_STATE_DEFAULT);
			lv_obj_set_hidden(btn7, true);
		}
		else
		{
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_CHECKED);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn12, LV_STATE_DEFAULT);
		}

		lv_obj_set_style_local_text_color(door1_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_text_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}
	if (right_obj_flag == 4)
	{
		if (OWNID == 1)
		{
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn5, LV_STATE_CHECKED);
			lv_obj_set_state(btn6, LV_STATE_DEFAULT);
			lv_obj_set_state(btn7, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn10, LV_STATE_DEFAULT);
			lv_obj_set_state(btn11, LV_STATE_DEFAULT);
		}
		else
		{
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_CHECKED);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn12, LV_STATE_DEFAULT);
		}
		lv_obj_set_style_local_text_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (right_obj_flag == 5)
	{
		if (OWNID == 1)
		{
			lv_obj_set_hidden(language_text, false);
			lv_obj_set_hidden(room_text, false);
			lv_obj_set_hidden(door1_text, false);
			// lv_obj_set_hidden(home_mode_text, true);
			lv_obj_set_y(door2_text, (75 * 3)+22);

			lv_obj_set_hidden(btn1, false);
			lv_obj_set_hidden(btn2, false);
			lv_obj_set_hidden(btn3, false);
			lv_obj_set_hidden(btn4, false);
			lv_obj_set_hidden(btn5, false);
			lv_obj_set_hidden(btn6, false);
			lv_obj_set_y(btn4, 75 * 3);
			lv_obj_set_y(btn5, 75 * 4);
			lv_obj_set_y(btn6, 75 * 5);
			lv_obj_set_y(btn7, 75 * 6);
			lv_obj_set_y(btn8, 75 * 7);
			lv_obj_set_y(btn9, 75 * 8);
			lv_obj_set_y(btn10, 75 * 9);
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn5, LV_STATE_DEFAULT);
			lv_obj_set_state(btn6, LV_STATE_CHECKED);
			lv_obj_set_state(btn7, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn10, LV_STATE_DEFAULT);
			lv_obj_set_state(btn11, LV_STATE_DEFAULT);
			lv_obj_set_hidden(btn7, true);
			lv_obj_set_hidden(btn11, true);
			lv_obj_set_hidden(btn12, true);
		}
		else
		{
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_CHECKED);
			lv_obj_set_state(btn12, LV_STATE_DEFAULT);

			lv_obj_set_hidden(btn1, false);
			lv_obj_set_hidden(btn2, false);
			lv_obj_set_hidden(btn3, false);
			lv_obj_set_hidden(btn4, false);
			lv_obj_set_hidden(btn8, false);
			lv_obj_set_hidden(btn9, false);
			// lv_obj_set_hidden(btn11, true);
			lv_obj_set_hidden(btn12, true);

			lv_obj_set_hidden(language_text, false);
			lv_obj_set_hidden(room_text, false);
			lv_obj_set_hidden(door1_text, false);
			lv_obj_set_y(door2_text, (75 * 3)+22);
		}
	}
	if (right_obj_flag == 6)
	{
		if (OWNID == 1)
		{
			lv_obj_set_hidden(language_text, true);
			lv_obj_set_hidden(room_text, true);
			lv_obj_set_hidden(door1_text, true);
			lv_obj_set_hidden(door2_text, true);
			lv_obj_set_y(door2_text, 22);

			lv_obj_set_hidden(btn1, true);
			lv_obj_set_hidden(btn2, true);
			lv_obj_set_hidden(btn3, true);
			lv_obj_set_hidden(btn4, true);
			lv_obj_set_hidden(btn5, true);
			lv_obj_set_hidden(btn6, true);
			lv_obj_set_y(btn7, 0);
			lv_obj_set_y(btn8, 75 * 1);
			lv_obj_set_y(btn9, 75 * 2);
			lv_obj_set_y(btn10, 75 * 3);
			lv_obj_set_y(btn11, 75 * 4);
			lv_obj_set_y(btn12, 75 * 5);
			lv_obj_set_state(btn1, LV_STATE_DEFAULT);
			lv_obj_set_state(btn2, LV_STATE_DEFAULT);
			lv_obj_set_state(btn3, LV_STATE_DEFAULT);
			lv_obj_set_state(btn4, LV_STATE_DEFAULT);
			lv_obj_set_state(btn5, LV_STATE_DEFAULT);
			lv_obj_set_state(btn6, LV_STATE_DEFAULT);
			lv_obj_set_state(btn7, LV_STATE_CHECKED);
			lv_obj_set_state(btn8, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn10, LV_STATE_DEFAULT);
			lv_obj_set_state(btn11, LV_STATE_DEFAULT);
			lv_obj_set_state(btn12, LV_STATE_DEFAULT);
			lv_obj_set_hidden(btn7, false);
			lv_obj_set_hidden(btn8, false);
			lv_obj_set_hidden(btn9, false);
			lv_obj_set_hidden(btn10, false);
			lv_obj_set_hidden(btn11, false);
			lv_obj_set_hidden(btn12, false);
		}
		else
		{
			lv_obj_set_hidden(btn1, true);
			lv_obj_set_hidden(btn2, true);
			lv_obj_set_hidden(btn3, true);
			lv_obj_set_hidden(btn4, true);
			lv_obj_set_hidden(btn8, true);
			lv_obj_set_hidden(btn9, true);
			// lv_obj_set_hidden(btn11, false);
			lv_obj_set_hidden(btn12, false);

			lv_obj_set_hidden(language_text, true);
			lv_obj_set_hidden(room_text, true);
			lv_obj_set_hidden(door1_text, true);
			lv_obj_set_y(door2_text, 22);
			lv_obj_set_y(btn12, 75 * 0);
			// lv_obj_set_y(btn11, 75 * 1);

			lv_obj_set_state(btn12, LV_STATE_CHECKED);
			// lv_obj_set_state(btn12, LV_STATE_DEFAULT);
		}
	}
	if (right_obj_flag == 7)
	{
		lv_obj_set_hidden(btn1, true);
		lv_obj_set_hidden(btn2, true);
		lv_obj_set_hidden(btn3, true);
		lv_obj_set_hidden(btn4, true);
		lv_obj_set_hidden(btn5, true);
		lv_obj_set_hidden(btn6, true);
		lv_obj_set_y(btn7, 0);
		lv_obj_set_y(btn8, 75 * 1);
		lv_obj_set_y(btn9, 75 * 2);
		lv_obj_set_y(btn10, 75 * 3);
		lv_obj_set_y(btn11, 75 * 4);
		lv_obj_set_y(btn12, 75 * 5);
		lv_obj_set_state(btn1, LV_STATE_DEFAULT);
		lv_obj_set_state(btn2, LV_STATE_DEFAULT);
		lv_obj_set_state(btn3, LV_STATE_DEFAULT);
		lv_obj_set_state(btn4, LV_STATE_DEFAULT);
		lv_obj_set_state(btn5, LV_STATE_DEFAULT);
		lv_obj_set_state(btn6, LV_STATE_DEFAULT);
		lv_obj_set_state(btn7, LV_STATE_DEFAULT);
		lv_obj_set_state(btn8, LV_STATE_CHECKED);
		lv_obj_set_state(btn9, LV_STATE_DEFAULT);
		lv_obj_set_state(btn10, LV_STATE_DEFAULT);
		lv_obj_set_state(btn11, LV_STATE_DEFAULT);
		lv_obj_set_state(btn12, LV_STATE_DEFAULT);
		lv_obj_set_style_local_text_color(door2_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		// lv_obj_set_style_local_text_color(home_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (right_obj_flag == 8)
	{
		lv_obj_set_hidden(language_text, true);
		lv_obj_set_hidden(room_text, true);
		lv_obj_set_hidden(door1_text, true);
		// lv_obj_set_hidden(home_mode_text, false);
		lv_obj_set_y(door2_text, 22);
		// lv_obj_set_y(home_mode_text, (75 * 5)+22);

		lv_obj_set_hidden(btn1, true);
		lv_obj_set_hidden(btn2, true);
		lv_obj_set_hidden(btn3, true);
		lv_obj_set_hidden(btn4, true);
		lv_obj_set_hidden(btn5, true);
		lv_obj_set_hidden(btn6, true);
		lv_obj_set_y(btn7, 0);
		lv_obj_set_y(btn8, 75 * 1);
		lv_obj_set_y(btn9, 75 * 2);
		lv_obj_set_y(btn10, 75 * 3);
		lv_obj_set_y(btn11, 75 * 4);
		lv_obj_set_y(btn12, 75 * 5);
		lv_obj_set_state(btn1, LV_STATE_DEFAULT);
		lv_obj_set_state(btn2, LV_STATE_DEFAULT);
		lv_obj_set_state(btn3, LV_STATE_DEFAULT);
		lv_obj_set_state(btn4, LV_STATE_DEFAULT);
		lv_obj_set_state(btn5, LV_STATE_DEFAULT);
		lv_obj_set_state(btn6, LV_STATE_DEFAULT);
		lv_obj_set_state(btn7, LV_STATE_DEFAULT);
		lv_obj_set_state(btn8, LV_STATE_DEFAULT);
		lv_obj_set_state(btn9, LV_STATE_CHECKED);
		lv_obj_set_state(btn10, LV_STATE_DEFAULT);
		lv_obj_set_state(btn11, LV_STATE_DEFAULT);
		lv_obj_set_state(btn12, LV_STATE_DEFAULT);
		lv_obj_set_hidden(btn7, false);
		// lv_obj_set_style_local_text_color(home_label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}
	if (right_obj_flag == 9)
	{
		lv_obj_set_hidden(language_text, true);
		lv_obj_set_hidden(room_text, true);
		lv_obj_set_hidden(door1_text, true);
		// lv_obj_set_hidden(home_mode_text, false);
		lv_obj_set_y(door2_text, 22);
		// lv_obj_set_y(home_mode_text, (75 * 5)+22);

		lv_obj_set_hidden(btn1, true);
		lv_obj_set_hidden(btn2, true);
		lv_obj_set_hidden(btn3, true);
		lv_obj_set_hidden(btn4, true);
		lv_obj_set_hidden(btn5, true);
		lv_obj_set_hidden(btn6, true);
		lv_obj_set_y(btn7, 0);
		lv_obj_set_y(btn8, 75 * 1);
		lv_obj_set_y(btn9, 75 * 2);
		lv_obj_set_y(btn10, 75 * 3);
		lv_obj_set_y(btn11, 75 * 4);
		lv_obj_set_y(btn12, 75 * 5);
		lv_obj_set_state(btn1, LV_STATE_DEFAULT);
		lv_obj_set_state(btn2, LV_STATE_DEFAULT);
		lv_obj_set_state(btn3, LV_STATE_DEFAULT);
		lv_obj_set_state(btn4, LV_STATE_DEFAULT);
		lv_obj_set_state(btn5, LV_STATE_DEFAULT);
		lv_obj_set_state(btn6, LV_STATE_DEFAULT);
		lv_obj_set_state(btn7, LV_STATE_DEFAULT);
		lv_obj_set_state(btn8, LV_STATE_DEFAULT);
		lv_obj_set_state(btn9, LV_STATE_DEFAULT);
		lv_obj_set_state(btn10, LV_STATE_CHECKED);
		lv_obj_set_state(btn11, LV_STATE_DEFAULT);
		lv_obj_set_state(btn12, LV_STATE_DEFAULT);
		lv_obj_set_hidden(btn7, false);
		lv_obj_set_hidden(btn10, false);
	}
	if (right_obj_flag == 10)
	{
		lv_obj_set_hidden(language_text, true);
		lv_obj_set_hidden(room_text, true);
		lv_obj_set_hidden(door1_text, true);
		lv_obj_set_y(door2_text, 22);

		lv_obj_set_hidden(btn1, true);
		lv_obj_set_hidden(btn2, true);
		lv_obj_set_hidden(btn3, true);
		lv_obj_set_hidden(btn4, true);
		lv_obj_set_hidden(btn5, true);
		lv_obj_set_hidden(btn6, true);
		lv_obj_set_y(btn7, 0);
		lv_obj_set_y(btn8, 75 * 1);
		lv_obj_set_y(btn9, 75 * 2);
		lv_obj_set_y(btn10, 75 * 3);
		lv_obj_set_y(btn11, 75 * 4);
		lv_obj_set_y(btn12, 75 * 5);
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
		lv_obj_set_state(btn11, LV_STATE_CHECKED);
		lv_obj_set_state(btn12, LV_STATE_DEFAULT);
		lv_obj_set_hidden(btn7, false);
		lv_obj_set_hidden(btn10, false);
		lv_obj_set_hidden(btn11, false);
		lv_obj_set_hidden(btn12, false);
	}
	if (right_obj_flag == 11)
	{
		lv_obj_set_hidden(language_text, true);
		lv_obj_set_hidden(room_text, true);
		lv_obj_set_hidden(door1_text, true);
		lv_obj_set_y(door2_text, 22);

		lv_obj_set_hidden(btn1, true);
		lv_obj_set_hidden(btn2, true);
		lv_obj_set_hidden(btn3, true);
		lv_obj_set_hidden(btn4, true);
		lv_obj_set_hidden(btn5, true);
		lv_obj_set_hidden(btn6, true);
		lv_obj_set_y(btn7, 0);
		lv_obj_set_y(btn8, 75 * 1);
		lv_obj_set_y(btn9, 75 * 2);
		lv_obj_set_y(btn10, 75 * 3);
		lv_obj_set_y(btn11, 75 * 4);
		lv_obj_set_y(btn12, 75 * 5);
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
		lv_obj_set_state(btn12, LV_STATE_CHECKED);
		lv_obj_set_hidden(btn7, false);
		lv_obj_set_hidden(btn9, false);
		lv_obj_set_hidden(btn10, false);
		lv_obj_set_hidden(btn11, false);
		lv_obj_set_hidden(btn12, false);
	}
	
}

static bool msg_flag = false;
static void right_obj_btn_up(int right_obj_flag, lv_obj_t *btn1, lv_obj_t *btn2, lv_obj_t *btn3,
							 lv_obj_t *btn4, lv_obj_t *btn5, lv_obj_t *btn6, lv_obj_t *btn7, lv_obj_t *btn8, lv_obj_t *btn9)
{
	if (right_obj_flag == 0)
	{
		setting_etc_language_btn_up(btn1);
	}
	else if (right_obj_flag == 1)
	{
		setting_etc_id_btn_up(btn2);
	}
	else if (right_obj_flag == 2)
	{
		setting_etc_door1_open_time_btn_up(btn3);
	}
	else if (right_obj_flag == 3)
	{
		setting_etc_door2_open_time_btn_up(btn4);
	}
	else if (right_obj_flag == 4)
	{
		if (OWNID == 1)
		{
			setting_etc_security_password_btn_up(btn5);
		}
		else
		{
			setting_etc_system_click_func(btn8);
		}
	}
	else if (right_obj_flag == 5)
	{
		if (OWNID == 1)
		{
			setting_etc_system_reset_btn_up(btn6);
			msg_flag = true;
		}
		else
		{
			setting_system_time_set_btn_up(btn9);
		}
	}
	else if (right_obj_flag == 6)
	{
		if (OWNID == 1)
			setting_etc_alarm_btn_up(btn7);
		else
			layout_setting_nobody_at_home_btn_up(nobody_tip_sw);
	}
	else if (right_obj_flag == 7)
	{
		setting_etc_system_click_func(btn8);
	}
	else if (right_obj_flag == 8)
	{
		setting_system_time_set_btn_up(btn9);
	}
	else if (right_obj_flag == 9)
	{
		layout_setting_door1_record_enable_btn_up(door1_sw);
	}
	else if (right_obj_flag == 10)
	{
		layout_setting_door2_record_enable_btn_up(door2_sw);
	}
	else if (right_obj_flag == 11)
	{
		layout_setting_nobody_at_home_btn_up(nobody_tip_sw);
	}
}

static bool selete_right_flag = false;
static bool reset_flag = true;
static int right_obj_flag = 0;
extern int setting_modules_flag; // 设置界面模块选择标志
extern lv_obj_t *playback_cancel_btn;
extern lv_obj_t *playback_confirm_btn;
static void layout_setting_record_cb(unsigned int key)
{
	lv_obj_t *btn1 = NULL;
	lv_obj_t *btn2 = NULL;
	lv_obj_t *btn3 = NULL;
	lv_obj_t *btn4 = NULL;
	lv_obj_t *btn5 = NULL;
	lv_obj_t *btn6 = NULL;
	lv_obj_t *btn7 = NULL;
	lv_obj_t *btn8 = NULL;
	lv_obj_t *btn9 = NULL;
	lv_obj_t *btn10 = NULL;
	lv_obj_t *btn11 = NULL;
	lv_obj_t *btn12 = NULL;
	lv_obj_t *time = NULL;
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *page = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_ETC_OBJ_PAGE_ID);
	if (OWNID == 1)
	{
		btn1 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN1_ID);
		btn2 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN2_ID);
		btn3 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN3_ID);
		btn4 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN4_ID);
		btn5 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN5_ID);
		btn6 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN6_ID);
		btn7 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN7_ID);
		btn8 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN8_ID);
		btn9 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN9_ID);
		btn10 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_OBJ_DOOR_POWER);
		btn11 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_OBJ_DOOR2_POWER);
		btn12 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_OBJ_NOBODY_AT_HOME);
		time = lv_obj_get_child_form_id(page, SETTING_DATE_SYSTEM_TIME_OBJ_ID);
	}
	else
	{
		btn1 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN1_ID);
		btn2 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN2_ID);
		btn3 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN3_ID);
		btn4 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN4_ID);
		btn8 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_BTN8_ID);
		btn12 = lv_obj_get_child_form_id(page, LAYOUT_SETTING_ETC_OBJ_NOBODY_AT_HOME);
		time = lv_obj_get_child_form_id(page, SETTING_DATE_SYSTEM_TIME_OBJ_ID);
	}
	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if (selete_right_flag == false && msg_flag == false)
		{
			setting_modules_flag--;
			if (setting_modules_flag < 0)
				setting_modules_flag = 5;
			setting_goto_layout(setting_modules_flag);
		}
		else if (selete_right_flag == true && msg_flag == false)
		{
			right_obj_flag--;
			if (OWNID == 1 && right_obj_flag < 0)
			{
				right_obj_flag = 11;
			}
			if (OWNID != 1 && right_obj_flag < 0)
			{
				right_obj_flag = 6;
			}
			right_btn_bg_color_display(right_obj_flag, btn1, btn2, btn3, btn4, btn5, btn6, btn7, btn8, time, btn10, btn11, btn12);
		}
		else if (msg_flag == true)
		{
			reset_flag = false;
			lv_obj_set_state(playback_cancel_btn, LV_STATE_CHECKED);
			lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if (selete_right_flag == false)
		{
			selete_right_flag = true;
			if (btn1 != NULL)
			{
				lv_obj_set_state(btn1, LV_STATE_CHECKED);
			}
		}
		else if (selete_right_flag == true && msg_flag == false)
		{
			right_obj_btn_up(right_obj_flag, btn1, btn2, btn3, btn4, btn5, btn6, btn7, btn8, time);
		}
		else if (msg_flag == true)
		{
			if (reset_flag == true)
				setting_etc_msg_reset_system_confirm_btn_up(playback_confirm_btn);
			else
				setting_etc_msg_cancel_btn_up(playback_confirm_btn);
			reset_flag = true;
			msg_flag = false;
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if (selete_right_flag == false && msg_flag == false)
		{
			setting_modules_flag++;
			if (setting_modules_flag > 5)
				setting_modules_flag = 0;
			setting_goto_layout(setting_modules_flag);
		}
		else if (selete_right_flag == true && msg_flag == false)
		{
			right_obj_flag++;
			if (OWNID == 1 && right_obj_flag > 11)
			{
				right_obj_flag = 0;
			}
			if (OWNID != 1 && right_obj_flag > 6)
			{
				right_obj_flag = 0;
			}
			right_btn_bg_color_display(right_obj_flag, btn1, btn2, btn3, btn4, btn5, btn6, btn7, btn8, time, btn10, btn11, btn12);
		}
		else if (msg_flag == true)
		{
			reset_flag = true;
			lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
			lv_obj_set_state(playback_confirm_btn, LV_STATE_CHECKED);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		selete_right_flag = false;
		right_obj_flag = 0;
		if(OWNID == 1)
		{
			lv_obj_set_state(btn5, LV_STATE_DEFAULT);
			lv_obj_set_state(btn6, LV_STATE_DEFAULT);
			lv_obj_set_state(btn7, LV_STATE_DEFAULT);
			lv_obj_set_state(btn9, LV_STATE_DEFAULT);
			lv_obj_set_state(btn10, LV_STATE_DEFAULT);
		}
		lv_obj_set_state(btn1, LV_STATE_DEFAULT);
		lv_obj_set_state(btn2, LV_STATE_DEFAULT);
		lv_obj_set_state(btn3, LV_STATE_DEFAULT);
		lv_obj_set_state(btn4, LV_STATE_DEFAULT);
		lv_obj_set_state(btn8, LV_STATE_DEFAULT);
		lv_obj_set_state(time, LV_STATE_DEFAULT);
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

static void LAYOUT_ENTER_FUNC(setting_etc)
{
	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(NULL);

	setting_main_btn_create(5);

	lv_obj_t *page = setting_page_obj_create();

	setting_etc_language_btn_create(page);
	setting_etc_id_btn_create(page);
	setting_etc_door1_open_time_btn_create(page);
	setting_etc_door2_open_time_btn_create(page);

	if (OWNID == 1)
	{
		setting_etc_security_password_btn_create(page);
		setting_etc_system_reset_btn_create(page);
		setting_etc_alarm_btn_create(page);

		layout_setting_door1_record_enable_btn_create(page);
		layout_setting_door2_record_enable_btn_create(page);
	}
	setting_etc_system_btn_create(page);
	setting_etc_home_mode_btn_create(page);
	setting_time_system_time_btn_create(page);
	layout_setting_nobody_at_home_btn_create(page);

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);

	layout_button_callback_register(layout_setting_record_cb);
}

static void LAYOUT_QUIT_FUNC(setting_etc)
{
	selete_right_flag = false;
	msg_flag = false;
	reset_flag = true;
	right_obj_flag = 0;
	layout_button_callback_register(NULL);
}

CREATE_LAYOUT(setting_etc);