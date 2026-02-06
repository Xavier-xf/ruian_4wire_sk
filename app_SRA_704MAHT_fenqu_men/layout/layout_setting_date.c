#include "layout_define.h"

#define SETTING_DATE_SYSTEM_TIME_OBJ_ID 0X01
#define SETTING_DATE_SYNC_TIME_OBJ_ID 0X02
#define LAYOUT_SETTING_ETC_HOME_MODE_TEXT_ID 0x03  
#define LAYOUT_SETTING_ETC_BTN9_ID 0x04

static void setting_system_time_set_btn_up(lv_obj_t* obj)
{
    setting_time_enter_flag_set(0x02);
    goto_layout(pLAYOUT(setting_time));
}

static void setting_time_system_time_btn_create(void)
{
    static obj_click_data click_data = obj_click_data_up_create(setting_system_time_set_btn_up);
    lv_obj_t * obj = setting_right_btn_base_create(NULL, 346, 75, 622, 72, lang_str_get(SETTING_DATE_LANG_ID_SYS_TIME), NULL, &click_data, 0); 
	lv_obj_set_id(obj, SETTING_DATE_SYSTEM_TIME_OBJ_ID);
	lv_obj_set_hidden(obj, true);
}



static void setting_date_time_syncbtn_btn_up(lv_obj_t* obj)
{
    struct tm tm;
    user_time_read(&tm);
    intercom_user_time_sync_send(CODE_ALL_ID, &tm);
}

static void setting_date_time_syncbtn_creat(void)
{
    static obj_click_data click_data = obj_click_data_up_create(setting_date_time_syncbtn_btn_up);
    lv_obj_t * obj = setting_right_btn_base_create(NULL, 346, 75*2, 622, 72, lang_str_get(LAN_SYNC_TIME), NULL, &click_data, 0); 
	lv_obj_set_id(obj, SETTING_DATE_SYNC_TIME_OBJ_ID);
	lv_obj_set_hidden(obj, true);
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
	lv_obj_t *text = lv_obj_get_child_form_id(obj->parent, LAYOUT_SETTING_ETC_HOME_MODE_TEXT_ID);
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

	lv_label_set_text(text, lang_str_get(home_mode_lan));
}

static void setting_etc_home_mode_btn_create()
{
	static obj_click_data click_data = obj_click_data_up_create(setting_etc_home_mode_btn_up);
	lv_obj_t *btn = setting_right_btn_base_create(NULL, 346, 75, 622, 75,
												  lang_str_get(LANGUAGE_HOME_MODE),
												  NULL,
												  &click_data,
												  0); // lang_str_get(LAN_AT_HOME)
	lv_obj_set_id(btn, LAYOUT_SETTING_ETC_BTN9_ID);
	setting_etc_home_mode_btn_label_create(btn, LAYOUT_SETTING_ETC_HOME_MODE_TEXT_ID);
}


static bool selete_right_flag = false;
extern int setting_modules_flag;//设置界面模块选择标志
static void layout_setting_date_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	// lv_obj_t *time1 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_DATE_SYSTEM_TIME_OBJ_ID);
	// lv_obj_t *time2 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_DATE_SYNC_TIME_OBJ_ID);
	lv_obj_t *btn = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_ETC_BTN9_ID);
	lv_obj_t *home_label = lv_obj_get_child_form_id(btn->parent, LAYOUT_SETTING_ETC_HOME_MODE_TEXT_ID);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if(selete_right_flag == false)
		{
			setting_modules_flag--;
			if(setting_modules_flag < 0)
				setting_modules_flag = 5;
			setting_goto_layout(setting_modules_flag);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if(selete_right_flag == false)
		{
			selete_right_flag = true;
			lv_obj_set_state(btn, LV_STATE_CHECKED);
			lv_obj_set_style_local_text_color(home_label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		}
		else
		{
			setting_etc_home_mode_btn_up(btn);
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if(selete_right_flag == false)
		{
			setting_modules_flag++;
			if(setting_modules_flag > 5)
				setting_modules_flag = 0;
			setting_goto_layout(setting_modules_flag);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		selete_right_flag = false;
		lv_obj_set_state(btn, LV_STATE_DEFAULT);
		lv_obj_set_style_local_text_color(home_label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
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


static void LAYOUT_ENTER_FUNC(setting_date_time)
{

    setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
    setting_cancel_btn_create(NULL);

    setting_main_btn_create(3);

    setting_time_system_time_btn_create();
	setting_etc_home_mode_btn_create();

    if ((OWNID == 1))
    {
        setting_date_time_syncbtn_creat();
    }

    static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);

	layout_button_callback_register(layout_setting_date_cb);
}

static void LAYOUT_QUIT_FUNC(setting_date_time)
{
    selete_right_flag = false;
	layout_button_callback_register(NULL);
}


CREATE_LAYOUT(setting_date_time);