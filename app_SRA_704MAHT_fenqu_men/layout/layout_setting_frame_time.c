#include "layout_define.h"

#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ALWAYS 0X01
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_TIME_RANGE 0X02
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_CONT 0X03

#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_HOUR 0X04
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_MIN 0X05
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_HOUR 0X06
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_MIN 0X07

#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_BG1 0X10
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_BG2 0X11
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER1 0X12
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER2 0X13
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER3 0X14
#define LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER4 0X15

extern lv_obj_t *btn_bg_create(int x, int y, int w, int h, int id);

static void setting_frame_time_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_frame));
}

static void setting_frame_time_always_btn_up(lv_obj_t *obj)
{
	lv_checkbox_set_checked(obj, true);
	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_TIME_RANGE);
	lv_checkbox_set_checked(obj, false);

	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_CONT);
	lv_obj_set_hidden(obj, true);

	user_data_get()->display.frame_time_en = 0;
	user_data_save();
}
/***
** 日期: 2022-05-06 17:16
** 作者: leo.liu
** 函数作用：循环播放
** 返回参数说明：
***/
static void setting_frame_time_always_btn_create(void)
{
	lv_obj_set_state(btn_bg_create(56, 75, 912, 72, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_BG1),LV_STATE_CHECKED);
	static obj_click_data click_data = obj_click_data_up_create(setting_frame_time_always_btn_up);
	lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56+30, 75, 912-30, 72,
						    lang_str_get(SETTING_FRAME_LANG_ID_ALWAYS),
						    &click_data,
						    user_data_get()->display.frame_time_en == 0 ? true : false,
						    2);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ALWAYS);
}

static void setting_frame_time_time_range_btn_up(lv_obj_t *obj)
{
	lv_checkbox_set_checked(obj, true);
	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ALWAYS);
	lv_checkbox_set_checked(obj, false);

	obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_CONT);
	lv_obj_set_hidden(obj, false);

	user_data_get()->display.frame_time_en = 1;
	user_data_save();
}
/***
** 日期: 2022-05-06 17:21
** 作者: leo.liu
** 函数作用：时间段
** 返回参数说明：
***/
static void setting_frame_time_time_range_btn_crate(void)
{
	btn_bg_create(56, 150, 912, 72, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_BG2);
	static obj_click_data click_data = obj_click_data_up_create(setting_frame_time_time_range_btn_up);
	lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56+30, 150, 912-30, 72,
						    lang_str_get(SETTING_FRAME_LANG_ID_TIME_SET),
						    &click_data,
						    user_data_get()->display.frame_time_en ? true : false,
						    2);
	lv_obj_set_id(obj, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_TIME_RANGE);
}

/***
** 日期: 2022-05-05 16:23
** 作者: leo.liu
** 函数作用：frame time设置的容器
** 返回参数说明：
***/
static lv_obj_t *setting_frame_time_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	if (cont == NULL)
	{
		printf("motion detect setting cont create failed \n");
		return NULL;
	}
	lv_obj_set_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_CONT);
	lv_obj_set_pos(cont, 56, 225);
	lv_obj_set_size(cont, 912, 372);

	lv_obj_set_style_local_bg_color(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_bg_opa(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);

	static bool modidy = false;
	modidy = false;
	cont->user_data = &modidy;
	lv_obj_set_hidden(cont, user_data_get()->display.frame_time_en == 0 ? true : false);
	return cont;
}

/***
** 日期: 2022-05-06 17:24
** 作者: leo.liu
** 函数作用：创建时间显示滚筒
** 返回参数说明：
***/
static void setting_frame_time_roller_create(lv_obj_t *parent)
{
	lv_obj_t *obj1 = setting_time_roller_base(parent, 328 - 200, 374 - 286, 100, 184, 0, 23, user_data_get()->display.frame_time_start / 60, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_HOUR);
	lv_obj_t *obj2 = setting_time_roller_base(parent, 428 - 200, 374 - 286, 100, 184, 0, 59, user_data_get()->display.frame_time_start % 60, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_MIN);

	lv_obj_t *obj3 = setting_time_roller_base(parent, 795 - 200, 374 - 286, 100, 184, 0, 23, user_data_get()->display.frame_time_end / 60, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_HOUR);
	lv_obj_t *obj4 = setting_time_roller_base(parent, 895 - 200, 374 - 286, 100, 184, 0, 59, user_data_get()->display.frame_time_end % 60, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_MIN);

	lv_obj_set_id(obj1, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER1);
	lv_obj_set_id(obj2, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER2);
	lv_obj_set_id(obj3, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER3);
	lv_obj_set_id(obj4, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER4);
}

/***
** 日期: 2022-05-06 13:29
** 作者: leo.liu
** 函数作用：所需图标显示
** 返回参数说明：
***/
static void setting_frame_time_text_display(lv_obj_t *parent)
{

	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(obj, 75, 47);
	lv_obj_align(obj, lv_obj_get_child_form_id(parent, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_HOUR), LV_ALIGN_OUT_LEFT_MID, -8, 0);
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_FRAME_LANG_ID_START));		/* start */

	obj = lv_obj_create(parent, obj);
	lv_obj_align(obj, lv_obj_get_child_form_id(parent, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_HOUR), LV_ALIGN_OUT_LEFT_MID, -8, 0);
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(SETTING_FRAME_LANG_ID_END));			/* end */

	static char string[2] = {":"};
	obj = lv_obj_create(parent, obj);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(40));
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string);
	lv_obj_set_width(obj, 44);
	lv_obj_set_x(obj, 200+4);

	obj = lv_obj_create(parent, obj);
	lv_obj_set_x(obj, 680-4);
}

static void obj_selete_flag(int flag)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_CONT);
	lv_obj_t *bg1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_BG1);
	lv_obj_t *bg2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_BG2);
	lv_obj_t *roller1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER1);
	lv_obj_t *roller2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER2);
	lv_obj_t *roller3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER3);
	lv_obj_t *roller4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ROLLER4);

	if(flag == 0)
	{
		lv_obj_set_state(roller4, LV_STATE_DEFAULT);
		lv_obj_set_state(bg1, LV_STATE_CHECKED);
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
	}
	else if(flag == 1)
	{
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
		lv_obj_set_state(bg2, LV_STATE_CHECKED);
		lv_obj_set_state(roller1, LV_STATE_DEFAULT);
	}
	else if(flag == 2)
	{
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
		lv_obj_set_state(roller1, LV_STATE_CHECKED);
		lv_obj_set_state(roller2, LV_STATE_DEFAULT);
	}
	else if(flag == 3)
	{
		lv_obj_set_state(roller1, LV_STATE_DEFAULT);
		lv_obj_set_state(roller2, LV_STATE_CHECKED);
		lv_obj_set_state(roller3, LV_STATE_DEFAULT);
	}
	else if(flag == 4)
	{
		lv_obj_set_state(roller2, LV_STATE_DEFAULT);
		lv_obj_set_state(roller3, LV_STATE_CHECKED);
		lv_obj_set_state(roller4, LV_STATE_DEFAULT);
	}
	else if(flag == 5)
	{
		lv_obj_set_state(roller3, LV_STATE_DEFAULT);
		lv_obj_set_state(roller4, LV_STATE_CHECKED);
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
	}
}

static bool roller_flag = false;
static void obj_btn_up(int flag)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_CONT);
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_ALWAYS);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_TIME_RANGE);
	lv_obj_t *roller1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_HOUR);
	lv_obj_t *roller2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_MIN);
	lv_obj_t *roller3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_HOUR);
	lv_obj_t *roller4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_MIN);

	if(flag == 0)
	{
		setting_frame_time_always_btn_up(obj1);
	}
	else if(flag == 1)
	{
		setting_frame_time_time_range_btn_up(obj2);
	}
	else if(flag == 2)
	{
		roller_flag = !roller_flag;
		if(roller_flag)
			lv_obj_set_state(roller1, LV_STATE_CHECKED);
		else
			lv_obj_set_state(roller1, LV_STATE_DEFAULT);
	}
	else if(flag == 3)
	{
		roller_flag = !roller_flag;
		if(roller_flag)
			lv_obj_set_state(roller2, LV_STATE_CHECKED);
		else
			lv_obj_set_state(roller2, LV_STATE_DEFAULT);
	}
	else if(flag == 4)
	{
		roller_flag = !roller_flag;
		if(roller_flag)
			lv_obj_set_state(roller3, LV_STATE_CHECKED);
		else
			lv_obj_set_state(roller3, LV_STATE_DEFAULT);
	}
	else if(flag == 5)
	{
		roller_flag = !roller_flag;
		if(roller_flag)
			lv_obj_set_state(roller4, LV_STATE_CHECKED);
		else
			lv_obj_set_state(roller4, LV_STATE_DEFAULT);
	}
}

static void roller_add_reduce(int flag, bool type)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_CONT);
	lv_obj_t *roller1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_HOUR);
	lv_obj_t *roller2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_MIN);
	lv_obj_t *roller3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_HOUR);
	lv_obj_t *roller4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_MIN);

	if(flag == 2 && type == false)
	{
		lv_roller_set_selected(roller1, lv_roller_get_selected(roller1)+1, LV_ANIM_OFF);
	}
	else if(flag == 2 && type == true)
	{
		lv_roller_set_selected(roller1, lv_roller_get_selected(roller1)-1, LV_ANIM_OFF);
	}
	else if(flag == 3 && type == false)
	{
		lv_roller_set_selected(roller2, lv_roller_get_selected(roller2)+1, LV_ANIM_OFF);
	}
	else if(flag == 3 && type == true)
	{
		lv_roller_set_selected(roller2, lv_roller_get_selected(roller2)-1, LV_ANIM_OFF);
	}
	else if(flag == 4 && type == false)
	{
		lv_roller_set_selected(roller3, lv_roller_get_selected(roller3)+1, LV_ANIM_OFF);
	}
	else if(flag == 4 && type == true)
	{
		lv_roller_set_selected(roller3, lv_roller_get_selected(roller3)-1, LV_ANIM_OFF);
	}
	else if(flag == 5 && type == false)
	{
		lv_roller_set_selected(roller4, lv_roller_get_selected(roller4)+1, LV_ANIM_OFF);
	}
	else if(flag == 5 && type == true)
	{
		lv_roller_set_selected(roller4, lv_roller_get_selected(roller4)-1, LV_ANIM_OFF);
	}
}

static int obj_flag = 0;
static void layout_setting_frame_time_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_CONT);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if(lv_obj_get_hidden(cont) == true && roller_flag == false)
		{
			obj_flag--;
			if(obj_flag < 0)
				obj_flag = 1;
			obj_selete_flag(obj_flag);
		}
		else if(lv_obj_get_hidden(cont) == false && roller_flag == false)
		{
			obj_flag--;
			if(obj_flag < 0)
				obj_flag = 5;
			obj_selete_flag(obj_flag);
		}
		else if(roller_flag == true)
		{
			roller_add_reduce(obj_flag, true);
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
		if(lv_obj_get_hidden(cont) == true && roller_flag == false)
		{
			obj_flag++;
			if(obj_flag > 1)
				obj_flag = 0;
			obj_selete_flag(obj_flag);
		}
		else if(lv_obj_get_hidden(cont) == false && roller_flag == false)
		{
			obj_flag++;
			if(obj_flag > 5)
				obj_flag = 0;
			obj_selete_flag(obj_flag);
		}
		else if(roller_flag == true)
		{
			roller_add_reduce(obj_flag, false);
		}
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

static void LAYOUT_ENTER_FUNC(setting_frame_time)
{
	LOG_WHITE("enter \n");
	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(setting_frame_time_cancel_btn_up);

	setting_frame_time_always_btn_create();
	setting_frame_time_time_range_btn_crate();

	lv_obj_t *cont = setting_frame_time_cont_create();
	setting_frame_time_roller_create(cont);
	setting_frame_time_text_display(cont);

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_frame_time_cb);
}

static void LAYOUT_QUIT_FUNC(setting_frame_time)
{
	obj_flag = 0;
	roller_flag = false;
	layout_button_callback_register(NULL);
	/***** 返回判定是否有修改滚筒的值 *****/
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_FRAME_TIME_OBJ_ID_CONT);
	// bool modify = *((bool *)parent->user_data);
	if (true)
	{
		int hour = 0, min = 0;
		/***** year *****/
		char buffer[8] = {0};
		lv_obj_t *obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_HOUR);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &hour);

		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_START_MIN);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &min);

		user_data_get()->display.frame_time_start = hour * 60 + min;

		/***** month *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_HOUR);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &hour);

		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_FRAME_TIME_OBJ_ID_END_MIN);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &min);
		user_data_get()->display.frame_time_end = hour * 60 + min;

		
		LOG_WHITE("time start:%d, end:%d \n", user_data_get()->display.frame_time_start, user_data_get()->display.frame_time_end);
		user_data_save();
	}
}

CREATE_LAYOUT(setting_frame_time);