#include "layout_define.h"

#define LAYOUT_SETTING_TIME_OBJ_CONT 0X01

#define LAYOUT_SETTING_TIME_OBJ_YEAR 0X02
#define LAYOUT_SETTING_TIME_OBJ_MON 0X03
#define LAYOUT_SETTING_TIME_OBJ_DAY 0X04
#define LAYOUT_SETTING_TIME_OBJ_HOUR 0X05
#define LAYOUT_SETTING_TIME_OBJ_MIN 0X06
#define LAYOUT_SETTING_TIME_OBJ_SEC 0X07

#define LAYOUT_SETTING_VOLUME_VOL_OBJ_YEAR 0x64
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_MON 0x65
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_DAY 0x66
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_HOUR 0x67
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_MIN 0x68
#define LAYOUT_SETTING_VOLUME_VOL_OBJ_SEC 0x69
/***
** 日期: 2022-05-09 15:54
** 作者: leo.liu
** 函数作用：进入日历有两个地方进入，功能需求是要求从哪个界面进入，则返回到某界面，
** 返回参数说明：0x01:home 进入 ，0x02：set页面进入
***/
static char setting_time_enter_flag = 0x00;
void setting_time_enter_flag_set(char flag)
{
	setting_time_enter_flag = flag;
}

/***
** 日期: 2022-05-10 08:01
** 作者: leo.liu
** 函数作用：返回按钮事件
** 返回参数说明：
***/
static void setting_time_cancel_btn_up(lv_obj_t *obj)
{
	if (setting_time_enter_flag == 0x02)
	{
		goto_layout(pLAYOUT(setting_date_time));
	}
	else if (setting_time_enter_flag == 0x01)
	{
		goto_layout(pLAYOUT(calendar));
	}
}

/***
** 日期: 2022-05-06 10:20
** 作者: leo.liu
** 函数作用：创建容器
** 返回参数说明：
***/
static lv_obj_t *setting_time_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	if (cont == NULL)
	{
		printf("time setting cont create failed \n");
		return NULL;
	}

	
	lv_obj_set_id(cont, LAYOUT_SETTING_TIME_OBJ_CONT);
	lv_obj_set_size(cont, LV_HOR_RES_MAX-120, LV_VER_RES_MAX/3);
	lv_obj_align(cont, NULL, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_local_bg_opa(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);

	/***** 判定滚筒是否修改 *****/
	static bool modidy = false;
	modidy = false;
	cont->user_data = &modidy;
	return cont;
}

/***
** 日期: 2022-05-06 10:26
** 作者: leo.liu
** 函数作用：创建年的滚筒
** 返回参数说明：
***/
static bool setting_time_year_rooler_create(lv_obj_t *parent, struct tm *tm)
{
	lv_obj_t *obj = setting_time_roller_base(parent, 0, 0, 100, 184, 2021, 2037, tm->tm_year, LAYOUT_SETTING_TIME_OBJ_YEAR);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_VOL_OBJ_YEAR);
	lv_obj_set_state(obj, LV_STATE_CHECKED);
	return true;
}

static bool setting_time_mon_rooler_create(lv_obj_t *parent, struct tm *tm)
{
	lv_obj_t *obj = setting_time_roller_base(parent, 153, 0, 100, 184, 1, 12, tm->tm_mon, LAYOUT_SETTING_TIME_OBJ_MON);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_VOL_OBJ_MON);
	return true;
}

static bool setting_time_day_rooler_create(lv_obj_t *parent, struct tm *tm)
{
	lv_obj_t *obj = setting_time_roller_base(parent, 306, 0, 100, 184, 1, 31, tm->tm_mday, LAYOUT_SETTING_TIME_OBJ_DAY);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_VOL_OBJ_DAY);
	return true;
}

static bool setting_time_hour_rooler_create(lv_obj_t *parent, struct tm *tm)
{
	lv_obj_t *obj = setting_time_roller_base(parent, 507, 0, 100, 184, 0, 23, tm->tm_hour, LAYOUT_SETTING_TIME_OBJ_HOUR);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_VOL_OBJ_HOUR);
	return true;
}

static bool setting_time_min_rooler_create(lv_obj_t *parent, struct tm *tm)
{
	lv_obj_t *obj = setting_time_roller_base(parent, 660, 0, 100, 184, 0, 59, tm->tm_min, LAYOUT_SETTING_TIME_OBJ_MIN);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_VOL_OBJ_MIN);
	return true;
}

static bool setting_time_sec_rooler_create(lv_obj_t *parent, struct tm *tm)
{
	lv_obj_t *obj = setting_time_roller_base(parent, 813, 0, 100, 184, 0, 59, tm->tm_sec, LAYOUT_SETTING_TIME_OBJ_SEC);
	lv_obj_set_id(obj, LAYOUT_SETTING_VOLUME_VOL_OBJ_SEC);
	return true;
}

/***
** 日期: 2022-05-06 13:29
** 作者: leo.liu
** 函数作用：所需图标显示
** 返回参数说明：
***/
static void setting_time_icon_display(lv_obj_t *parent)
{
	static char string[2] = {"-"};
	static char string_2[2] = {":"};

	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(obj, 44, 90);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(40));
	lv_obj_align_y(obj, parent, LV_ALIGN_CENTER, 0);

	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string);

	lv_obj_set_x(obj, 106);		/* 1 */

	obj = lv_obj_create(parent, obj);
	lv_obj_set_x(obj, 262);		/* 2 */

	obj = lv_obj_create(parent, obj);
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string_2);
	lv_obj_set_x(obj, 628-12);		/* 3 */

	obj = lv_obj_create(parent, obj);
	lv_obj_set_x(obj, 782-12);		/* 4 */
}


static void obj_img_display(int flag)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_TIME_OBJ_CONT);
	lv_obj_t *bg1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_VOLUME_VOL_OBJ_YEAR);
	lv_obj_t *bg2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_VOLUME_VOL_OBJ_MON);
	lv_obj_t *bg3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_VOLUME_VOL_OBJ_DAY);
	lv_obj_t *bg4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_VOLUME_VOL_OBJ_HOUR);
	lv_obj_t *bg5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_VOLUME_VOL_OBJ_MIN);
	lv_obj_t *bg6 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_VOLUME_VOL_OBJ_SEC);

	if(flag == 0)
	{
		lv_obj_set_state(bg6, LV_STATE_DEFAULT);
		lv_obj_set_state(bg1, LV_STATE_CHECKED);
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
	}
	else if(flag == 1)
	{
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
		lv_obj_set_state(bg2, LV_STATE_CHECKED);
		lv_obj_set_state(bg3, LV_STATE_DEFAULT);
	}
	else if(flag == 2)
	{
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
		lv_obj_set_state(bg3, LV_STATE_CHECKED);
		lv_obj_set_state(bg4, LV_STATE_DEFAULT);
	}
	else if(flag == 3)
	{
		lv_obj_set_state(bg3, LV_STATE_DEFAULT);
		lv_obj_set_state(bg4, LV_STATE_CHECKED);
		lv_obj_set_state(bg5, LV_STATE_DEFAULT);
	}
	else if(flag == 4)
	{
		lv_obj_set_state(bg4, LV_STATE_DEFAULT);
		lv_obj_set_state(bg5, LV_STATE_CHECKED);
		lv_obj_set_state(bg6, LV_STATE_DEFAULT);
	}
	else if(flag == 5)
	{
		lv_obj_set_state(bg5, LV_STATE_DEFAULT);
		lv_obj_set_state(bg6, LV_STATE_CHECKED);
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
	}
}

static void obj_selete_display(int flag)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_TIME_OBJ_CONT);
	lv_obj_t *roller1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_YEAR);
	lv_obj_t *roller2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_MON);
	lv_obj_t *roller3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_DAY);
	lv_obj_t *roller4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_HOUR);
	lv_obj_t *roller5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_MIN);
	lv_obj_t *roller6 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_SEC);

	if(flag == 0)
	{
		lv_obj_set_state(roller6, LV_STATE_DEFAULT);
		lv_obj_set_state(roller1, LV_STATE_CHECKED);
		lv_obj_set_state(roller2, LV_STATE_DEFAULT);
	}
	else if(flag == 1)
	{
		lv_obj_set_state(roller1, LV_STATE_DEFAULT);
		lv_obj_set_state(roller2, LV_STATE_CHECKED);
		lv_obj_set_state(roller3, LV_STATE_DEFAULT);
	}
	else if(flag == 2)
	{
		lv_obj_set_state(roller2, LV_STATE_DEFAULT);
		lv_obj_set_state(roller3, LV_STATE_CHECKED);
		lv_obj_set_state(roller4, LV_STATE_DEFAULT);
	}
	else if(flag == 3)
	{
		lv_obj_set_state(roller3, LV_STATE_DEFAULT);
		lv_obj_set_state(roller4, LV_STATE_CHECKED);
		lv_obj_set_state(roller5, LV_STATE_DEFAULT);
	}
	else if(flag == 4)
	{
		lv_obj_set_state(roller4, LV_STATE_DEFAULT);
		lv_obj_set_state(roller5, LV_STATE_CHECKED);
		lv_obj_set_state(roller6, LV_STATE_DEFAULT);
	}
	else if(flag == 5)
	{
		lv_obj_set_state(roller5, LV_STATE_DEFAULT);
		lv_obj_set_state(roller6, LV_STATE_CHECKED);
		lv_obj_set_state(roller1, LV_STATE_DEFAULT);
	}
	else
	{
		lv_obj_set_state(roller1, LV_STATE_DEFAULT);
		lv_obj_set_state(roller2, LV_STATE_DEFAULT);
		lv_obj_set_state(roller3, LV_STATE_DEFAULT);
		lv_obj_set_state(roller4, LV_STATE_DEFAULT);
		lv_obj_set_state(roller5, LV_STATE_DEFAULT);
		lv_obj_set_state(roller6, LV_STATE_DEFAULT);
	}
}

static void roller_add_reduec(int flag, bool type)//type:  true:left  false:right
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_TIME_OBJ_CONT);
	lv_obj_t *roller1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_YEAR);
	lv_obj_t *roller2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_MON);
	lv_obj_t *roller3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_DAY);
	lv_obj_t *roller4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_HOUR);
	lv_obj_t *roller5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_MIN);
	lv_obj_t *roller6 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_TIME_OBJ_SEC);

	if(flag == 0 && type == false)
	{
		lv_roller_set_selected(roller1, lv_roller_get_selected(roller1)+1, LV_ANIM_OFF);
	}
	else if(flag == 0 && type == true)
	{
		lv_roller_set_selected(roller1, lv_roller_get_selected(roller1)-1, LV_ANIM_OFF);
	}
	else if(flag == 1 && type == false)
	{
		lv_roller_set_selected(roller2, lv_roller_get_selected(roller2)+1, LV_ANIM_OFF);
	}
	else if(flag == 1 && type == true)
	{
		lv_roller_set_selected(roller2, lv_roller_get_selected(roller2)-1, LV_ANIM_OFF);
	}
	else if(flag == 2 && type == false)
	{
		lv_roller_set_selected(roller3, lv_roller_get_selected(roller3)+1, LV_ANIM_OFF);
	}
	else if(flag == 2 && type == true)
	{
		lv_roller_set_selected(roller3, lv_roller_get_selected(roller3)-1, LV_ANIM_OFF);
	}
	else if(flag == 3 && type == false)
	{
		lv_roller_set_selected(roller4, lv_roller_get_selected(roller4)+1, LV_ANIM_OFF);
	}
	else if(flag == 3 && type == true)
	{
		lv_roller_set_selected(roller4, lv_roller_get_selected(roller4)-1, LV_ANIM_OFF);
	}
	else if(flag == 4 && type == false)
	{
		lv_roller_set_selected(roller5, lv_roller_get_selected(roller5)+1, LV_ANIM_OFF);
	}
	else if(flag == 4 && type == true)
	{
		lv_roller_set_selected(roller5, lv_roller_get_selected(roller5)-1, LV_ANIM_OFF);
	}
	else if(flag == 5 && type == false)
	{
		lv_roller_set_selected(roller6, lv_roller_get_selected(roller6)+1, LV_ANIM_OFF);
	}
	else if(flag == 5 && type == true)
	{
		lv_roller_set_selected(roller6, lv_roller_get_selected(roller6)-1, LV_ANIM_OFF);
	}
}

static int obj_flag = 0;
static bool selete_obj_flag = false;
static void layout_setting_time_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if(selete_obj_flag == false)
		{
			obj_flag--;
			if(obj_flag < 0)
				obj_flag = 5;
			obj_img_display(obj_flag);
		}
		else
		{
			roller_add_reduec(obj_flag, true);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if(selete_obj_flag == false)
		{
			selete_obj_flag = true;
			obj_selete_display(obj_flag);
		}
		else
		{
			selete_obj_flag = false;
			obj_selete_display(6);
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if(selete_obj_flag == false)
		{
			obj_flag++;
			if(obj_flag > 5)
				obj_flag = 0;
			obj_img_display(obj_flag);
		}
		else
		{
			roller_add_reduec(obj_flag, false);
		}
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

static void LAYOUT_ENTER_FUNC(setting_time)
{

	setting_head_label_create(lang_str_get(LAN_DATE_TIME));
	setting_cancel_btn_create(setting_time_cancel_btn_up);

	lv_obj_t *cont = setting_time_cont_create();

	struct tm tm;
	user_time_read(&tm);

	setting_time_year_rooler_create(cont, &tm);
	setting_time_mon_rooler_create(cont, &tm);
	setting_time_day_rooler_create(cont, &tm);
	setting_time_hour_rooler_create(cont, &tm);
	setting_time_min_rooler_create(cont, &tm);
	setting_time_sec_rooler_create(cont, &tm);

	setting_time_icon_display(cont);

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_time_cb);
}


static void LAYOUT_QUIT_FUNC(setting_time)
{
	obj_flag = 0;
	selete_obj_flag = false;
	layout_button_callback_register(NULL);
	/***** 返回判定是否有修改滚筒的值 *****/
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_TIME_OBJ_CONT);
	// bool modify = *((bool *)parent->user_data);
	if (true)
	{
		standby_timer_close();
		struct tm tm;
		/***** year *****/
		char buffer[8] = {0};
		lv_obj_t *obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_TIME_OBJ_YEAR);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(tm.tm_year));
		/***** month *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_TIME_OBJ_MON);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(tm.tm_mon));

		/***** day *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_TIME_OBJ_DAY);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(tm.tm_mday));

		/***** hour *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_TIME_OBJ_HOUR);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(tm.tm_hour));

		/***** min *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_TIME_OBJ_MIN);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(tm.tm_min));

		/***** sec *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_TIME_OBJ_SEC);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(tm.tm_sec));

		user_time_set(&tm);
		
		standby_timer_restart(true);
	}
}

CREATE_LAYOUT(setting_time);