#include "layout_define.h"

#define LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD_ID 0X01

#define LAYOUT_SETTING_RECORD_OBJ_MSG_ID 0X02

#define LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX_ID 0X04
#define LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX2_ID 0X10
#define LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX3_ID 0X11
#define LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX4_ID 0X12

#define LAYOUT_SETTING_RECORD_DOOR_POWER_LABEL_ID 0X030

#define LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD 0X20
#define LAYOUT_SETTING_RECORD_OBJ_MOTION_DET 0X21
#define LAYOUT_SETTING_RECORD_OBJ_ALWAYS_MONITOR 0X22
#define LAYOUT_SETTING_RECORD_OBJ_DOOR_POWER 0X23
#define LAYOUT_SETTING_RECORD_SWITCH_ID 0X24

#define LAYOUT_SETTING_RECORD_OBJ_BG 0X25
#define LAYOUT_SETTING_RECORD_OBJ_RECORD_TYPE 0X26
#define LAYOUT_SETTING_RECORD_OBJ_RECORD_TYPE_ID 0X07

extern lv_obj_t *playback_cancel_btn;
extern lv_obj_t *playback_confirm_btn;
static char pre_value = 0;		 // 保持上一个值
static char pre_record_type = 0; // 保持上一个值
/***
** 日期: 2022-04-28 17:20
** 作者: leo.liu
** 函数作用：获取auto_reocrd mode 的字符串
** 返回参数说明：
***/
static const char *setting_auto_record_mode_string_get(void)
{
	char auto_record_mode = user_data_get()->auto_record_mode;

	return lang_str_get(auto_record_mode == 0 ? LAN_OFF : LAN_ON); // auto_record_mode == 1 ? LAN_VIDEO
																   //  : LAN_PHOTO);
}

/***
** 日期: 2022-04-28 16:59
** 作者: leo.liu
** 函数作用：消息框按下确认键
** 返回参数说明：
***/
static void setting_msgdialog_confirm_btn_up(lv_obj_t *obj)
{
	lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_BG));
	lv_obj_t *dialog = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_MSG_ID);
	if (dialog == NULL)
	{
		printf("find obj dialog failed \n");
		return;
	}

	lv_obj_t *btnmatrix = lv_obj_get_child_form_id(dialog, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX_ID);
	if (btnmatrix == NULL)
	{
		printf("find btnmatrix failed \n");
	}

	// for (int i = 0; i < 3; i++)
	// {
	// 	if (lv_btnmatrix_get_btn_ctrl(btnmatrix, i, LV_BTNMATRIX_CTRL_CHECK_STATE) == true)
	// 	{
	// 		user_data_get()->auto_record_mode = i;
	// 		LOG_WHITE("save auto_record_mode = %d \n", i);
	// 		user_data_save();
	// 		break;
	// 	}
	// }
	if (user_data_get()->record_type == 0 && user_data_get()->auto_record_mode != 0) // hlf
		user_data_get()->auto_record_mode = 1;
	else if (user_data_get()->record_type == 1 && user_data_get()->auto_record_mode != 0)
		user_data_get()->auto_record_mode = 2;
	user_data_save();
	setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_RECORD_OBJ_MSG_ID);

	/***** 重新更新auto record 类型 *****/
	lv_obj_t *sub_string_obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD_ID);
	if (sub_string_obj == NULL)
	{
		printf("find auto record obj failed \n");
		return;
	}
	lv_obj_set_style_local_value_str(sub_string_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, setting_auto_record_mode_string_get());
}

/***
** 日期: 2022-04-28 16:59
** 作者: leo.liu
** 函数作用：消息框按下返回键
** 返回参数说明：
***/
static void setting_msgdialog_cancel_btn_up(lv_obj_t *obj)
{
	lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_BG));
	setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_RECORD_OBJ_MSG_ID);
}

static void setting_record_auto_record_btn_up(lv_obj_t *obj)
{
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD_ID);
	if (user_data_get()->auto_record_mode == 0)
	{
		user_data_get()->auto_record_mode = 1;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_ON));
	}
	else if (user_data_get()->auto_record_mode == 1 || user_data_get()->auto_record_mode == 2)
	{
		user_data_get()->auto_record_mode = 0;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_OFF));
	}
	user_data_save();
}
/***
** 日期: 2022-04-28 14:39
** 作者: leo.liu
** 函数作用：auto record btn创建
** 返回参数说明：
***/
static void setting_record_auto_record_btn_create(void)
{

	static obj_click_data click_data = obj_click_data_up_create(setting_record_auto_record_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 1, 622, 75,
												  lang_str_get(LAN_AUTO_RECORD),
												  setting_auto_record_mode_string_get(),
												  &click_data,
												  LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD);
}

static const char *setting_record_mode_string_get(void)
{
	char record_type = user_data_get()->record_type;
	return lang_str_get(record_type == 0 ? LAN_VIDEO : LAN_PHOTO);
}
static void setting_record_type_btn_up(lv_obj_t *obj)
{
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_RECORD_TYPE_ID);
	if (user_data_get()->record_type == 0)
	{
		user_data_get()->record_type = 1;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_PHOTO));
	}
	else if (user_data_get()->record_type == 1)
	{
		user_data_get()->record_type = 0;
		lv_obj_set_style_local_value_str(label, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_VIDEO));
	}
	user_data_save();
}

/***
** 日期: 2022-04-28 14:39
** 作者: leo.liu
** 函数作用：record type创建
** 返回参数说明：
***/
static void setting_record_type_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_record_type_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 2, 622, 75,
												  lang_str_get(LANGUAGE_RECORD_TYPE),
												  setting_record_mode_string_get(),
												  &click_data,
												  LAYOUT_SETTING_RECORD_OBJ_RECORD_TYPE_ID);
	lv_obj_set_id(obj, LAYOUT_SETTING_RECORD_OBJ_RECORD_TYPE);
}

static void layout_setting_record_enable_btn_up(lv_obj_t *obj)
{
	bool state = lv_switch_get_state(obj); // lv_checkbox_is_checked
	user_data_get()->reach_enable = state;
	user_data_save();
	if (state == true)
	{
		door1_power_enable(true);
		door2_power_enable(true);
	}
	else
	{
		door1_power_enable(false);
		door2_power_enable(false);
	}
	lv_obj_t *label = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_DOOR_POWER), LAYOUT_SETTING_RECORD_DOOR_POWER_LABEL_ID);
	lv_label_set_text(label, (user_data_get()->reach_enable == true) ? lang_str_get(LAN_ON) : lang_str_get(LAN_OFF));
}

static void setting_record_motion_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_motion));
}

static void setting_always_msgdialog_confirm_btn_up(lv_obj_t *obj)
{
	lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_BG));
	lv_obj_t *dialog = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_MSG_ID);
	if (dialog == NULL)
	{
		printf("find obj dialog failed \n");
		return;
	}

	lv_obj_t *btnmatrix = lv_obj_get_child_form_id(dialog, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX_ID);
	if (btnmatrix == NULL)
	{
		printf("find btnmatrix failed \n");
	}

	int i = 0;
	// for (i = 0; i < 4; i++)
	// {
	// 	if (lv_btnmatrix_get_btn_ctrl(btnmatrix, i, LV_BTNMATRIX_CTRL_CHECK_STATE) == true)
	// 	{

	// 		break;
	// 	}
	// }

	setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_RECORD_OBJ_MSG_ID);

	// LOG_WHITE("always record choose :%d \n ", i);
	user_data_save();
	i = user_data_get()->always_record_choose;

	if ((i == 1) || (i == 2) || (i == 3))
	{
		extern void always_record_time_set(int sec);
		always_record_time_set(i == 1 ? 10 : i == 2 ? 30
													: 60);

		if ((monitor_valid_channel_check(MON_CH_DOOR1) == false) && (monitor_valid_channel_check(MON_CH_DOOR2) == false) && (monitor_valid_channel_check(MON_CH_CCTV1) == false) && (monitor_valid_channel_check(MON_CH_CCTV2) == false))
		{
			LOG_RED("No signal from any device \n");
			msg_toast("No signal from any device", 2, 0, 0);
			return;
		}

		// monitor_valid_channel_check();
		goto_layout(pLAYOUT(always_record));
	}
}
/***
** 日期: 2022-04-28 14:53
** 作者: leo.liu
** 函数作用：auto record 消息框创建
** 返回参数说明：
***/
static bool setting_aways_msgdialog_create(void)
{
	lv_obj_t *bg = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(bg, 1024, 600);
	lv_obj_set_pos(bg, 0, 0);
	lv_obj_set_id(bg, LAYOUT_SETTING_RECORD_OBJ_BG);
	lv_obj_set_style_local_bg_color(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_bg_opa(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_80);

	lv_obj_t *cont = setting_msgdialog_msg_bg_create(LAYOUT_SETTING_RECORD_OBJ_MSG_ID);
	lv_obj_set_height(cont, 400);
	lv_obj_align(cont, lv_scr_act(), LV_ALIGN_CENTER, 0, 0);
	setting_msgdialog_msg_confirm_and_cancel_btn_create(cont, setting_msgdialog_cancel_btn_up, setting_always_msgdialog_confirm_btn_up);
	lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);

	static const char *string_map_1[] = {"", ""};
	static const char *string_map_2[] = {"", ""};
	static const char *string_map_3[] = {"", ""};
	static const char *string_map_4[] = {"", ""};
	string_map_1[0] = lang_str_get(LAN_OFF);
	string_map_2[0] = lang_str_get(LAN_10SEC);
	string_map_3[0] = lang_str_get(LAN_30SEC);
	string_map_4[0] = lang_str_get(LAN_60SEC);

	lv_obj_t *btnmatrix1 = setting_msgdialog_btnmatrix_create(cont, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX_ID, string_map_1);
	lv_obj_set_style_local_text_font(btnmatrix1, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_align(btnmatrix1, cont, LV_ALIGN_IN_TOP_MID, 0, 10);
	lv_obj_set_height(btnmatrix1, 70);

	lv_obj_t *btnmatrix2 = setting_msgdialog_btnmatrix_create(cont, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX2_ID, string_map_2);
	lv_obj_set_style_local_text_font(btnmatrix2, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
	lv_obj_align(btnmatrix2, btnmatrix1, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
	lv_obj_set_height(btnmatrix2, 70);

	lv_obj_t *btnmatrix3 = setting_msgdialog_btnmatrix_create(cont, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX3_ID, string_map_3);
	lv_obj_set_style_local_text_font(btnmatrix3, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
	lv_obj_align(btnmatrix3, btnmatrix2, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
	lv_obj_set_height(btnmatrix3, 70);

	lv_obj_t *btnmatrix4 = setting_msgdialog_btnmatrix_create(cont, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX4_ID, string_map_4);
	lv_obj_set_style_local_text_font(btnmatrix4, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
	lv_obj_align(btnmatrix4, btnmatrix3, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
	lv_obj_set_height(btnmatrix4, 70);

	static rom_bin_info image_no = rom_bin_info_get(ROM_UI_SMALL_CIRCLE_OPTION_NO_PNG);
	static rom_bin_info image_ck = rom_bin_info_get(ROM_UI_SMALL_CIRCLE_OPTION_CK_PNG);
	if (user_data_get()->always_record_choose == 0)
	{
		lv_obj_set_state(btnmatrix1, LV_STATE_CHECKED);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_ck);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix1, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix1, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix2, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix2, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix2, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix3, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix3, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix3, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix4, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix4, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix4, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
	}
	else if (user_data_get()->always_record_choose == 1)
	{
		lv_obj_set_state(btnmatrix1, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix1, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix1, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix2, LV_STATE_CHECKED);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_ck);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix2, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix2, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix3, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix3, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix3, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix4, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix4, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix4, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
	}
	else if (user_data_get()->always_record_choose == 2)
	{
		lv_obj_set_state(btnmatrix1, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix1, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix1, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix2, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix2, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix2, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix3, LV_STATE_CHECKED);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_ck);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix3, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix3, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix4, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix4, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix4, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
	}
	else if (user_data_get()->always_record_choose == 3)
	{
		lv_obj_set_state(btnmatrix1, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix1, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix1, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix2, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix2, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix2, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix3, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix3, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix3, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix4, LV_STATE_CHECKED);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_ck);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix4, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix4, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
	}

	lv_btnmatrix_set_btn_ctrl(btnmatrix1, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
	lv_btnmatrix_set_btn_ctrl(btnmatrix2, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
	lv_btnmatrix_set_btn_ctrl(btnmatrix3, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
	lv_btnmatrix_set_btn_ctrl(btnmatrix4, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
	return true;
}
/***
** 日期: 2022-04-28 14:46
** 作者: leo.liu
** 函数作用：移动侦测设置按钮创建
** 返回参数说明：
***/
static void setting_record_motion_btn_create(void)
{
	char motion_enable = user_data_get()->motion.enable;
	static obj_click_data click_data = obj_click_data_up_create(setting_record_motion_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 3, 622, 75, lang_str_get(LAN_MOTION_DETECTION),
												  lang_str_get(motion_enable ? LAN_ON : LAN_OFF),
												  &click_data, 0);
	lv_obj_set_id(obj, LAYOUT_SETTING_RECORD_OBJ_MOTION_DET);
}

static void setting_record_aways_btn_up(lv_obj_t *obj)
{

	/***** 如果已经创建了，就不再执行 *****/
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_MSG_ID);
	if (parent != NULL)
	{
		return;
	}

	setting_aways_msgdialog_create();
}

/***
**   日期:2022-06-20 14:05:36
**   作者: leo.liu
**   函数作用：一直记录
**   参数说明:
***/
static void setting_record_aways_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_record_aways_btn_up);
	lv_obj_t *obj = setting_right_btn_base_create(NULL, 346, 75 * 4, 622, 75, lang_str_get(LAN_ALWAYS_MONITOR),
												  NULL, &click_data, 0);
	lv_obj_set_id(obj, LAYOUT_SETTING_RECORD_OBJ_ALWAYS_MONITOR);
	lv_obj_set_hidden(obj, true);
}

static void selete_right_obj(int selete_right_obj_flag, lv_obj_t *record_obj1, lv_obj_t *record_obj2, lv_obj_t *record_obj3, lv_obj_t *record_obj5)
{
	lv_obj_t *auto_record_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD_ID);
	lv_obj_t *record_type_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_RECORD_TYPE_ID);
	switch (selete_right_obj_flag)
	{
	case 0:
		lv_obj_set_state(record_obj1, LV_STATE_CHECKED);
		lv_obj_set_state(record_obj5, LV_STATE_DEFAULT);
		if(OWNID == 1)
		{
			lv_obj_set_state(record_obj2, LV_STATE_DEFAULT);
			lv_obj_set_state(record_obj3, LV_STATE_DEFAULT);
			// lv_obj_set_state(record_obj4, LV_STATE_DEFAULT);
		}
		lv_obj_set_style_local_value_color(auto_record_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		lv_obj_set_style_local_value_color(record_type_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		break;
	case 1:
		lv_obj_set_state(record_obj1, LV_STATE_DEFAULT);
		lv_obj_set_state(record_obj5, LV_STATE_CHECKED);
		if(OWNID == 1)
		{
			lv_obj_set_state(record_obj2, LV_STATE_DEFAULT);
			lv_obj_set_state(record_obj3, LV_STATE_DEFAULT);
			// lv_obj_set_state(record_obj4, LV_STATE_DEFAULT);
		}
		lv_obj_set_style_local_value_color(record_type_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		lv_obj_set_style_local_value_color(auto_record_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		break;
	case 2:
		lv_obj_set_state(record_obj1, LV_STATE_DEFAULT);
		lv_obj_set_state(record_obj2, LV_STATE_CHECKED);
		lv_obj_set_state(record_obj3, LV_STATE_DEFAULT);
		// lv_obj_set_state(record_obj4, LV_STATE_DEFAULT);
		lv_obj_set_state(record_obj5, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(record_type_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		break;
	// case 3:
	// 	lv_obj_set_state(record_obj1, LV_STATE_DEFAULT);
	// 	lv_obj_set_state(record_obj2, LV_STATE_DEFAULT);
	// 	lv_obj_set_state(record_obj3, LV_STATE_CHECKED);
	// 	lv_obj_set_state(record_obj4, LV_STATE_DEFAULT);
	// 	lv_obj_set_state(record_obj5, LV_STATE_DEFAULT);
	// 	break;
	case 3:
		lv_obj_set_state(record_obj1, LV_STATE_DEFAULT);
		lv_obj_set_state(record_obj2, LV_STATE_DEFAULT);
		lv_obj_set_state(record_obj3, LV_STATE_DEFAULT);
		// lv_obj_set_state(record_obj4, LV_STATE_CHECKED);
		lv_obj_set_state(record_obj5, LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_color(auto_record_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		break;
	default:
		break;
	}
}

static bool msg_flag = false;				// 消息框显示标志
static unsigned int witch_msg_flag = 0;		// 1：自动记录消息框 ，   2：一直监控消息框
static int selete_auto_record_obj_flag = 0; // 自动记录消息框对象标志
static void right_obj_pressed_cb(int selete_right_obj_flag, lv_obj_t *record_obj1, lv_obj_t *record_obj2, lv_obj_t *record_obj3, lv_obj_t *record_obj5)
{
	switch (selete_right_obj_flag)
	{
	case 0:
		setting_record_auto_record_btn_up(record_obj1);
		break;
	case 1:
		setting_record_type_btn_up(record_obj5);
		break;
	case 2:
		setting_record_motion_btn_up(record_obj2);
		break;
	// case 3:
	// 	setting_record_aways_btn_up(record_obj3);
	// 	pre_value = user_data_get()->always_record_choose;
	// 	witch_msg_flag = 2;
	// 	msg_flag = true;
	// 	break;
	// case 3:
	// 	lv_obj_set_state(record_obj1, LV_STATE_DEFAULT); // 没有此行会报错
	// 	lv_obj_t *sw = lv_obj_get_child_form_id(record_obj4, LAYOUT_SETTING_RECORD_SWITCH_ID);
	// 	lv_switch_toggle(sw, LV_ANIM_OFF);
	// 	layout_setting_record_enable_btn_up(sw);
	// 	break;
	default:
		break;
	}
}

static void selete_always_msg_obj(int selete_auto_record_obj_flag)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_MSG_ID);
	lv_obj_t *btnmatrix1 = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX_ID);
	lv_obj_t *btnmatrix2 = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX2_ID);
	lv_obj_t *btnmatrix3 = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX3_ID);
	lv_obj_t *btnmatrix4 = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX4_ID);

	// static rom_bin_info image_no = rom_bin_info_get(ROM_UI_SMALL_CIRCLE_OPTION_NO_PNG);
	// static rom_bin_info image_ck = rom_bin_info_get(ROM_UI_SMALL_CIRCLE_OPTION_CK_PNG);

	if (selete_auto_record_obj_flag == 0)
	{
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_100);
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_100);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
	}
	else if (selete_auto_record_obj_flag == 1)
	{
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_100);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_100);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
	}
	else if (selete_auto_record_obj_flag == 2)
	{
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_100);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_100);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
	}
	else if (selete_auto_record_obj_flag == 3)
	{
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_100);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_100);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
	}
	else if (selete_auto_record_obj_flag == 4)
	{
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_CHECKED);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
	}
	else if (selete_auto_record_obj_flag == 5)
	{
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix1, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix2, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix3, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_DEFAULT, LV_OPA_0);
		lv_obj_set_style_local_bg_opa(btnmatrix4, LV_BTNMATRIX_PART_BG, LV_STATE_CHECKED, LV_OPA_0);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_CHECKED);
	}
}

static void always_pressed_cb(int always_msg_flag)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_MSG_ID);
	lv_obj_t *btnmatrix1 = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX_ID);
	lv_obj_t *btnmatrix2 = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX2_ID);
	lv_obj_t *btnmatrix3 = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX3_ID);
	lv_obj_t *btnmatrix4 = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_RECORD_OBJ_BTNMATRIX4_ID);

	static rom_bin_info image_no = rom_bin_info_get(ROM_UI_SMALL_CIRCLE_OPTION_NO_PNG);
	static rom_bin_info image_ck = rom_bin_info_get(ROM_UI_SMALL_CIRCLE_OPTION_CK_PNG);

	switch (always_msg_flag)
	{
	case 0:
		user_data_get()->always_record_choose = 0;

		lv_obj_set_state(btnmatrix1, LV_STATE_CHECKED);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix1, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix1, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_ck);

		lv_obj_set_state(btnmatrix2, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix2, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix2, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix3, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix3, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix3, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix4, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix4, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix4, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
		break;
	case 1:
		user_data_get()->always_record_choose = 1;
		lv_obj_set_state(btnmatrix1, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix1, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix1, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix2, LV_STATE_CHECKED);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_ck);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix2, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix2, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix3, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix3, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix3, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix4, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix4, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix4, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
		break;
	case 2:
		user_data_get()->always_record_choose = 2;
		lv_obj_set_state(btnmatrix3, LV_STATE_CHECKED);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix3, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix3, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_ck);

		lv_obj_set_state(btnmatrix2, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix2, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix2, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix1, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix1, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix1, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix4, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix4, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix4, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
		break;
	case 3:
		user_data_get()->always_record_choose = 3;
		lv_obj_set_state(btnmatrix4, LV_STATE_CHECKED);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix4, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix4, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix4, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_ck);

		lv_obj_set_state(btnmatrix2, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix2, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix2, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix2, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix3, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix3, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix3, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix3, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);

		lv_obj_set_state(btnmatrix1, LV_STATE_DEFAULT);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_DEFAULT, NULL);
		lv_obj_set_style_local_pattern_image(btnmatrix1, LV_BTNMATRIX_PART_BTN, LV_STATE_CHECKED, &image_no);
		lv_btnmatrix_clear_btn_ctrl_all(btnmatrix1, LV_BTNMATRIX_CTRL_CHECK_STATE);
		lv_btnmatrix_set_btn_ctrl(btnmatrix1, 0, LV_BTNMATRIX_CTRL_CHECK_STATE);
		break;
	case 4:
		// setting_msgdialog_confirm_btn_up(playback_confirm_btn);
		setting_always_msgdialog_confirm_btn_up(playback_confirm_btn);
		witch_msg_flag = 0;
		msg_flag = false;
		selete_auto_record_obj_flag = 0;
		break;
	case 5:
		// setting_always_msgdialog_confirm_btn_up(playback_cancel_btn);
		setting_msgdialog_cancel_btn_up(playback_cancel_btn);
		user_data_get()->always_record_choose = pre_value;
		witch_msg_flag = 0;
		msg_flag = false;
		selete_auto_record_obj_flag = 0;
		break;
	}
}

static bool selete_right_flag = false; // 按键操作是否选择右边对象
static int selete_right_obj_flag = 0;  // 右边对象选中标志
extern int setting_modules_flag;	   // 设置界面模块选择标志
static void layout_setting_record_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *record_obj1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD);
	lv_obj_t *record_obj2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_MOTION_DET);
	lv_obj_t *record_obj3 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_ALWAYS_MONITOR);
	// lv_obj_t *record_obj4 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_DOOR_POWER);
	lv_obj_t *record_obj5 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_RECORD_TYPE);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if (selete_right_flag == false && msg_flag == false) // 向上选择左边模块
		{
			setting_modules_flag--;
			if (setting_modules_flag < 0)
				setting_modules_flag = 5;
			setting_goto_layout(setting_modules_flag);
		}
		else if (selete_right_flag == true && msg_flag == false) // 向上选择右边模块
		{
			if (OWNID == 1)
			{
				selete_right_obj_flag--;
				if (selete_right_obj_flag < 0)
					selete_right_obj_flag = 2;
			}
			else
			{
				selete_right_obj_flag = 0;
			}
			selete_right_obj(selete_right_obj_flag, record_obj1, record_obj2, record_obj3, record_obj5);
		}
		else if (msg_flag == true)
		{
			selete_auto_record_obj_flag--;
			if (selete_auto_record_obj_flag < 0)
				selete_auto_record_obj_flag = 5;
			selete_always_msg_obj(selete_auto_record_obj_flag);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if (selete_right_flag == false && msg_flag == false) // 按下左边对象模块
		{
			selete_right_flag = true;
			lv_obj_t *record_obj1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD);
			lv_obj_set_state(record_obj1, LV_STATE_CHECKED);

			lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD_ID);
			lv_obj_set_style_local_value_color(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
		}
		else if (selete_right_flag == true && msg_flag == false) // 按下右边对象回调
		{
			right_obj_pressed_cb(selete_right_obj_flag, record_obj1, record_obj2, record_obj3, record_obj5);
		}
		else if (msg_flag == true)
		{
			always_pressed_cb(selete_auto_record_obj_flag);
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if (selete_right_flag == false && msg_flag == false) // 向下选择左边模块
		{
			setting_modules_flag++;
			if (setting_modules_flag > 5)
				setting_modules_flag = 0;
			setting_goto_layout(setting_modules_flag);
		}
		else if (selete_right_flag == true && msg_flag == false) // 向下选择右边模块
		{
			if (OWNID == 1)
			{
				selete_right_obj_flag++;
				if (selete_right_obj_flag > 2)
					selete_right_obj_flag = 0;
			}
			else
			{
				selete_right_obj_flag = 1;
			}
			selete_right_obj(selete_right_obj_flag, record_obj1, record_obj2, record_obj3, record_obj5);
		}
		else if (msg_flag == true)
		{
			selete_auto_record_obj_flag++;
			if (selete_auto_record_obj_flag > 5)
				selete_auto_record_obj_flag = 0;
			selete_always_msg_obj(selete_auto_record_obj_flag);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		if (msg_flag == false)
		{
			selete_right_flag = false;
			selete_right_obj_flag = 0;
			lv_obj_set_state(record_obj1, LV_STATE_DEFAULT);
			lv_obj_set_state(record_obj5, LV_STATE_DEFAULT);
			if (OWNID == 1)
			{
				lv_obj_set_state(record_obj2, LV_STATE_DEFAULT);
				lv_obj_set_state(record_obj3, LV_STATE_DEFAULT);
				// lv_obj_set_state(record_obj4, LV_STATE_DEFAULT);
			}

			lv_obj_t *auto_record_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_AUTO_RECORD_ID);
			lv_obj_t *record_type_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_RECORD_OBJ_RECORD_TYPE_ID);
			lv_obj_set_style_local_value_color(auto_record_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
			lv_obj_set_style_local_value_color(record_type_label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));
		}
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

static void LAYOUT_ENTER_FUNC(setting_record)
{
	backlight_enable(true);
	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(NULL);
	setting_main_btn_create(0);

	setting_record_auto_record_btn_create();
	setting_record_type_btn_create();

	if (OWNID == 1)
	{
		setting_record_motion_btn_create();
		setting_record_aways_btn_create();
		// layout_setting_record_enable_btn_create();
		// layout_setting_record_on_label_create();
		// layout_setting_record_off_label_create();
	}

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_record_cb);

	standby_timer_restart(true);
}

static void LAYOUT_QUIT_FUNC(setting_record)
{
	selete_right_flag = false;
	selete_right_obj_flag = 0;
	msg_flag = false;
	selete_auto_record_obj_flag = 0;
	witch_msg_flag = 0;
	layout_button_callback_register(NULL);

	if (user_data_get()->record_type == 0 && user_data_get()->auto_record_mode != 0) // hlf
		user_data_get()->auto_record_mode = 1;
	else if (user_data_get()->record_type == 1 && user_data_get()->auto_record_mode != 0)
		user_data_get()->auto_record_mode = 2;
	user_data_save();
}

CREATE_LAYOUT(setting_record);