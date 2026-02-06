#if 0
#include "layout_define.h"
#include "wifi_api.h"
typedef enum
{
	WIFI_INPUT_SCR_ACT_OBJ_ID_HEAD_LABEL,
	WIFI_INPUT_SCR_ACT_OBJ_ID_INPUT_TXT,
	WIFI_INPUT_SCR_ACT_OBJ_ID_PWD_BTN,
	WIFI_INPUT_SCR_ACT_OBJ_ID_KEYBOARD,
	WIFI_INPUT_SCR_ACT_OBJ_ID_MSGDIALOG,
} wifi_input_scr_act_obj_id;

static unsigned char wifi_username[64] = {0};
static unsigned char wifi_password[64] = {0};

static bool layout_wif_input_textarea_display(void);
static void layout_wifi_input_head_display(void);
/***
**   日期:2022-06-06 15:34:38
**   作者: leo.liu
**   函数作用：外部输入用户名接口
**   参数说明:
***/
void layout_wifi_input_set_user_name(const unsigned char *name)
{
	memset((char *)wifi_username, 0, sizeof(wifi_username));
	strcpy((char *)wifi_username, (char *)name);
}
/***
**   日期:2022-06-06 15:34:54
**   作者: leo.liu
**   函数作用：设置模式
**   参数说明:0:输入用户名，1:输入密码
***/
static char wifi_input_mode = 0;
void layout_wifi_input_mode_set(char mode)
{
	wifi_input_mode = mode;
}

static void layout_wifi_input_cancel_btn_up(lv_obj_t *obj)
{
	// goto_layout(pLAYOUT(wifi_display));
}


static void wifi_input_msg_dialog_error_confirm_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(wifi_input));
	// setting_msgdialog_msg_bg_delete(WIFI_INPUT_SCR_ACT_OBJ_ID_MSGDIALOG);
}

static void wifi_input_animation_connecting_task(lv_task_t *task)
{
	bool conneted = 0;
	wifi_device_connection_stauts(NULL, NULL, NULL, &conneted, NULL);
	LOG_WHITE("connected:%d\n", conneted);
	
	if (conneted == true)
	{
		wifi_device_tmp_sync();
		/*****  tuya重连 *****/
		tuya_api_reconnect_network();
		goto_layout(pLAYOUT(wifi_display));
		msg_toast(lang_str_get(CONNECTION_SUCCEEDED), 0, 0, 0);
	}
	else
	{
		int *ploop = (int *)task->user_data;
		int loop = *ploop;
		if (loop > 15)
		{
			wifi_device_conneting();

			lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), WIFI_INPUT_SCR_ACT_OBJ_ID_MSGDIALOG);
			lv_obj_clean(parent);
			lv_task_del(task);

			setting_msgdialog_msg_confirm_btn_create(parent, wifi_input_msg_dialog_error_confirm_up);
			setting_msgdialog_msg_create(parent, lang_str_get(LAYOUT_WIFI_LANGUAGE_ID_NTWORK_ERROR));
			standby_timer_restart(true);
		}
		else
		{
			(*ploop)++;
		}
	}
}

/***
**   日期:2022-06-07 08:14:52
**   作者: leo.liu
**   函数作用：创建连接的消息框
**   参数说明:
***/
static void wifi_input_msg_dialog_display(void)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), WIFI_INPUT_SCR_ACT_OBJ_ID_MSGDIALOG);
	if (cont != NULL)
	{
		return;
	}

	loading_message(lang_str_get(LAYOUT_WIFI_LANGUAGE_ID_WIFI_CONNECTING),WIFI_INPUT_SCR_ACT_OBJ_ID_MSGDIALOG);

	static int loop_cont = 0;
	loop_cont = 0;
	standby_timer_close();
	lv_layout_task_create(wifi_input_animation_connecting_task, 1000, LV_TASK_PRIO_MID, &loop_cont);

	wifi_device_user_to_temp(wifi_username, wifi_password[0] == '\0' ? NULL : wifi_password);
	wifi_device_temp_conneting();

}

/*************************************************************************
 * @brief  键盘的确认按钮
 * @date   2022-10-20 20:38
 * @author xiaoele
 **************************************************************************/
static void wifi_input_kbd_ok_btn_up(void)
{
	LOG_WHITE("click \n");
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), WIFI_INPUT_SCR_ACT_OBJ_ID_INPUT_TXT);
	int pos = lv_textarea_get_cursor_pos(obj);
	if (wifi_input_mode == 0)
	{
		LOG_WHITE("mode is 0 \n");
		if (pos == 0)
		{
			LOG_WHITE("pos = 0 \n");
			return;
		}
		layout_wifi_input_set_user_name((const unsigned char *)lv_textarea_get_text(obj));
		layout_wifi_input_mode_set(1);
		layout_wifi_input_head_display();

		lv_obj_t *textarea = lv_obj_get_child_form_id(lv_scr_act(), WIFI_INPUT_SCR_ACT_OBJ_ID_INPUT_TXT);
		lv_textarea_set_text(textarea, "");
	}
	else if (wifi_input_mode == 1)
	{
		LOG_WHITE("mode is 1 \n");
		if ((pos < 8) && (pos != 0))
		{
			LOG_WHITE("pos < 8 \n");
			return;
		}
		memset(wifi_password, 0, sizeof(wifi_password));
		if (pos != 0)
		{
			strcpy((char *)wifi_password, lv_textarea_get_text(obj));
		}
		wifi_input_msg_dialog_display();
	}
}

static void wifi_input_keypad_event(lv_obj_t *kb, lv_state_t event)
{
	if (event != LV_EVENT_VALUE_CHANGED)
	{
		return;
	}

	if (event != LV_EVENT_VALUE_CHANGED)
		return;

	lv_keyboard_ext_t *ext = lv_obj_get_ext_attr(kb);
	uint16_t btn_id = lv_btnmatrix_get_active_btn(kb);
	if (btn_id == LV_BTNMATRIX_BTN_NONE)
		return;
	if (lv_btnmatrix_get_btn_ctrl(kb, btn_id, LV_BTNMATRIX_CTRL_HIDDEN | LV_BTNMATRIX_CTRL_DISABLED))
		return;
	if (lv_btnmatrix_get_btn_ctrl(kb, btn_id, LV_BTNMATRIX_CTRL_NO_REPEAT) && event == LV_EVENT_LONG_PRESSED_REPEAT)
		return;

	const char *txt = lv_btnmatrix_get_active_btn_text(kb);
	if (txt == NULL)
		return;

	if (strcmp(txt, "abc") == 0)
	{
		lv_keyboard_set_mode(kb, LV_KEYBOARD_MODE_TEXT_LOWER);
		return;
	}
	else if (strcmp(txt, "ABC") == 0)
	{
		lv_keyboard_set_mode(kb, LV_KEYBOARD_MODE_TEXT_UPPER);
		return;
	}
	else if (strcmp(txt, "1#") == 0)
	{
		lv_keyboard_set_mode(kb, LV_KEYBOARD_MODE_SPECIAL);
		return;
	}
	else if (strcmp(txt, "<-") == 0)
	{
		uint16_t cur = lv_textarea_get_cursor_pos(ext->ta);
		lv_textarea_set_cursor_pos(ext->ta, --cur);
		return;
	}
	else if (strcmp(txt, "->") == 0)
	{
		uint16_t cur = lv_textarea_get_cursor_pos(ext->ta);
		lv_textarea_set_cursor_pos(ext->ta, ++cur);
		return;
	}
	else if (strcmp(txt, "clear") == 0)
	{
		lv_textarea_set_text(ext->ta, "");
		return;
	}
	else if (strcmp(txt, "del") == 0)
	{
		lv_textarea_del_char(ext->ta);
		return;
	}
	else if (strcmp(txt, "ok") == 0)
	{
		wifi_input_kbd_ok_btn_up();
		return;
	}

	lv_textarea_add_text(ext->ta, txt);
	layout_wif_input_textarea_display();
}
/***
**   日期:2022-06-06 17:00:29
**   作者: leo.liu
**   函数作用：创建键盘
***/
static bool wifi_input_keypad_create(void)
{
	lv_obj_t *keyboard = lv_keyboard_create(lv_scr_act(), NULL);
	if (keyboard == NULL)
	{
		printf("create keyboard fail \n");
		return false;
	}

	lv_keyboard_set_mode(keyboard, LV_KEYBOARD_MODE_TEXT_LOWER);
	lv_obj_set_id(keyboard, WIFI_INPUT_SCR_ACT_OBJ_ID_KEYBOARD);
	lv_obj_set_size(keyboard, LV_HOR_RES_MAX, LV_VER_RES_MAX * 0.6);
	lv_obj_align(keyboard, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, 0);

	/*
	 *   设置键盘的颜色，属性等
	 */
	lv_obj_set_style_local_radius(keyboard, LV_KEYBOARD_PART_BTN, LV_STATE_DEFAULT, 4);
	lv_obj_set_style_local_bg_opa(keyboard, LV_KEYBOARD_PART_BG, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_opa(keyboard, LV_KEYBOARD_PART_BTN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(keyboard, LV_KEYBOARD_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0x202020));
	lv_obj_set_style_local_bg_color(keyboard, LV_KEYBOARD_PART_BTN, LV_STATE_DEFAULT, lv_color_hex(0x404040));
	lv_obj_set_style_local_bg_color(keyboard, LV_KEYBOARD_PART_BTN, LV_STATE_PRESSED, lv_color_hex(0x505050));

	/*
	 *   设置键盘的按键矩阵边距，
	 */
	lv_obj_set_style_local_pad_inner(keyboard, LV_KEYBOARD_PART_BG, LV_STATE_DEFAULT, 4);
	lv_obj_set_style_local_pad_top(keyboard, LV_KEYBOARD_PART_BG, LV_STATE_DEFAULT, 8);
	lv_obj_set_style_local_pad_left(keyboard, LV_KEYBOARD_PART_BG, LV_STATE_DEFAULT, 8);
	lv_obj_set_style_local_pad_right(keyboard, LV_KEYBOARD_PART_BG, LV_STATE_DEFAULT, 8);
	lv_obj_set_style_local_pad_bottom(keyboard, LV_KEYBOARD_PART_BG, LV_STATE_DEFAULT, 8);

	lv_obj_set_style_local_text_font(keyboard, LV_KEYBOARD_PART_BTN, LV_STATE_DEFAULT, FONT_SIZE(31));

	/*
	 *   设置键盘功能性键盘图标
	 */

	// static rom_bin_info info11 = rom_bin_info_get(ROM_UI_KBD_DELETE_PNG);
	// lv_keyboard_img_set(keyboard,11,&info11);

	// static rom_bin_info info22 = rom_bin_info_get(ROM_UI_KBD_ENTER_PNG);
	// lv_keyboard_img_set(keyboard, 22, &info22);

	// static rom_bin_info info35 = rom_bin_info_get(ROM_UI_KBD_CANCEL_PNG);
	// lv_keyboard_img_set(keyboard,35,&info35);

	// static rom_bin_info info36 = rom_bin_info_get(ROM_UI_KBD_LEFT_PNG);
	// lv_keyboard_img_set(keyboard,36,&info36);

	static rom_bin_info info37 = rom_bin_info_get(ROM_UI_KBD_SPACE_PNG);
	lv_keyboard_img_set(keyboard, 37, &info37);

	// static rom_bin_info info38 = rom_bin_info_get(ROM_UI_KBD_RIGHT_PNG);
	// lv_keyboard_img_set(keyboard,38,&info38);

	// static rom_bin_info info39 = rom_bin_info_get(ROM_UI_KBD_APPLY_PNG);
	// lv_keyboard_img_set(keyboard,39,&info39);

	/*
	 *   将文本框与键盘绑定
	 */
	lv_obj_t *textarea = lv_obj_get_child_form_id(lv_scr_act(), WIFI_INPUT_SCR_ACT_OBJ_ID_INPUT_TXT);
	lv_keyboard_set_textarea(keyboard, textarea);

	/*
	 *   输入键盘事件
	 */
	static obj_click_data key_btn = obj_click_data_anything_create(wifi_input_keypad_event);
	obj_click_event_listen(keyboard, &key_btn);
	return true;
}

/***
**   日期:2022-06-06 17:00:15
**   作者: leo.liu
**   函数作用：显示头部信息
**   参数说明:
***/
static void layout_wifi_input_head_display(void)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), WIFI_INPUT_SCR_ACT_OBJ_ID_HEAD_LABEL);
	if (wifi_input_mode == 0)
	{
		lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAYOUT_WIFI_LANGUAGE_ID_WIFI));
	}
	else
	{
		lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, (char *)wifi_username);
	}
}

/***
**   日期:2022-06-06 16:05:43
**   作者: leo.liu
**   函数作用：头部文本显示
**   参数说明:
***/
static void layout_wifi_input_head_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	if (obj == NULL)
	{
		printf("create head label failed \n");
		return;
	}
	lv_obj_set_id(obj, WIFI_INPUT_SCR_ACT_OBJ_ID_HEAD_LABEL);
	lv_obj_set_size(obj, 118, 47);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_TOP_MID, 0, 16);

	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	layout_wifi_input_head_display();
}

/***
**   日期:2022-06-06 16:19:22
**   作者: leo.liu
**   函数作用：输入框显示
**   参数说明:
***/
static bool layout_wif_input_textarea_display(void)
{
	lv_obj_t *textarea = lv_obj_get_child_form_id(lv_scr_act(), WIFI_INPUT_SCR_ACT_OBJ_ID_INPUT_TXT);
	if (textarea == NULL)
	{
		printf("get child form id fail \n");
		return false;
	}
	int pos = lv_textarea_get_cursor_pos(textarea);
	if (pos == 0)
	{
		if (wifi_input_mode == 0)
		{
			lv_obj_set_style_local_value_str(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, lang_str_get(LAYOUT_WIFI_LANGUAGE_ID_ENTER_ACCOUNT));
			//	lv_textarea_set_text(textarea, lang_str_get(LAYOUT_WIFI_LANGUAGE_ID_ENTER_ACCOUNT));
		}
		else
		{
			lv_obj_set_style_local_value_str(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, lang_str_get(SETTING_PASSWORD_LANG_ID_ENTER_PWD));
			// lv_textarea_set_text(textarea, lang_str_get(SETTING_PASSWORD_LANG_ID_ENTER_PWD));
		}
	}
	else if (pos == 1)
	{
		lv_obj_set_style_local_value_str(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, NULL);
	}

	return true;
}
/***
**   日期:2022-06-06 16:15:22
**   作者: leo.liu
**   函数作用：创建输入文本
**   参数说明:
***/
static bool layout_wifi_input_txt_create(void)
{
	lv_obj_t *textarea = lv_textarea_create(lv_scr_act(), NULL);
	if (textarea == NULL)
	{
		printf("create textarea fail \n");
		return false;
	}
	lv_obj_set_id(textarea, WIFI_INPUT_SCR_ACT_OBJ_ID_INPUT_TXT);

	lv_obj_set_size(textarea, LV_HOR_RES_MAX - 48 * 2, 84);
	lv_obj_align(textarea, NULL, LV_ALIGN_IN_TOP_MID, 0, 72);
	lv_textarea_set_text(textarea, "");
	lv_textarea_set_text_align(textarea, LV_LABEL_ALIGN_LEFT);

	lv_obj_set_style_local_bg_opa(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, LV_OPA_TRANSP);

	lv_obj_set_style_local_border_width(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, 1);
	lv_obj_set_style_local_border_color(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, lv_color_make(0x30, 0x30, 0x30));
	lv_obj_set_style_local_border_color(textarea, LV_TEXTAREA_PART_BG, LV_STATE_FOCUSED, lv_color_make(0x30, 0x30, 0x30));
	lv_obj_set_style_local_border_side(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, LV_BORDER_SIDE_BOTTOM);

	/*
	 *   修改文本颜色
	 */
	lv_obj_set_style_local_text_color(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0x929292));
	lv_obj_set_style_local_value_color(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0x929292));
	lv_obj_set_style_local_value_align(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, LV_ALIGN_IN_LEFT_MID);
	lv_obj_set_style_local_value_ofs_x(textarea, LV_TEXTAREA_PART_BG, LV_STATE_DEFAULT, 15);
	/*
	 *   禁止触摸点击光标
	 */
	lv_textarea_set_cursor_click_pos(textarea, false);
	lv_textarea_set_cursor_pos(textarea, 0);
	lv_textarea_set_one_line(textarea, true);
	lv_textarea_set_pwd_show_time(textarea, 500);
	lv_textarea_set_max_length(textarea, 63);
	layout_wif_input_textarea_display();
	return true;
}

static void LAYOUT_ENTER_FUNC(wifi_input)
{
	layout_wifi_input_head_create();
	setting_cancel_btn_create(layout_wifi_input_cancel_btn_up);
	layout_wifi_input_txt_create();

	wifi_input_keypad_create();
}
static void LAYOUT_QUIT_FUNC(wifi_input)
{
	standby_timer_restart(true);
}

CREATE_LAYOUT(wifi_input);
#endif