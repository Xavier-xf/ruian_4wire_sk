#include "layout_define.h"
typedef enum
{
	alarm_list_scr_act_obj_id_list,
	alarm_list_scr_act_obj_id_msg
} alarm_list_scr_act_obj_id;

#define alarm_list_scr_act_obj_id_label 0X10
#define alarm_list_scr_act_obj_id_delete 0X11

static int cur_page = 1;
static int total_page = 0;
static void alarm_list_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(security));
}

/***
** 日期: 2022-05-04 17:30
** 作者: leo.liu
** 函数作用：消息框返回按钮点击事件
** 返回参数说明：
***/
static void alarm_list_msg_cancel_btn_up(lv_obj_t *obj)
{
	setting_msgdialog_msg_bg_delete(alarm_list_scr_act_obj_id_msg);
}

/***
** 日期: 2022-05-04 17:31
** 作者: leo.liu
** 函数作用：消息框确认按钮点击事件
** 返回参数说明：
***/
static void alarm_list_msg_confirm_btn_up(lv_obj_t *obj)
{
	lv_obj_t *dialog = lv_obj_get_child_form_id(lv_scr_act(), alarm_list_scr_act_obj_id_msg);
	if (dialog == NULL)
	{
		printf("find obj dialog failed \n");
		return;
	}
	alarm_list_del_all();
	goto_layout(pLAYOUT(alarm_list));
}
static void layout_alarm_list_delete_btn_up(lv_obj_t *obj)
{
	lv_obj_t *msg = lv_obj_get_child_form_id(lv_scr_act(), alarm_list_scr_act_obj_id_msg);
	if (msg != NULL)
	{
		return;
	}
	msg = setting_msgdialog_msg_bg_create(alarm_list_scr_act_obj_id_msg);
	setting_msgdialog_msg_confirm_and_cancel_btn_create(msg, alarm_list_msg_cancel_btn_up, alarm_list_msg_confirm_btn_up);
	setting_msgdialog_msg_create(msg, lang_str_get(LAN_DELETE_FILE));
}

static lv_obj_t *layout_alarm_list_list_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_y(obj, 75);
	lv_obj_set_size(obj, 934, 75*6+5);
	lv_obj_align_x(obj, NULL, LV_ALIGN_CENTER, 0);
	// lv_page_set_scrollable_fit4(obj, LV_FIT_NONE, LV_FIT_NONE, LV_FIT_MAX, LV_FIT_MAX);
	lv_obj_set_id(obj, alarm_list_scr_act_obj_id_list);
	return obj;
}
static void layout_alarm_list_delete_btn_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(obj, 60, 60);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_TOP_RIGHT, -16, 16);
	lv_obj_set_hidden(obj, true);
	lv_obj_set_id(obj, alarm_list_scr_act_obj_id_delete);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_60_FULL_DELETE_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	static obj_click_data click_data = obj_click_data_up_create(layout_alarm_list_delete_btn_up);
	obj_click_event_listen(obj, &click_data);
}

/***
** 日期: 2022-05-05 14:12
** 作者: leo.liu
** 函数作用：设置右边字符串的按钮
** 返回参数说明：
***/
lv_obj_t *alarm_list_btn_sub_string_create(lv_obj_t *parent, int x, int y, int w, int h, const char *main_string, struct tm *tm)
{
	lv_obj_t *btn = lv_btn_create(parent == NULL ? lv_scr_act() : parent, NULL);
	if (btn == NULL)
	{
		printf("create setting right btn failed \n");
		return NULL;
	}
	lv_obj_set_pos(btn, x, y);
	lv_obj_set_size(btn, w, h);
	lv_obj_set_click(btn, false);
	if (main_string != NULL)
	{
		lv_obj_set_style_local_value_str(btn, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, main_string);
		lv_obj_set_style_local_value_font(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
		lv_obj_set_style_local_value_align(btn, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_IN_LEFT_MID);
		lv_obj_set_style_local_value_color(btn, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0xFF, 0xFF, 0xFF));
	}

	if (tm != NULL)
	{
		lv_obj_t *sub_obj = lv_label_create(parent == NULL ? lv_scr_act() : parent, NULL);
		if (sub_obj == NULL)
		{
			printf("create setting sub string fail \n");
			return btn;
		}
		lv_obj_set_style_local_text_font(sub_obj, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
		lv_label_set_long_mode(sub_obj, LV_LABEL_LONG_CROP);
		lv_obj_set_size(sub_obj, 934, 35);//3000
		lv_obj_set_click(sub_obj, false);

		lv_label_set_text_fmt(sub_obj, "%04d.%02d.%02d %s%02d:%02d:%02d", tm->tm_year, tm->tm_mon, tm->tm_mday, tm->tm_hour < 12 ? "AM" : "PM", tm->tm_hour, tm->tm_min, tm->tm_sec);
		lv_label_set_align(sub_obj, LV_LABEL_ALIGN_RIGHT);
		
		
		lv_obj_set_y(sub_obj,y + 23);
		lv_obj_align_x(sub_obj, parent, LV_ALIGN_IN_RIGHT_MID, -50);
	}

	/***** 设置下底边框 *****/
	lv_obj_set_style_local_border_width(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
	lv_obj_set_style_local_border_color(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x32, 0x32, 0x37));
	lv_obj_set_style_local_border_color(btn, LV_OBJ_PART_MAIN, LV_STATE_PRESSED, lv_color_make(0x32, 0x32, 0x37));
	lv_obj_set_style_local_border_side(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_BORDER_SIDE_BOTTOM);
	lv_page_glue_obj(btn, true);
	return btn;
}

static void alarm_list_info_create(lv_obj_t *parent)
{
	int total = 0;
	if ((alarm_list_total_get(&total) == false) || (total < 1))
	{
		return;
	}
	for (int i = 0; i < 6; i++)//total
	{
		int ch = 0;
		struct tm tm;
		if (alarm_list_get(((cur_page-1)*6)+i, &ch, &tm) == false)
		{
			break;
		}
		alarm_list_btn_sub_string_create(parent, 0, 75 * i, 934, 75,
						 lang_str_get(ch == 1 ? LAYOUT_SECURITY_LANGUAGE_ID_SECURITY_EMERGENCY_1 : LAYOUT_SECURITY_LANGUAGE_ID_SECURITY_EMERGENCY_2),
						 &tm);
	}//96 ->75, 88->75
}

static void alarm_label_create(void)
{
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_id(label, alarm_list_scr_act_obj_id_label);
	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
	lv_obj_set_size(label, 135, 39);
	lv_obj_align(label, NULL, LV_ALIGN_IN_TOP_RIGHT, -52, 30);
	lv_label_set_align(label, LV_LABEL_ALIGN_RIGHT);
	lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));

	int total = 0;
	alarm_list_total_get(&total);
	if(total%6 == 0)
		total_page = total/6;
	else
		total_page = total/6 + 1;
	if(total == 0)
	{
		total_page = 0;
		cur_page = 0;
	}
	lv_label_set_text_fmt(label, "%03d/%03d", cur_page, total_page);
}

static bool x_or_v = true;
extern lv_obj_t* playback_cancel_btn;
extern lv_obj_t* playback_confirm_btn;
static void layout_alarm_list_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);
	lv_obj_t *list = lv_obj_get_child_form_id(lv_scr_act(), alarm_list_scr_act_obj_id_list);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), alarm_list_scr_act_obj_id_label);
	lv_obj_t *msg = lv_obj_get_child_form_id(lv_scr_act(), alarm_list_scr_act_obj_id_msg);
	

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if(msg == NULL)
		{
			cur_page--;
			if(cur_page < 1)
				cur_page = total_page;
			lv_label_set_text_fmt(label, "%03d/%03d", cur_page, total_page);
			lv_obj_clean(list);
			alarm_list_info_create(list);
		}
		else
		{
			x_or_v = false;
			lv_obj_set_state(playback_cancel_btn, LV_STATE_CHECKED);
			lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED); 
		if(x_or_v)
			alarm_list_msg_confirm_btn_up(playback_confirm_btn);
		else
			alarm_list_msg_cancel_btn_up(playback_cancel_btn);
		x_or_v = true;
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if(msg == NULL)
		{
			cur_page++;
			if(cur_page > total_page)
				cur_page = 1;
			lv_label_set_text_fmt(label, "%03d/%03d", cur_page, total_page);
			lv_obj_clean(list);
			alarm_list_info_create(list);
		}
		else
		{
			x_or_v = true;
			lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
			lv_obj_set_state(playback_confirm_btn, LV_STATE_CHECKED);
		}
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		lv_obj_t *delete = lv_obj_get_child_form_id(lv_scr_act(), alarm_list_scr_act_obj_id_delete);
		layout_alarm_list_delete_btn_up(delete);
	}
	if (key == KEY_5)
	{
		lv_obj_set_state(obj5, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(security));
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


static void LAYOUT_ENTER_FUNC(alarm_list)
{
	LOG_WHITE("enter\n");
	setting_head_label_create(lang_str_get(LAYOUT_SECURITY_LANGUAGE_ID_EMERITY_RECORD));
	setting_cancel_btn_create(alarm_list_cancel_btn_up);
	layout_alarm_list_delete_btn_create();

	lv_obj_t *list = layout_alarm_list_list_create();
	alarm_list_info_create(list);
	alarm_label_create();

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_LEFT_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_RIGHT_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_DELETE_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_alarm_list_cb);
}

static void LAYOUT_QUIT_FUNC(alarm_list)
{
	x_or_v = true;
	cur_page = 1;
	layout_button_callback_register(NULL);
}

CREATE_LAYOUT(alarm_list);