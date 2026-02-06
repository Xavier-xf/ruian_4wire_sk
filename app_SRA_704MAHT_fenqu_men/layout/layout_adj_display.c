#include "layout_define.h"

typedef enum
{
	adj_disp_scr_act_obj_id_adj_head,
	adj_disp_scr_act_obj_id_adj_cont,
} adj_disp_scr_act_obj_id;
typedef enum
{
	adj_cont_obj_id_brighness = 0,
	adj_cont_obj_id_const = 2,
	adj_cont_obj_id_color = 4,
} adj_cont_obj_id;

void layout_monitor_adj_bar_base_create(lv_obj_t *parent, int x, int w, int y, int max, obj_click_data *left_click, obj_click_data *right_click, int bar_id, int vol, char flg);
extern lv_obj_t *layout_monitor_btn_base_create(lv_obj_t *parent, int x, int y, int w, int h, const char *text, obj_click_data *click_data, rom_bin_info *img_1, rom_bin_info *img_2, int btn_id);

static lv_obj_t *layout_adj_display_btn_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, adj_disp_scr_act_obj_id_adj_cont);
	lv_obj_set_pos(cont, 0, 300);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, 300);

	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x00008));

	return cont;
}

/***
** 日期: 2022-05-17 08:06
** 作者: leo.liu
** 函数作用：创建亮度进图条
** 返回参数说明：
***/
static void layout_adj_brightness_bar_left_up(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), adj_disp_scr_act_obj_id_adj_cont);
	lv_obj_t *bar = lv_obj_get_child_form_id(parent, adj_cont_obj_id_brighness);
	lv_obj_t *label = lv_obj_get_child_form_id(parent, adj_cont_obj_id_brighness + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol > 0)
		{
			vol--;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			monitor_display_brightness_vol_set(vol);
			display_bright_adj(vol, INVALID_FORMAT);
		}
	}
}
static void layout_adj_brightness_bar_right_up(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), adj_disp_scr_act_obj_id_adj_cont);
	lv_obj_t *bar = lv_obj_get_child_form_id(parent, adj_cont_obj_id_brighness);
	lv_obj_t *label = lv_obj_get_child_form_id(parent, adj_cont_obj_id_brighness + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol < 20)
		{
			vol++;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			monitor_display_brightness_vol_set(vol);
			display_bright_adj(vol, INVALID_FORMAT);
		}
	}
}
static void layout_adj_brightness_bar_create(lv_obj_t *parent)
{
	static obj_click_data left = obj_click_data_up_create(layout_adj_brightness_bar_left_up);
	static obj_click_data right = obj_click_data_up_create(layout_adj_brightness_bar_right_up);

	layout_monitor_adj_bar_base_create(parent, 493, 410, 33, 20, &left, &right, adj_cont_obj_id_brighness, monitor_display_brightness_vol_get(), 0x01);
}
/***
** 日期: 2022-05-17 08:06
** 作者: leo.liu
** 函数作用：创建对比度进图条
** 返回参数说明：
***/
static void layout_adj_cont_bar_left_up(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), adj_disp_scr_act_obj_id_adj_cont);
	lv_obj_t *bar = lv_obj_get_child_form_id(parent, adj_cont_obj_id_const);
	lv_obj_t *label = lv_obj_get_child_form_id(parent, adj_cont_obj_id_const + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol > 0)
		{
			vol--;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			monitor_display_cont_vol_set(vol);
			display_const_adj(vol, INVALID_FORMAT);
		}
	}
}
static void layout_adj_cont_bar_right_up(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), adj_disp_scr_act_obj_id_adj_cont);
	lv_obj_t *bar = lv_obj_get_child_form_id(parent, adj_cont_obj_id_const);
	lv_obj_t *label = lv_obj_get_child_form_id(parent, adj_cont_obj_id_const + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol < 20)
		{
			vol++;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			monitor_display_cont_vol_set(vol);
			display_const_adj(vol, INVALID_FORMAT);
		}
	}
}
static void layout_adj_cont_bar_create(lv_obj_t *parent)
{
	static obj_click_data left = obj_click_data_up_create(layout_adj_cont_bar_left_up);
	static obj_click_data right = obj_click_data_up_create(layout_adj_cont_bar_right_up);
	layout_monitor_adj_bar_base_create(parent, 493, 410, 119, 20, &left, &right, adj_cont_obj_id_const, monitor_display_cont_vol_get(), 0x02);
}
/***
** 日期: 2022-05-17 08:06
** 作者: leo.liu
** 函数作用：创建色度进图条
** 返回参数说明：
***/
static void layout_adj_color_bar_left_up(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), adj_disp_scr_act_obj_id_adj_cont);
	lv_obj_t *bar = lv_obj_get_child_form_id(parent, adj_cont_obj_id_color);
	lv_obj_t *label = lv_obj_get_child_form_id(parent, adj_cont_obj_id_color + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol > 0)
		{
			vol--;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			monitor_display_color_vol_set(vol);
			display_color_adj(vol, INVALID_FORMAT);
		}
	}
}
static void layout_adj_color_bar_right_up(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), adj_disp_scr_act_obj_id_adj_cont);
	lv_obj_t *bar = lv_obj_get_child_form_id(parent, adj_cont_obj_id_color);
	lv_obj_t *label = lv_obj_get_child_form_id(parent, adj_cont_obj_id_color + 1);
	if (bar && label)
	{
		int vol = lv_bar_get_value(bar);
		if (vol < 20)
		{
			vol++;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);

			monitor_display_color_vol_set(vol);
			display_color_adj(vol, INVALID_FORMAT);
		}
	}
}

static void layout_adj_color_bar_create(lv_obj_t *parent)
{
	static obj_click_data left = obj_click_data_up_create(layout_adj_color_bar_left_up);
	static obj_click_data right = obj_click_data_up_create(layout_adj_color_bar_right_up);

	layout_monitor_adj_bar_base_create(parent, 493, 410, 205, 20, &left, &right, adj_cont_obj_id_color, monitor_display_color_vol_get(), 0x03);
}

/***
** 日期: 2022-05-17 09:12
** 作者: leo.liu
** 函数作用：恢复调整
** 返回参数说明：
***/
static void layout_adj_adj_reset_up(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), adj_disp_scr_act_obj_id_adj_cont);
	int brightness = monitor_display_brightness_vol_get();
	int cost = monitor_display_cont_vol_get();
	int color = monitor_display_color_vol_get();
	if (brightness != 10)
	{
		lv_obj_t *bar = lv_obj_get_child_form_id(parent, adj_cont_obj_id_brighness);
		lv_obj_t *label = lv_obj_get_child_form_id(parent, adj_cont_obj_id_brighness + 1);
		if (bar && label)
		{
			int vol = 10;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);
			monitor_display_brightness_vol_set(vol);
			display_bright_adj(vol, INVALID_FORMAT);
		}
	}

	if (cost != 10)
	{
		lv_obj_t *bar = lv_obj_get_child_form_id(parent, adj_cont_obj_id_const);
		lv_obj_t *label = lv_obj_get_child_form_id(parent, adj_cont_obj_id_const + 1);
		if (bar && label)
		{
			int vol = 10;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);
			monitor_display_cont_vol_set(vol);
			display_const_adj(vol, INVALID_FORMAT);
		}
	}
	if (color != 10)
	{
		lv_obj_t *bar = lv_obj_get_child_form_id(parent, adj_cont_obj_id_color);
		lv_obj_t *label = lv_obj_get_child_form_id(parent, adj_cont_obj_id_color + 1);
		if (bar && label)
		{
			int vol = 10;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);
			monitor_display_color_vol_set(vol);
			display_color_adj(vol, INVALID_FORMAT);
		}
	}
}
static void layout_adj_adj_reset_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(layout_adj_adj_reset_up);
	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_27_REFRESH2_PNG);
	layout_monitor_btn_base_create(parent, 1198, 20, 62, 62, NULL, &click_data, &img1, NULL, 0);
}
static void layout_adj_cancel_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_display));
}
static void layout_adj_cancel_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_pos(obj, 40, 16);
	lv_obj_set_size(obj, 58, 58);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_02_BTN_BTN_TITLE_BACK_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	static obj_click_data click_data = obj_click_data_up_create(layout_adj_cancel_up);
	obj_click_event_listen(obj, &click_data);
}

/***
** 日期: 2022-04-28 10:40
** 作者: leo.liu
** 函数作用：创建setting的顶部文本
** 返回参数说明：
***/
static bool layout_adj_head_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	if (obj == NULL)
	{
		printf("create head label failed \n");
		return false;
	}

	// lv_obj_set_pos(obj, 582, 23);
	lv_obj_set_size(obj, 118, 47);
	lv_obj_align(obj, parent, LV_ALIGN_IN_TOP_MID, 0, 24);

	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_CONFIGURATION));
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	return true;
}

/***
** 日期: 2022-05-13 10:29
** 作者: leo.liu
** 函数作用：创建顶部显示区域
** 返回参数说明：
***/
static void layout_adj_head_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, adj_disp_scr_act_obj_id_adj_head);
	lv_obj_set_pos(cont, 0, 0);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, 90);
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x00008));

	layout_adj_cancel_create(cont);
	layout_adj_head_label_create(cont);
}

static void LAYOUT_ENTER_FUNC(adj_display)
{
	LOG_WHITE("enter\n\r");
	layout_adj_head_cont_create();

	lv_obj_t *cont = layout_adj_display_btn_cont_create();
	layout_adj_brightness_bar_create(cont);
	layout_adj_cont_bar_create(cont);
	layout_adj_color_bar_create(cont);
	layout_adj_adj_reset_create(cont);
	monitor_open(true, 0x03);
}

static void LAYOUT_QUIT_FUNC(adj_display)
{
	MON_ENTER_FLG flg = monitor_enter_mask_get();
	if (flg != MON_ENTER_CALL)
	{
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
	}
	video_display_preview_enable(false);
	video_input_skip_frame_count_set(1000);
	fb_gui_layer_rect_fill(0x0, 0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	screen_force_refresh();
	monitor_close();
}

CREATE_LAYOUT(adj_display);