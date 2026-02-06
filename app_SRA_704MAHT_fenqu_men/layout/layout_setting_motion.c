#include "layout_define.h"

#define LAYOUT_SETTING_MOTION_OBJ_CONT 0X01
#define LAYOUT_SETTING_MOTION_OBJ_SELECT_CAMERA 0X02
#define LAYOUT_SETTING_MOTION_OBJ_SAVE_FMT 0X03
#define LAYOUT_SETTING_MOTION_OBJ_SENSIVITY 0X04
#define LAYOUT_SETTING_MOTION_OBJ_LCD 0X06
#define LAYOUT_SETTING_MOTION_OBJ_DIALOGMSG 0X07
#define LAYOUT_SETTING_MOTION_OBJ_BTNMATRIX 0X09
#define LAYOUT_SETTING_MOTION_OBJ_BTNMATRIX2 0X12
#define LAYOUT_SETTING_MOTION_OBJ_BTNMATRIX3 0X13
#define LAYOUT_SETTING_MOTION_OBJ_BTNMATRIX3 0X14
// #define LAYOUT_SETTING_MOTION_OBJ_MSG 0X14

#define LAYOUT_SETTING_MOTION_OBJ_DETECTION_BG 0X0A
#define LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN1 0X0B
#define LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN2 0X0C
#define LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN3 0X0D
#define LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN4 0X0E
#define LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN5 0X0F
#define LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN6 0X10
#define LAYOUT_SETTING_MOTION_OBJ_DETECTION_SWITCH 0X11

extern lv_obj_t *playback_cancel_btn;
extern lv_obj_t *playback_confirm_btn;
static bool msg_flag = false;
static int obj_flag = 0;
static int msg_obj_flag = 0;
static char pre_value = 0;//保持上一个值

static void motion_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_record));
}

static void motion_use_motion_detect_btn_up(lv_obj_t *obj)
{
	// printf("%d \n",lv_checkbox_get_state(obj));
	lv_switch_toggle(obj, LV_ANIM_OFF);
	bool state = (lv_switch_get_state(obj) & LV_STATE_CHECKED) ? true : false; // lv_checkbox_get_state

	user_data_get()->motion.enable = state;
	user_data_save();

	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_CONT);
	if (cont == NULL)
	{
		printf("find LAYOUT_SETTING_MOTION_OBJ_CONT failed \n");
		return;
	}
	lv_obj_set_hidden(cont, !state);
}

/***
** 日期: 2022-05-05 16:23
** 作者: leo.liu
** 函数作用：移动侦测使能按钮创建
** 返回参数说明：
***/
static bool motion_use_motion_detect_btn_create(void)
{
	// hlf
	lv_obj_t *cont = lv_obj_create(lv_scr_act(), NULL);
	// lv_obj_set_id(cont, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BG);
	lv_obj_set_pos(cont, 56, 75);
	lv_obj_set_size(cont, 912, 75);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0X5B5B5B));
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_state(cont, LV_STATE_CHECKED);
	lv_obj_set_id(cont, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN1);

	static obj_click_data click_data = obj_click_data_up_create(motion_use_motion_detect_btn_up);
	lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56, 75, 912, 75,
												lang_str_get(SETTING_MOTION_LANG_ID_USE_MOTION_DETECT),
												&click_data,
												user_data_get()->motion.enable, 3);
	lv_obj_set_id(obj, LAYOUT_SETTING_MOTION_OBJ_DETECTION_SWITCH);
	lv_obj_set_y(obj, 93);
	return true;
}

/***
** 日期: 2022-05-05 17:07
** 作者: leo.liu
** 函数作用：获取camera 字符串
** 返回参数说明：
***/
static const char *motion_select_of_camera_string_get_and_save(bool save, int value)
{
	if (save == true)
	{
		user_data_get()->motion.select_camera = value;
		user_data_save();
	}

	return lang_str_get(user_data_get()->motion.select_camera + LAN_DOOR1);
}

/***
** 日期: 2022-05-06 08:02
** 作者: leo.liu
** 函数作用：消息框返回按钮事件
** 返回参数说明：
***/
static void setting_motion_dialog_cancel_up(lv_obj_t *obj)
{
	setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_MOTION_OBJ_DIALOGMSG);
}

/***
** 日期: 2022-05-06 08:30
** 作者: leo.liu
** 函数作用：消息框确认按钮事件的基础函数
** 返回参数说明：
***/
static int setting_motion_dialog_confirm_sub_up(int btnmatrix_num, int sub_id, const char *(*string_get)(bool, int))
{
	int value = 0;
	lv_obj_t *dialog = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_DIALOGMSG);
	if (dialog == NULL)
	{
		printf("find obj dialog failed \n");
		return -1;
	}

	lv_obj_t *btnmatrix = lv_obj_get_child_form_id(dialog, LAYOUT_SETTING_MOTION_OBJ_BTNMATRIX);
	if (btnmatrix == NULL)
	{
		printf("find btnmatrix failed \n");
	}

	for (int i = 0; i < btnmatrix_num; i++)
	{
		if (lv_btnmatrix_get_btn_ctrl(btnmatrix, i, LV_BTNMATRIX_CTRL_CHECK_STATE) == true)
		{
			value = i;
			// printf("select id = %d \n", i);
			break;
		}
	}

	setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_MOTION_OBJ_DIALOGMSG);

	/***** 重新更新auto record 类型 *****/
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_CONT);
	lv_obj_t *sub_string_obj = lv_obj_get_child_form_id(cont, sub_id);
	if (sub_string_obj == NULL)
	{
		printf("find auto record obj failed \n");
		return -1;
	}
	// lv_obj_set_style_local_value_str(sub_string_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string_get(true, value));

	if(obj_flag == 1)
	{
		lv_obj_set_style_local_value_str(sub_string_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string_get(true, user_data_get()->motion.select_camera));
	} 
	else if(obj_flag == 3)
	{
		lv_obj_set_style_local_value_str(sub_string_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string_get(true, user_data_get()->motion.sensivity));
	}
	else if(obj_flag == 2)
	{
		lv_obj_set_style_local_value_str(sub_string_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string_get(true, user_data_get()->motion.saving_fmt));
	}
	else if(obj_flag == 5)
	{
		lv_obj_set_style_local_value_str(sub_string_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string_get(true, user_data_get()->motion.lcd_en));
	}
	return value;
}

/***
** 日期: 2022-05-06 08:02
** 作者: leo.liu
** 函数作用：选中通道消息框确认按钮按下
** 返回参数说明：
***/
static void setting_motion_camera_dialog_confirm_up(lv_obj_t *obj)
{
	setting_motion_dialog_confirm_sub_up(4, LAYOUT_SETTING_MOTION_OBJ_SELECT_CAMERA, motion_select_of_camera_string_get_and_save);
}

static void motion_select_of_camera_btn_up(lv_obj_t *obj)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_CONT);
	lv_obj_t *label = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_SELECT_CAMERA);

	if(user_data_get()->motion.select_camera == 0)
	{
		user_data_get()->motion.select_camera = 1;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_DOOR2));
	}
	else if(user_data_get()->motion.select_camera == 1)
	{
		user_data_get()->motion.select_camera = 2;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_CCTV1));
	}
	else if(user_data_get()->motion.select_camera == 2)
	{
		user_data_get()->motion.select_camera = 3;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_CCTV2));
	}
	else if(user_data_get()->motion.select_camera == 3)
	{
		user_data_get()->motion.select_camera = 0;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_DOOR1));
	}
	user_data_save();
}
/***
** 日期: 2022-05-05 16:29
** 作者: leo.liu
** 函数作用：移动侦测选中camera
** 返回参数说明：
***/
static bool motion_select_of_camera_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(motion_select_of_camera_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(parent, 0, 75 * 0, 912, 75,
												  lang_str_get(SETTING_MOTION_LANG_ID_SELECT_CAMERA),
												  motion_select_of_camera_string_get_and_save(false, 0),
												  &click_data,
												  LAYOUT_SETTING_MOTION_OBJ_SELECT_CAMERA);
	lv_obj_set_id(obj, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN2);
	return true;
}

/***
** 日期: 2022-05-06 08:23
** 作者: leo.liu
** 函数作用：获取移动侦测记录格式字符串获取
** 返回参数说明：
***/
static const char *motion_select_saving_format_string_get_and_save(bool save, int value)
{
	if (save == true)
	{
		user_data_get()->motion.saving_fmt = value;
		user_data_save();
	}

	return lang_str_get(user_data_get()->motion.saving_fmt == 0 ? LAN_PHOTO : LAN_VIDEO);
}

/***
** 日期: 2022-05-06 08:23
** 作者: leo.liu
** 函数作用：移动侦测格式消息框的确认按钮按下
** 返回参数说明：
***/

static void setting_motion_saving_fmt_dialog_confirm_up(lv_obj_t *obj)
{
	setting_motion_dialog_confirm_sub_up(4, LAYOUT_SETTING_MOTION_OBJ_SAVE_FMT, motion_select_saving_format_string_get_and_save);
}

/***
** 日期: 2022-05-06 08:23
** 作者: leo.liu
** 函数作用：移动侦测记录的事件
** 返回参数说明：
***/
static void motion_select_saving_format_btn_up(lv_obj_t *obj)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_CONT);
	lv_obj_t *label = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_SAVE_FMT);

	if(user_data_get()->motion.saving_fmt == 0)
	{
		user_data_get()->motion.saving_fmt = 1;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_VIDEO));
	}
	else if(user_data_get()->motion.saving_fmt == 1)
	{
		user_data_get()->motion.saving_fmt = 0;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_PHOTO));
	}
	user_data_save();
}
/***
** 日期: 2022-05-05 17:08
** 作者: leo.liu
** 函数作用：移动侦测选择通道设置按钮创建
** 返回参数说明：
***/
static bool motion_select_saving_format_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(motion_select_saving_format_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(parent, 0, 75 * 1, 912, 75,
												  lang_str_get(SETTING_MOTION_LANG_ID_SAVING_FORMAT),
												  motion_select_saving_format_string_get_and_save(false, 0),
												  &click_data,
												  LAYOUT_SETTING_MOTION_OBJ_SAVE_FMT);
	lv_obj_set_id(obj, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN3);
	return true;
}

static const char *motion_setting_sensitivity_string_get_and_save(bool save, int value)
{
	if (save == true)
	{
		user_data_get()->motion.sensivity = value;
		user_data_save();
	}
	char sensivity = user_data_get()->motion.sensivity;
	return lang_str_get(sensivity == 0 ? SETTING_MOTION_LANG_ID_MOTION_LOW : sensivity == 1 ? SETTING_MOTION_LANG_ID_MOTION_MIDDLE
																							: SETTING_MOTION_LANG_ID_MOTION_HIGHT);
}

/***
** 日期: 2022-05-06 08:32
** 作者: leo.liu
** 函数作用：灵敏度消息框的确认按钮事件
** 返回参数说明：
***/
static void setting_motion_sensitivity_dialog_confirm_up(lv_obj_t *obj)
{
	setting_motion_dialog_confirm_sub_up(3, LAYOUT_SETTING_MOTION_OBJ_SENSIVITY, motion_setting_sensitivity_string_get_and_save);
	// user_data_get()->motion.sensivity = value;
	user_data_save();
}

static void motion_setting_sensitivity_btn_up(lv_obj_t *obj)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_CONT);
	lv_obj_t *label = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_SENSIVITY);

	if(user_data_get()->motion.sensivity == 0)
	{
		user_data_get()->motion.sensivity = 1;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_MOTION_LANG_ID_MOTION_MIDDLE));
	}
	else if(user_data_get()->motion.sensivity == 1)
	{
		user_data_get()->motion.sensivity = 2;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_MOTION_LANG_ID_MOTION_HIGHT));
	}
	else if(user_data_get()->motion.sensivity == 2)
	{
		user_data_get()->motion.sensivity = 0;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_MOTION_LANG_ID_MOTION_LOW));
	}
	user_data_save();
}

/***
** 日期: 2022-05-05 17:13
** 作者: leo.liu
** 函数作用：设置移动侦测灵敏度
** 返回参数说明：
***/
static bool motion_setting_sensitivity_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(motion_setting_sensitivity_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(parent, 0, 75 * 2, 912, 75,
												  lang_str_get(SETTING_MOTION_LANG_ID_SENSITIVITY),
												  motion_setting_sensitivity_string_get_and_save(false, 0),
												  &click_data,
												  LAYOUT_SETTING_MOTION_OBJ_SENSIVITY);
	lv_obj_set_id(obj, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN4);
	return true;
}

static const char *motion_setting_motion_timer_string_get(void)
{
	return lang_str_get(user_data_get()->motion.timer_en ? LAN_ON : LAN_OFF);
}

static void motion_setting_motion_timer_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_motion_timer));
}

/***
** 日期: 2022-05-05 17:13
** 作者: leo.liu
** 函数作用：设置移动侦测定时
** 返回参数说明：
***/
static bool motion_setting_motion_timer_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(motion_setting_motion_timer_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(parent, 0, 75 * 3, 912, 75,
												  lang_str_get(SETTING_MOTION_LANG_ID_MOTION_TIMER),
												  motion_setting_motion_timer_string_get(),
												  &click_data,
												  0);
	lv_obj_set_id(obj, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN5);
	return true;
}

static const char *motion_setting_motion_lcd_string_get_and_save(bool save, int en)
{
	if (save == true)
	{
		user_data_get()->motion.lcd_en = (bool)en;
		user_data_save();
	}
	return lang_str_get(user_data_get()->motion.lcd_en ? LAN_ON : LAN_OFF);
}

static void setting_motion_lcd_dialog_confirm_up(lv_obj_t *obj)
{
	setting_motion_dialog_confirm_sub_up(2, LAYOUT_SETTING_MOTION_OBJ_LCD, motion_setting_motion_lcd_string_get_and_save);
}
static void motion_setting_motion_lcd_btn_up(lv_obj_t *obj)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_CONT);
	lv_obj_t *label = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_LCD);

	if(user_data_get()->motion.lcd_en == true)
	{
		user_data_get()->motion.lcd_en = false;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_OFF));
	}
	else
	{
		user_data_get()->motion.lcd_en = true;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_ON));
	}
	user_data_save();
}

/***
** 日期: 2022-05-05 17:13
** 作者: leo.liu
** 函数作用：设置移动侦测开启背光
** 返回参数说明：
***/
static bool motion_setting_motion_lcd_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(motion_setting_motion_lcd_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(parent, 0, 75 * 4, 912, 75,
												  lang_str_get(SETTING_MOTION_LANG_ID_LCD_IS_ON),
												  motion_setting_motion_lcd_string_get_and_save(false, false),
												  &click_data,
												  LAYOUT_SETTING_MOTION_OBJ_LCD);
	lv_obj_set_id(obj, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN6);
	return true;
}
/***
** 日期: 2022-05-05 16:23
** 作者: leo.liu
** 函数作用：移动侦测参数按钮设置的容器
** 返回参数说明：
***/
static lv_obj_t *setting_motion_cont_create(void)
{
	lv_obj_t *cont = lv_obj_create(lv_scr_act(), NULL); // cont
	if (cont == NULL)
	{
		printf("motion detect setting cont create failed \n");
		return NULL;
	}
	lv_obj_set_id(cont, LAYOUT_SETTING_MOTION_OBJ_CONT);
	lv_obj_set_pos(cont, 56, 75 * 2);
	lv_obj_set_size(cont, 912, 75 * 6);

	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);

	lv_obj_set_hidden(cont, user_data_get()->motion.enable == true ? false : true);
	return cont;
}

static void obj_bg_color_display(int obj_flag, lv_obj_t *btn1, lv_obj_t *btn2, lv_obj_t *btn3, lv_obj_t *btn4, lv_obj_t *btn5, lv_obj_t *btn6)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_CONT);
	lv_obj_t *label1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_SELECT_CAMERA);
	lv_obj_t *label2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_SAVE_FMT);
	lv_obj_t *label3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_SENSIVITY);
	lv_obj_t *label5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_LCD);
	if (obj_flag == 0)
	{
		lv_obj_set_state(btn1, LV_STATE_CHECKED);
		lv_obj_set_state(btn2, LV_STATE_DEFAULT);
		lv_obj_set_state(btn3, LV_STATE_DEFAULT);
		lv_obj_set_state(btn4, LV_STATE_DEFAULT);
		lv_obj_set_state(btn5, LV_STATE_DEFAULT);
		lv_obj_set_state(btn6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(label1, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(label5, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (obj_flag == 1)
	{
		lv_obj_set_state(btn1, LV_STATE_DEFAULT);
		lv_obj_set_state(btn2, LV_STATE_CHECKED);
		lv_obj_set_state(btn3, LV_STATE_DEFAULT);
		lv_obj_set_state(btn4, LV_STATE_DEFAULT);
		lv_obj_set_state(btn5, LV_STATE_DEFAULT);
		lv_obj_set_state(btn6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(label1, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		lv_obj_set_style_local_value_color(label2, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (obj_flag == 2)
	{
		lv_obj_set_state(btn1, LV_STATE_DEFAULT);
		lv_obj_set_state(btn2, LV_STATE_DEFAULT);
		lv_obj_set_state(btn3, LV_STATE_CHECKED);
		lv_obj_set_state(btn4, LV_STATE_DEFAULT);
		lv_obj_set_state(btn5, LV_STATE_DEFAULT);
		lv_obj_set_state(btn6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(label2, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		lv_obj_set_style_local_value_color(label1, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(label3, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (obj_flag == 3)
	{
		lv_obj_set_state(btn1, LV_STATE_DEFAULT);
		lv_obj_set_state(btn2, LV_STATE_DEFAULT);
		lv_obj_set_state(btn3, LV_STATE_DEFAULT);
		lv_obj_set_state(btn4, LV_STATE_CHECKED);
		lv_obj_set_state(btn5, LV_STATE_DEFAULT);
		lv_obj_set_state(btn6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(label3, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		lv_obj_set_style_local_value_color(label2, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (obj_flag == 4)
	{
		lv_obj_set_state(btn1, LV_STATE_DEFAULT);
		lv_obj_set_state(btn2, LV_STATE_DEFAULT);
		lv_obj_set_state(btn3, LV_STATE_DEFAULT);
		lv_obj_set_state(btn4, LV_STATE_DEFAULT);
		lv_obj_set_state(btn5, LV_STATE_CHECKED);
		lv_obj_set_state(btn6, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(label3, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		lv_obj_set_style_local_value_color(label5, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
	}
	if (obj_flag == 5)
	{
		lv_obj_set_state(btn1, LV_STATE_DEFAULT);
		lv_obj_set_state(btn2, LV_STATE_DEFAULT);
		lv_obj_set_state(btn3, LV_STATE_DEFAULT);
		lv_obj_set_state(btn4, LV_STATE_DEFAULT);
		lv_obj_set_state(btn5, LV_STATE_DEFAULT);
		lv_obj_set_state(btn6, LV_STATE_CHECKED);
		lv_obj_set_style_local_value_color(label5, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}
}

static void layout_setting_motion_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_CONT);
	lv_obj_t *sw = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_DETECTION_SWITCH);
	lv_obj_t *btn1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN1);
	lv_obj_t *btn2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN2);
	lv_obj_t *btn3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN3);
	lv_obj_t *btn4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN4);
	lv_obj_t *btn5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN5);
	lv_obj_t *btn6 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_OBJ_DETECTION_BTN6);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if (lv_obj_get_hidden(cont) == false && msg_flag == false)
		{
			obj_flag--;
			if (obj_flag < 0)
				obj_flag = 5;
			obj_bg_color_display(obj_flag, btn1, btn2, btn3, btn4, btn5, btn6);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if (obj_flag == 0)
		{
			motion_use_motion_detect_btn_up(sw);
		}
		else if (obj_flag == 1)
		{
			motion_select_of_camera_btn_up(btn2);
		}
		else if (obj_flag == 2)
		{
			motion_select_saving_format_btn_up(btn3);
		}
		else if (obj_flag == 3)
		{
			motion_setting_sensitivity_btn_up(btn4);
		}
		else if (obj_flag == 4)
		{
			motion_setting_motion_timer_btn_up(btn5);
		}
		else if (obj_flag == 5)
		{
			motion_setting_motion_lcd_btn_up(btn6);
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if (lv_obj_get_hidden(cont) == false)
		{
			obj_flag++;
			if (obj_flag > 5)
				obj_flag = 0;
			obj_bg_color_display(obj_flag, btn1, btn2, btn3, btn4, btn5, btn6);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(setting_record));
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

static void LAYOUT_ENTER_FUNC(setting_motion)
{

	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(motion_cancel_btn_up);

	motion_use_motion_detect_btn_create();

	lv_obj_t *cont = setting_motion_cont_create();
	motion_select_of_camera_btn_create(cont);
	motion_select_saving_format_btn_create(cont);
	motion_setting_sensitivity_btn_create(cont);
	motion_setting_motion_timer_btn_create(cont);
	motion_setting_motion_lcd_btn_create(cont);

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_motion_cb);
}

static void LAYOUT_QUIT_FUNC(setting_motion)
{
	msg_flag = false;
	obj_flag = 0;
	msg_obj_flag = 0;
	layout_button_callback_register(NULL);
}

CREATE_LAYOUT(setting_motion);