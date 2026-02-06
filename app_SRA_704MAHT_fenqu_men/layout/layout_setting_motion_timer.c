#include "layout_define.h"

#define LAYOUT_SETTING_MOTION_TIMER_OBJ_CONT 0x01
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_START_YEAR 0X02
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MON 0X03
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_START_DAY 0X04
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_START_HOUR 0X05
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MIN 0X06
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_START_SEC 0X07

#define LAYOUT_SETTING_MOTION_TIMER_OBJ_END_YEAR 0X08
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MON 0X09
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_END_DAY 0X0A
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_END_HOUR 0X0F
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MIN 0X10
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_END_SEC 0X11

#define LAYOUT_SETTING_MOTION_TIMER_OBJ_BG_ID 0X15
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_SWITCH_ID 0X16

#define LAYOUT_SETTING_MOTION_TIMER_OBJ_YEAR_STARE 0X17
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_YEAR_END 0X18
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_MON_STARE 0X19
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_MON_END 0X1A
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_DAY_STARE 0X1B
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_DAY_END 0X1C
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_HOUR_STARE 0X1D
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_HOUR_END 0X1E
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_MIN_STARE 0X1F
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_MIN_END 0X20
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_SEC_STARE 0X21
#define LAYOUT_SETTING_MOTION_TIMER_OBJ_SEC_END 0X22

static void motion_tmer_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_motion));
}

static void setting_motion_time_task(lv_task_t *task)
{
	lv_obj_t *label = (lv_obj_t *)task->user_data;

	struct tm tm;
	user_time_read(&tm);
	lv_label_set_text_fmt(label, "%04d-%02d-%02d %02d:%02d:%02d", tm.tm_year, tm.tm_mon, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
}

/*************************************************************************
 * @brief  显示时间
 * @date   2022-08-27 11:28
 * @author xiaoele
 **************************************************************************/
static bool setting_motion_timer_time_display(void)
{
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	if (label == NULL)
	{
		return false;
	}
	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
	lv_label_set_align(label, LV_LABEL_ALIGN_CENTER);
	lv_obj_set_size(label, LV_VER_RES_MAX / 2, 43);
	lv_obj_align(label, NULL, LV_ALIGN_IN_TOP_MID, 0, 72);

	lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR)); // 黄

	lv_task_t *task = lv_layout_task_create(setting_motion_time_task, 500, LV_TASK_PRIO_MID, label);
	setting_motion_time_task(task);
	lv_task_ready(task);

	/***** 画一条线 *****/
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(obj, LV_HOR_RES_MAX, 2);
	lv_obj_align(obj, label, LV_ALIGN_OUT_BOTTOM_MID, 0, 0);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x323237));
	lv_obj_set_click(obj, false);
	return true;
}

static void setting_motion_timer_enable_btn_up(lv_obj_t *obj)
{
	lv_switch_toggle(obj, LV_ANIM_OFF);
	bool state = (lv_switch_get_state(obj) & LV_STATE_CHECKED) ? true : false;

	user_data_get()->motion.timer_en = state;
	user_data_save();

	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_TIMER_OBJ_CONT);
	if (cont == NULL)
	{
		printf("find LAYOUT_SETTING_MOTION_OBJ_CONT failed \n");
		return;
	}
	lv_obj_set_hidden(cont, !state);
}
/***
** 日期: 2022-05-06 10:12
** 作者: leo.liu
** 函数作用：创建定时器开关按钮
** 返回参数说明：
***/
static void setting_motion_timer_enable_btn_create(void)
{
	lv_obj_t *bg = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(bg, 912, 76);
	lv_obj_set_pos(bg, 56, 139);
	lv_obj_set_id(bg, LAYOUT_SETTING_MOTION_TIMER_OBJ_BG_ID);
	lv_obj_set_style_local_bg_color(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_bg_color(bg, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0x5b5b5b));
	lv_obj_set_style_local_bg_opa(bg, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_style_local_bg_opa(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_state(bg, LV_STATE_CHECKED);

	static obj_click_data click_data = obj_click_data_up_create(setting_motion_timer_enable_btn_up);
	lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56, 150, 912, 68,
												lang_str_get(SETTING_MOTION_LANG_ID_USE_TIMER),
												&click_data,
												user_data_get()->motion.timer_en, 3);
	lv_obj_set_id(obj, LAYOUT_SETTING_MOTION_TIMER_OBJ_SWITCH_ID);

	lv_obj_t* label = lv_label_create(lv_scr_act(), NULL);
	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
	lv_obj_set_size(label, 900, 50);
	lv_obj_set_pos(label, 86, 188);
	lv_label_set_align(label, LV_LABEL_ALIGN_LEFT);
	lv_label_set_text(label, lang_str_get(LANGUAGE_TIP));
	lv_obj_set_style_local_text_color(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xf24c4c));
}

/***
** 日期: 2022-05-06 10:20
** 作者: leo.liu
** 函数作用：创建容器
** 返回参数说明：
***/
static lv_obj_t *setting_motion_timer_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	if (cont == NULL)
	{
		printf("motion detect setting cont create failed \n");
		return NULL;
	}
	lv_obj_set_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_CONT);
	lv_obj_set_size(cont, 912, 372);
	lv_obj_align(cont, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -30);

	lv_obj_set_style_local_bg_color(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_bg_opa(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);

	/***** 判定滚筒是否修改 *****/
	static bool modidy = false;
	modidy = false;
	cont->user_data = &modidy;

	lv_obj_set_hidden(cont, user_data_get()->motion.timer_en == true ? false : true);
	return cont;
}

// static void outline_create(lv_obj_t* obj, int obj_id)
// {
// 	lv_obj_set_id(obj, obj_id);
// 	lv_obj_set_state(obj, LV_STATE_CHECKED);
// 	lv_obj_set_style_local_outline_color(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(THEME_COLOR));
// 	lv_obj_set_style_local_outline_width(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 3);
// 	lv_obj_set_style_local_outline_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_0);
// 	lv_obj_set_style_local_outline_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
// }
/***
** 日期: 2022-05-06 10:26
** 作者: leo.liu
** 函数作用：创建年的滚筒
** 返回参数说明：
***/
static bool setting_motion_timer_year_rooler_create(lv_obj_t *parent)
{
	lv_obj_t *obj1 = setting_time_roller_base(parent, 188, 40, 66, 118, 2021, 2037, user_data_get()->motion.start.tm_year, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_YEAR);
	lv_obj_t *obj2 = setting_time_roller_base(parent, 188, 214, 66, 118, 2021, 2037, user_data_get()->motion.end.tm_year, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_YEAR);
	// lv_obj_set_state(obj1, LV_STATE_CHECKED);
	lv_obj_set_id(obj1, LAYOUT_SETTING_MOTION_TIMER_OBJ_YEAR_STARE);
	lv_obj_set_id(obj2, LAYOUT_SETTING_MOTION_TIMER_OBJ_YEAR_END);

	return true;
}

static bool setting_motion_timer_mon_rooler_create(lv_obj_t *parent)
{
	lv_obj_t *obj1 = setting_time_roller_base(parent, 288, 40, 66, 118, 1, 12, user_data_get()->motion.start.tm_mon, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MON);
	lv_obj_t *obj2 = setting_time_roller_base(parent, 288, 214, 66, 118, 1, 12, user_data_get()->motion.end.tm_mon, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MON);
	lv_obj_set_id(obj1, LAYOUT_SETTING_MOTION_TIMER_OBJ_MON_STARE);
	lv_obj_set_id(obj2, LAYOUT_SETTING_MOTION_TIMER_OBJ_MON_END);
	return true;
}

static bool setting_motion_timer_day_rooler_create(lv_obj_t *parent)
{
	lv_obj_t *obj1 = setting_time_roller_base(parent, 388, 40, 66, 118, 1, 31, user_data_get()->motion.start.tm_mday, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_DAY);
	lv_obj_t *obj2 = setting_time_roller_base(parent, 388, 214, 66, 118, 1, 31, user_data_get()->motion.end.tm_mday, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_DAY);
	lv_obj_set_id(obj1, LAYOUT_SETTING_MOTION_TIMER_OBJ_DAY_STARE);
	lv_obj_set_id(obj2, LAYOUT_SETTING_MOTION_TIMER_OBJ_DAY_END);
	return true;
}

static bool setting_motion_timer_hour_rooler_create(lv_obj_t *parent)
{
	lv_obj_t *obj1 = setting_time_roller_base(parent, 548, 40, 66, 118, 0, 23, user_data_get()->motion.start.tm_hour, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_HOUR);
	lv_obj_t *obj2 = setting_time_roller_base(parent, 548, 214, 66, 118, 0, 23, user_data_get()->motion.end.tm_hour, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_HOUR);
	lv_obj_set_id(obj1, LAYOUT_SETTING_MOTION_TIMER_OBJ_HOUR_STARE);
	lv_obj_set_id(obj2, LAYOUT_SETTING_MOTION_TIMER_OBJ_HOUR_END);
	return true;
}

static bool setting_motion_timer_min_rooler_create(lv_obj_t *parent)
{
	lv_obj_t *obj1 = setting_time_roller_base(parent, 648, 40, 66, 118, 0, 59, user_data_get()->motion.start.tm_min, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MIN);
	lv_obj_t *obj2 = setting_time_roller_base(parent, 648, 214, 66, 118, 0, 59, user_data_get()->motion.end.tm_min, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MIN);
	lv_obj_set_id(obj1, LAYOUT_SETTING_MOTION_TIMER_OBJ_MIN_STARE);
	lv_obj_set_id(obj2, LAYOUT_SETTING_MOTION_TIMER_OBJ_MIN_END);
	return true;
}

static bool setting_motion_timer_sec_rooler_create(lv_obj_t *parent)
{
	lv_obj_t *obj1 = setting_time_roller_base(parent, 748, 40, 66, 118, 0, 59, user_data_get()->motion.start.tm_sec, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_SEC);
	lv_obj_t *obj2 = setting_time_roller_base(parent, 748, 214, 66, 118, 0, 59, user_data_get()->motion.end.tm_sec, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_SEC);
	lv_obj_set_id(obj1, LAYOUT_SETTING_MOTION_TIMER_OBJ_SEC_STARE);
	lv_obj_set_id(obj2, LAYOUT_SETTING_MOTION_TIMER_OBJ_SEC_END);
	return true;
}

/*************************************************************************
 * @brief  滚筒相关的图标
 * @date   2022-08-27 15:11
 * @author xiaoele
 **************************************************************************/
static void setting_motion_timer_icon_display(lv_obj_t *parent)
{
	/* 开始的图标 */
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_pos(obj, 55, 71);
	lv_obj_set_size(obj, 67, 54);
	static rom_bin_info img_start = rom_bin_info_get(ROM_UI_MIDDLE_TIME_START_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_start);

	/* 结束的图标 */
	obj = lv_obj_create(parent, obj);
	lv_obj_set_y(obj, 245);
	static rom_bin_info img_end = rom_bin_info_get(ROM_UI_MIDDLE_TIME_END_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_end);

	/* 中间的向下的三个箭头 */
	obj = lv_obj_create(parent, obj);
	lv_obj_set_pos(obj, 53, 171);
	static rom_bin_info img_arrow = rom_bin_info_get(ROM_UI_SMALL_THREE_ARROW_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_arrow);

	/* 日期中间的 - */
	obj = lv_obj_create(parent, NULL);
	static char string[] = {"-"};
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(40));
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string);
	lv_obj_set_size(obj, 20, 40);

	lv_obj_set_pos(obj, 261, 82);

	obj = lv_obj_create(parent, obj);
	lv_obj_set_x(obj, 356);

	obj = lv_obj_create(parent, obj);
	lv_obj_set_y(obj, 255);

	obj = lv_obj_create(parent, obj);
	lv_obj_set_x(obj, 261);

	/* 时间中间的 ： */
	obj = lv_obj_create(parent, obj);
	static char string_2[] = {":"};
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string_2);

	lv_obj_set_pos(obj, 618, 82);

	obj = lv_obj_create(parent, obj);
	lv_obj_set_x(obj, 718);

	obj = lv_obj_create(parent, obj);
	lv_obj_set_y(obj, 255);

	obj = lv_obj_create(parent, obj);
	lv_obj_set_x(obj, 618);
}

static void obj_selete_display(int flag)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_TIMER_OBJ_CONT);
	lv_obj_t *sw_bg = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_TIMER_OBJ_BG_ID);
	lv_obj_t *img1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_YEAR_STARE);
	lv_obj_t *img2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_YEAR_END);
	lv_obj_t *img3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_MON_STARE);
	lv_obj_t *img4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_MON_END);
	lv_obj_t *img5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_DAY_STARE);
	lv_obj_t *img6 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_DAY_END);
	lv_obj_t *img7 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_HOUR_STARE);
	lv_obj_t *img8 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_HOUR_END);
	lv_obj_t *img9 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_MIN_STARE);
	lv_obj_t *img10 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_MIN_END);
	lv_obj_t *img11 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_SEC_STARE);
	lv_obj_t *img12 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_SEC_END);

	if (flag == 0)
	{
		lv_obj_set_state(sw_bg, LV_STATE_CHECKED);
		lv_obj_set_state(img1, LV_STATE_DEFAULT);
		lv_obj_set_state(img12, LV_STATE_DEFAULT);
	}
	else if (flag == 1)
	{
		lv_obj_set_state(sw_bg, LV_STATE_DEFAULT);
		lv_obj_set_state(img1, LV_STATE_CHECKED);
		lv_obj_set_state(img3, LV_STATE_DEFAULT);
	}
	if (flag == 2)
	{
		lv_obj_set_state(img1, LV_STATE_DEFAULT);
		lv_obj_set_state(img3, LV_STATE_CHECKED);
		lv_obj_set_state(img5, LV_STATE_DEFAULT);
	}
	if (flag == 3)
	{
		lv_obj_set_state(img3, LV_STATE_DEFAULT);
		lv_obj_set_state(img5, LV_STATE_CHECKED);
		lv_obj_set_state(img7, LV_STATE_DEFAULT);
	}
	if (flag == 4)
	{
		lv_obj_set_state(img5, LV_STATE_DEFAULT);
		lv_obj_set_state(img7, LV_STATE_CHECKED);
		lv_obj_set_state(img9, LV_STATE_DEFAULT);
	}
	if (flag == 5)
	{
		lv_obj_set_state(img7, LV_STATE_DEFAULT);
		lv_obj_set_state(img9, LV_STATE_CHECKED);
		lv_obj_set_state(img11, LV_STATE_DEFAULT);
	}
	if (flag == 6)
	{
		lv_obj_set_state(img9, LV_STATE_DEFAULT);
		lv_obj_set_state(img11, LV_STATE_CHECKED);
		lv_obj_set_state(img2, LV_STATE_DEFAULT);
	}
	if (flag == 7)
	{
		lv_obj_set_state(img11, LV_STATE_DEFAULT);
		lv_obj_set_state(img2, LV_STATE_CHECKED);
		lv_obj_set_state(img4, LV_STATE_DEFAULT);
	}
	if (flag == 8)
	{
		lv_obj_set_state(img2, LV_STATE_DEFAULT);
		lv_obj_set_state(img4, LV_STATE_CHECKED);
		lv_obj_set_state(img6, LV_STATE_DEFAULT);
	}
	if (flag == 9)
	{
		lv_obj_set_state(img4, LV_STATE_DEFAULT);
		lv_obj_set_state(img6, LV_STATE_CHECKED);
		lv_obj_set_state(img8, LV_STATE_DEFAULT);
	}
	if (flag == 10)
	{
		lv_obj_set_state(img6, LV_STATE_DEFAULT);
		lv_obj_set_state(img8, LV_STATE_CHECKED);
		lv_obj_set_state(img10, LV_STATE_DEFAULT);
	}
	if (flag == 11)
	{
		lv_obj_set_state(img8, LV_STATE_DEFAULT);
		lv_obj_set_state(img10, LV_STATE_CHECKED);
		lv_obj_set_state(img12, LV_STATE_DEFAULT);
	}
	if (flag == 12)
	{
		lv_obj_set_state(sw_bg, LV_STATE_DEFAULT);
		lv_obj_set_state(img10, LV_STATE_DEFAULT);
		lv_obj_set_state(img12, LV_STATE_CHECKED);
	}
}

static void selete_obj_display(int flag)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_TIMER_OBJ_CONT);
	lv_obj_t *roller1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_YEAR);
	lv_obj_t *roller2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MON);
	lv_obj_t *roller3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_DAY);
	lv_obj_t *roller4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_HOUR);
	lv_obj_t *roller5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MIN);
	lv_obj_t *roller6 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_SEC);
	lv_obj_t *roller7 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_YEAR);
	lv_obj_t *roller8 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MON);
	lv_obj_t *roller9 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_DAY);
	lv_obj_t *roller10 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_HOUR);
	lv_obj_t *roller11 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MIN);
	lv_obj_t *roller12 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_SEC);

	if (flag == 1)
	{
		lv_obj_set_state(roller1, LV_STATE_CHECKED);
		lv_obj_set_state(roller12, LV_STATE_DEFAULT);
		lv_obj_set_state(roller2, LV_STATE_DEFAULT);
	}
	else if (flag == 2)
	{
		lv_obj_set_state(roller1, LV_STATE_DEFAULT);
		lv_obj_set_state(roller2, LV_STATE_CHECKED);
		lv_obj_set_state(roller3, LV_STATE_DEFAULT);
	}
	else if (flag == 3)
	{
		lv_obj_set_state(roller2, LV_STATE_DEFAULT);
		lv_obj_set_state(roller3, LV_STATE_CHECKED);
		lv_obj_set_state(roller4, LV_STATE_DEFAULT);
	}
	else if (flag == 4)
	{
		lv_obj_set_state(roller3, LV_STATE_DEFAULT);
		lv_obj_set_state(roller4, LV_STATE_CHECKED);
		lv_obj_set_state(roller5, LV_STATE_DEFAULT);
	}
	else if (flag == 5)
	{
		lv_obj_set_state(roller4, LV_STATE_DEFAULT);
		lv_obj_set_state(roller5, LV_STATE_CHECKED);
		lv_obj_set_state(roller6, LV_STATE_DEFAULT);
	}
	else if (flag == 6)
	{
		lv_obj_set_state(roller5, LV_STATE_DEFAULT);
		lv_obj_set_state(roller6, LV_STATE_CHECKED);
		lv_obj_set_state(roller7, LV_STATE_DEFAULT);
	}
	else if (flag == 7)
	{
		lv_obj_set_state(roller6, LV_STATE_DEFAULT);
		lv_obj_set_state(roller7, LV_STATE_CHECKED);
		lv_obj_set_state(roller8, LV_STATE_DEFAULT);
	}
	else if (flag == 8)
	{
		lv_obj_set_state(roller7, LV_STATE_DEFAULT);
		lv_obj_set_state(roller8, LV_STATE_CHECKED);
		lv_obj_set_state(roller9, LV_STATE_DEFAULT);
	}
	else if (flag == 9)
	{
		lv_obj_set_state(roller8, LV_STATE_DEFAULT);
		lv_obj_set_state(roller9, LV_STATE_CHECKED);
		lv_obj_set_state(roller10, LV_STATE_DEFAULT);
	}
	else if (flag == 10)
	{
		lv_obj_set_state(roller9, LV_STATE_DEFAULT);
		lv_obj_set_state(roller10, LV_STATE_CHECKED);
		lv_obj_set_state(roller11, LV_STATE_DEFAULT);
	}
	else if (flag == 11)
	{
		lv_obj_set_state(roller10, LV_STATE_DEFAULT);
		lv_obj_set_state(roller11, LV_STATE_CHECKED);
		lv_obj_set_state(roller12, LV_STATE_DEFAULT);
	}
	else if (flag == 12)
	{
		lv_obj_set_state(roller11, LV_STATE_DEFAULT);
		lv_obj_set_state(roller12, LV_STATE_CHECKED);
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
		lv_obj_set_state(roller7, LV_STATE_DEFAULT);
		lv_obj_set_state(roller8, LV_STATE_DEFAULT);
		lv_obj_set_state(roller9, LV_STATE_DEFAULT);
		lv_obj_set_state(roller10, LV_STATE_DEFAULT);
		lv_obj_set_state(roller11, LV_STATE_DEFAULT);
		lv_obj_set_state(roller12, LV_STATE_DEFAULT);
	}
}

static void roller_value_change(int flag, bool type)//type: true:reduce   false:add
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_TIMER_OBJ_CONT);
	lv_obj_t *roller1 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_YEAR);
	lv_obj_t *roller2 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MON);
	lv_obj_t *roller3 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_DAY);
	lv_obj_t *roller4 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_HOUR);
	lv_obj_t *roller5 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MIN);
	lv_obj_t *roller6 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_SEC);
	lv_obj_t *roller7 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_YEAR);
	lv_obj_t *roller8 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MON);
	lv_obj_t *roller9 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_DAY);
	lv_obj_t *roller10 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_HOUR);
	lv_obj_t *roller11 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MIN);
	lv_obj_t *roller12 = lv_obj_get_child_form_id(cont, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_SEC);

	if(flag == 1 && type == true)
	{
		lv_roller_set_selected(roller1, lv_roller_get_selected(roller1)+1, LV_ANIM_OFF);
	}
	else if(flag == 1 && type == false)
	{
		lv_roller_set_selected(roller1, lv_roller_get_selected(roller1)-1, LV_ANIM_OFF);
	}
	else if(flag == 2 && type == true)
	{
		lv_roller_set_selected(roller2, lv_roller_get_selected(roller2)+1, LV_ANIM_OFF);
	}
	else if(flag == 2 && type == false)
	{
		lv_roller_set_selected(roller2, lv_roller_get_selected(roller2)-1, LV_ANIM_OFF);
	}
	else if(flag == 3 && type == true)
	{
		lv_roller_set_selected(roller3, lv_roller_get_selected(roller3)+1, LV_ANIM_OFF);
	}
	else if(flag == 3 && type == false)
	{
		lv_roller_set_selected(roller3, lv_roller_get_selected(roller3)-1, LV_ANIM_OFF);
	}
	else if(flag == 4 && type == true)
	{
		lv_roller_set_selected(roller4, lv_roller_get_selected(roller4)+1, LV_ANIM_OFF);
	}
	else if(flag == 4 && type == false)
	{
		lv_roller_set_selected(roller4, lv_roller_get_selected(roller4)-1, LV_ANIM_OFF);
	}
	else if(flag == 5 && type == true)
	{
		lv_roller_set_selected(roller5, lv_roller_get_selected(roller5)+1, LV_ANIM_OFF);
	}
	else if(flag == 5 && type == false)
	{
		lv_roller_set_selected(roller5, lv_roller_get_selected(roller5)-1, LV_ANIM_OFF);
	}
	else if(flag == 6 && type == true)
	{
		lv_roller_set_selected(roller6, lv_roller_get_selected(roller6)+1, LV_ANIM_OFF);
	}
	else if(flag == 6 && type == false)
	{
		lv_roller_set_selected(roller6, lv_roller_get_selected(roller6)-1, LV_ANIM_OFF);
	}
	else if(flag == 7 && type == true)
	{
		lv_roller_set_selected(roller7, lv_roller_get_selected(roller7)+1, LV_ANIM_OFF);
	}
	else if(flag == 7 && type == false)
	{
		lv_roller_set_selected(roller7, lv_roller_get_selected(roller7)-1, LV_ANIM_OFF);
	}
	else if(flag == 8 && type == true)
	{
		lv_roller_set_selected(roller8, lv_roller_get_selected(roller8)+1, LV_ANIM_OFF);
	}
	else if(flag == 8 && type == false)
	{
		lv_roller_set_selected(roller8, lv_roller_get_selected(roller8)-1, LV_ANIM_OFF);
	}
	else if(flag == 9 && type == true)
	{
		lv_roller_set_selected(roller9, lv_roller_get_selected(roller9)+1, LV_ANIM_OFF);
	}
	else if(flag == 9 && type == false)
	{
		lv_roller_set_selected(roller9, lv_roller_get_selected(roller9)-1, LV_ANIM_OFF);
	}
	else if(flag == 10 && type == true)
	{
		lv_roller_set_selected(roller10, lv_roller_get_selected(roller10)+1, LV_ANIM_OFF);
	}
	else if(flag == 10 && type == false)
	{
		lv_roller_set_selected(roller10, lv_roller_get_selected(roller10)-1, LV_ANIM_OFF);
	}
	else if(flag == 11 && type == true)
	{
		lv_roller_set_selected(roller11, lv_roller_get_selected(roller11)+1, LV_ANIM_OFF);
	}
	else if(flag == 11 && type == false)
	{
		lv_roller_set_selected(roller11, lv_roller_get_selected(roller11)-1, LV_ANIM_OFF);
	}
	else if(flag == 12 && type == true)
	{
		lv_roller_set_selected(roller12, lv_roller_get_selected(roller12)+1, LV_ANIM_OFF);
	}
	else if(flag == 12 && type == false)
	{
		lv_roller_set_selected(roller12, lv_roller_get_selected(roller12)-1, LV_ANIM_OFF);
	}
}

static int obj_flag = 0;
static bool selete_flag = false;
static void layout_setting_motion_time_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *sw = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_TIMER_OBJ_SWITCH_ID);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if (selete_flag == false)
		{
			obj_flag--;
			if (obj_flag < 0)
				obj_flag = 12;
			obj_selete_display(obj_flag);
		}
		else
		{
			roller_value_change(obj_flag,  false);
		}
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if (obj_flag == 0 && selete_flag == false)
		{
			setting_motion_timer_enable_btn_up(sw);
		}
		else if (selete_flag == false)
		{
			selete_obj_display(obj_flag);
			selete_flag = true;
		}
		else if (selete_flag == true)
		{
			selete_flag = false;
			selete_obj_display(13);
		}
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if (selete_flag == false)
		{
			obj_flag++;
			if (obj_flag > 12)
				obj_flag = 0;
			obj_selete_display(obj_flag);
		}
		else
		{
			roller_value_change(obj_flag,  true);
		}
	}
	if (key == KEY_4)
	{
		goto_layout(pLAYOUT(setting_motion));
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

static void LAYOUT_ENTER_FUNC(setting_motion_timer)
{
	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(motion_tmer_cancel_btn_up);

	setting_motion_timer_time_display();
	setting_motion_timer_enable_btn_create();

	lv_obj_t *cont = setting_motion_timer_cont_create();

	setting_motion_timer_year_rooler_create(cont);
	setting_motion_timer_mon_rooler_create(cont);
	setting_motion_timer_day_rooler_create(cont);
	setting_motion_timer_hour_rooler_create(cont);
	setting_motion_timer_min_rooler_create(cont);
	setting_motion_timer_sec_rooler_create(cont);

	setting_motion_timer_icon_display(cont);

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_motion_time_cb);
}

static void LAYOUT_QUIT_FUNC(setting_motion_timer)
{
	obj_flag = 0;
	selete_flag = false;
	layout_button_callback_register(NULL);
	/***** 返回判定是否有修改滚筒的值 *****/
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_MOTION_TIMER_OBJ_CONT);
	// bool modify = *((bool *)parent->user_data);
	if (true)
	{
		/***** year *****/
		char buffer[8] = {0};
		lv_obj_t *obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_YEAR);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.start.tm_year));

		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_YEAR);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.end.tm_year));

		/***** month *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MON);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.start.tm_mon));

		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MON);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.end.tm_mon));

		/***** day *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_DAY);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.start.tm_mday));

		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_DAY);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.end.tm_mday));

		/***** hour *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_HOUR);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.start.tm_hour));

		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_HOUR);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.end.tm_hour));

		/***** min *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_MIN);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.start.tm_min));

		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_MIN);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.end.tm_min));

		/***** sec *****/
		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_START_SEC);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.start.tm_sec));

		obj = lv_obj_get_child_form_id(parent, LAYOUT_SETTING_MOTION_TIMER_OBJ_END_SEC);
		lv_roller_get_selected_str(obj, buffer, 8);
		sscanf(buffer, "%d", &(user_data_get()->motion.end.tm_sec));

		user_data_save();
	}
}

CREATE_LAYOUT(setting_motion_timer);