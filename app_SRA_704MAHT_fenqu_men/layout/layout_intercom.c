#include "layout_define.h"

typedef enum
{
	INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_1 = 0x01,
	INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_2,
	INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_3,
	INTERCOM_CALL_BTN_ID,

	INTERCOM_CALL_MIC_SLIDER_CONT_ID,
	INTERCOM_CALL_VOLOME_SLIDER_CONT_ID,

} intercom_scr_actl_obj_id;

/*****  0xcba a:111 呼叫的id，b:1111 应答的ID, c:1111通话的id*****/
static unsigned int layout_intercom_call_flg = 0x00;

unsigned int layout_intercom_call_mask_get(void)
{
	return layout_intercom_call_flg;
}

void layout_intercom_call_mask_set(unsigned int mask)
{
	layout_intercom_call_flg = mask;
}

/***
**   日期:2022-05-30 09:10:56
**   作者: leo.liu
**   函数作用：返回按钮创建
**   参数说明:
***/
static void intercom_call_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(home));
}
/***
**   日期:2022-05-30 08:59:30
**   作者: leo.liu
**   函数作用：返回按钮创建
**   参数说明:
***/
static void intercom_call_cancel_btn_create(void)
{
	lv_obj_t *obj = lv_btn_create(lv_scr_act(), NULL);
	if (obj == NULL)
	{
		printf("create cancel btn failed \n");
		return;
	}
	lv_obj_set_pos(obj, 36, 18);
	lv_obj_set_size(obj, 58, 58);
	lv_obj_set_hidden(obj, true);

	static rom_bin_info image = rom_bin_info_get(ROM_UI_SMALL_ARROW_LEFT_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &image);
	lv_obj_set_style_local_pattern_align(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);

	static obj_click_data click_data = obj_click_data_up_create(intercom_call_cancel_btn_up);
	obj_click_event_listen(obj, &click_data);
}
/***
**   日期:2022-05-30 08:59:44
**   作者: leo.liu
**   函数作用：头文本创建
**   参数说明:
***/
static void intercom_call_head_label_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	if (obj == NULL)
	{
		printf("create head label failed \n");
		return;
	}

	// lv_obj_set_pos(obj, 582, 23);
	lv_obj_set_size(obj, 118, LV_VER_RES * 0.12);
	lv_obj_set_pos(obj, 56, 24);
	// lv_obj_align(obj, NULL, LV_ALIGN_IN_TOP_MID, 0, 10);

	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_INTERCOM));
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
}

static void call_room_btn_up(lv_obj_t *obj)
{
	lv_obj_t *child = lv_obj_get_child(obj, NULL);
	lv_obj_t *call_btn = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_CALL_BTN_ID);
	lv_obj_t *room1 = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_1);
	lv_obj_t *room2 = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_2);
	lv_obj_t *room3 = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_3);

	if (child == NULL)
	{
		LOG_WHITE("not found child !!\n\r");
		return;
	}

	if (lv_obj_get_state(child, LV_OBJ_PART_MAIN) != LV_STATE_CHECKED)
	{
		lv_obj_set_state(obj, LV_STATE_CHECKED);
		lv_obj_set_state(child, LV_STATE_CHECKED);
		lv_obj_set_state(call_btn, LV_STATE_CHECKED);
	}
	else
	{
		lv_obj_set_state(obj, LV_STATE_DEFAULT);
		lv_obj_set_state(child, LV_STATE_DEFAULT);
	}

	if (lv_obj_get_state(room1, LV_OBJ_PART_MAIN) == LV_STATE_DEFAULT &&
		lv_obj_get_state(room2, LV_OBJ_PART_MAIN) == LV_STATE_DEFAULT &&
		lv_obj_get_state(room3, LV_OBJ_PART_MAIN) == LV_STATE_DEFAULT)
	{
		LOG_WHITE("all room is not select \n\r");
		lv_obj_set_state(call_btn, LV_STATE_DEFAULT);
	}
}

static void intercom_call_room_icon(int x, const char *text, intercom_scr_actl_obj_id id)
{
	/* 底色 */
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, id);
	lv_obj_set_size(cont, 209, 208);
	lv_obj_set_pos(cont, x, 201);
	lv_obj_set_style_local_radius(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 26);
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x1E1E1E));
	// lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_PRESSED, lv_color_hex(0x404040));
	// lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(THEME_COLOR));

	lv_obj_set_style_local_outline_width(cont, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, 2);
	lv_obj_set_style_local_outline_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_style_local_outline_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_outline_color(cont, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(THEME_COLOR));
	static obj_click_data click = obj_click_data_up_create(call_room_btn_up);
	obj_click_event_listen(cont, &click);

	/* 中间 */
	static rom_bin_info image = rom_bin_info_get(ROM_UI_INTERCOM_CALL_ROOM_PNG);
	lv_obj_t *obj = lv_obj_create(cont, NULL);
	lv_obj_set_click(obj, false);
	lv_obj_set_size(obj, 94, 84);
	lv_obj_align(obj, cont, LV_ALIGN_CENTER, 0, -16);
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 6);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xC3A46A));
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0xFFFFFF));
	lv_obj_set_style_local_pattern_image(obj, LV_CHECKBOX_PART_BG, LV_STATE_DEFAULT, &image);

	lv_obj_set_style_local_value_str(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, text);
	lv_obj_set_style_local_value_font(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_align(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	lv_obj_set_style_local_value_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(COLOR_WHITE));
	lv_obj_set_style_local_value_color(cont, LV_OBJ_PART_MAIN, LV_STATE_PRESSED, lv_color_hex(0X8D8D8D));
	lv_obj_set_style_local_value_ofs_y(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 76);
}

/***
**   日期:2022-05-30 09:00:01
**   作者: leo.liu
**   函数作用：呼叫id创建
**   参数说明:
***/
static void intercom_call_call_id_btn_create(void)
{
	intercom_call_room_icon(163, lang_str_get(user_data_get()->etc.deive_id == 0 ? SETTING_ETC_LANG_ID_DEVICE_ID2 : SETTING_ETC_LANG_ID_DEVICE_ID1), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_1);
	intercom_call_room_icon(407, lang_str_get(user_data_get()->etc.deive_id < 2 ? SETTING_ETC_LANG_ID_DEVICE_ID3 : SETTING_ETC_LANG_ID_DEVICE_ID2), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_2);
	intercom_call_room_icon(651, lang_str_get(user_data_get()->etc.deive_id < 3 ? SETTING_ETC_LANG_ID_DEVICE_ID4 : SETTING_ETC_LANG_ID_DEVICE_ID3), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_3);
}

/***
**   日期:2022-06-18 11:25:25
**   作者: leo.liu
**   函数作用：呼叫等待延时
**   参数说明:
***/
static void layout_intercom_call_timeout_task(lv_task_t *task)
{
	lv_obj_t *obj = (lv_obj_t *)task->user_data;
	lv_obj_set_click(obj, true);
	if (cur_layout_get() == pLAYOUT(intercom))
	{
		msg_toast(lang_str_get(NO_ONE_ELSE_ANSWER), 2, 0, 1);
	}
	else
	{
		LOG_WHITE("current layout is n intercom ...\n\r");
	}
	
	lv_task_del(task);
}

static void intercom_call_call_btn_up(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	unsigned int flag = 0;
	lv_obj_t *room_icon = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_1);
	if (lv_obj_get_state(room_icon, LV_OBJ_PART_MAIN) == LV_STATE_CHECKED)
	{
		flag |= user_data_get()->etc.deive_id == 0 ? 0x02 : 0x01;
	}

	room_icon = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_2);

	if (lv_obj_get_state(room_icon, LV_OBJ_PART_MAIN) == LV_STATE_CHECKED)
	{
		flag |= user_data_get()->etc.deive_id < 2 ? 0x04 : 0x02;
	}

	room_icon = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_3);

	if (lv_obj_get_state(room_icon, LV_OBJ_PART_MAIN) == LV_STATE_CHECKED)
	{
		flag |= user_data_get()->etc.deive_id < 3 ? 0x08 : 0x04;
	}

	LOG_WHITE("call 0x%x \n", flag);

	if (flag)
	{
		/*****  发送呼叫 *****/
		layout_intercom_call_flg = flag;
		intercom_cmd_send(layout_intercom_call_flg, CMD_INTERPHONE_CALL);

		lv_obj_set_click(obj, false);
		lv_layout_task_create(layout_intercom_call_timeout_task, 3000, LV_TASK_PRIO_MID, obj);
	}
}

/***
**   日期:2022-05-30 09:39:12
**   作者: leo.liu
**   函数作用：呼叫按钮/图标
**   参数说明:
***/
static void intercom_call_call_btn_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, INTERCOM_CALL_BTN_ID);
	lv_obj_set_size(obj, 132, 132);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -16);
	lv_obj_set_hidden(obj, true);

	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(obj) / 2);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x414141));
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(THEME_COLOR));

	static rom_bin_info img = rom_bin_info_get(ROM_UI_INTERCOM_PHONE_45_DEGREE_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	static obj_click_data click_data = obj_click_data_up_create(intercom_call_call_btn_up);
	obj_click_event_listen(obj, &click_data);
}

/* 为避免触发滑块的事件而重复查找对象，故在此声明全局变量 */
static lv_obj_t *vol_slider = NULL;
static lv_obj_t *mic_slider = NULL;
static lv_obj_t *vol_text = NULL;
static lv_obj_t *mic_text = NULL;

/*************************************************************************
 * @brief  滑块事件处理函数
 * @date   2022-09-01 11:36
 * @author xiaoele
 * @param  obj event
 **************************************************************************/
void intercom_call_volome_mic_slider_event(lv_obj_t *obj, lv_event_t event)
{
	LOG_WHITE("obj parnt id%d\n", obj->parent->obj_id);
	int id = obj->parent->obj_id;

	switch (event)
	{
	case LV_EVENT_VALUE_CHANGED:

		
		if (id == INTERCOM_CALL_VOLOME_SLIDER_CONT_ID) /* 声音滑块 */
		{
			LOG_BLUE("vol slider\n");
			// lv_label_set_text_fmt(vol_text, "%d", lv_slider_get_value(vol_slider));
			// user_data_get()->audio.inter_ring_volume = lv_slider_get_value(vol_slider);
			lv_slider_set_value(obj, user_data_get()->audio.inter_ring_volume, LV_ANIM_OFF);
			lv_label_set_text_fmt(vol_text, "%d", lv_slider_get_value(vol_slider));
			ring_output_gpio_ctrl_volume(user_data_get()->audio.inter_ring_volume);//wxj
			user_data_save();
		}
		else if (id == INTERCOM_CALL_MIC_SLIDER_CONT_ID) /* 麦克风滑块 */
		{
			LOG_BLUE("mic slider\n");
			lv_slider_set_value(obj, user_data_get()->audio.inter_talk_volume, LV_ANIM_OFF);
			lv_label_set_text_fmt(mic_text, "%d", lv_slider_get_value(mic_slider));
			// user_data_get()->audio.inter_talk_volume = lv_slider_get_value(mic_slider);
			talk_output_gpio_ctrl_volume(user_data_get()->audio.inter_talk_volume);
			user_data_save();
		}
		else
		{
			LOG_RED("unkunow slider\n");
		}

		break;
	case LV_EVENT_RELEASED:
		/* 释放时保存数据 */
		LOG_WHITE("released,and now you can save data...\n ");
		user_data_save();
		break;
	// case LV_EVENT_DEFOCUSED:
	// 	lv_obj_set_hidden(obj->parent, true);
	default:
		break;
	}
}

/*************************************************************************
 * @brief  扬声器按钮弹起执行的函数
 * @date   2022-09-01 11:56
 * @author xiaoele
 **************************************************************************/
static void intercom_call_volome_btn_up(lv_obj_t *obj)
{
	lv_obj_t *vol_slider_cont = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_CALL_VOLOME_SLIDER_CONT_ID);

	// lv_obj_t * vol_slider = lv_obj_get_child_form_id(vol_slider_cont, INTERCOM_CALL_VOLOME_SLIDER_ID);

	if (vol_slider_cont == NULL)
	{
		LOG_WHITE("vol_slider_cont not found!\n");
		return;
	}

	if (lv_obj_get_hidden(vol_slider_cont) == true)
	{
		lv_obj_set_hidden(vol_slider_cont, false);
	}
	else
	{
		lv_obj_set_hidden(vol_slider_cont, false);
	}
}

/*************************************************************************
 * @brief  铃声/声音 按钮 滑块 容器 文字
 * @date   2022-09-01 11:56
 * @author xiaoele
 **************************************************************************/
lv_obj_t* intercom_call_volome_btn_create(void)
{
	lv_obj_t *vol_btn = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(vol_btn, 80, 80);
	lv_obj_set_pos(vol_btn, 28, 428);
	// lv_obj_align(vol_btn, NULL, LV_ALIGN_IN_BOTTOM_LEFT, 20, -12);

	lv_obj_set_style_local_radius(vol_btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(vol_btn));
	lv_obj_set_style_local_bg_opa(vol_btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_30);
	lv_obj_set_style_local_bg_color(vol_btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));

	static rom_bin_info png = rom_bin_info_get(ROM_UI_SMALL_VOL_PNG);
	lv_obj_set_style_local_pattern_image(vol_btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &png);

	lv_obj_t *vol_slider_cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(vol_slider_cont, INTERCOM_CALL_VOLOME_SLIDER_CONT_ID);
	lv_obj_set_size(vol_slider_cont, 200, 390);
	lv_obj_align(vol_slider_cont, NULL, LV_ALIGN_IN_BOTTOM_LEFT, 0, -lv_obj_get_height(vol_btn));
	lv_obj_set_hidden(vol_slider_cont, false);

	vol_text = lv_label_create(vol_slider_cont, NULL);
	lv_label_set_long_mode(vol_text, LV_LABEL_LONG_CROP);
	lv_label_set_align(vol_text, LV_LABEL_ALIGN_CENTER);
	lv_obj_set_size(vol_text, 80, 40);
	lv_obj_align(vol_text, vol_btn, LV_ALIGN_OUT_TOP_MID, 0, -4);

	vol_slider = lv_slider_create(vol_slider_cont, NULL);
	lv_slider_set_range(vol_slider, 0, 4);
	lv_obj_set_size(vol_slider, 16, 220);//256
	lv_obj_set_ext_click_area(vol_slider, 16, 16, 8, 8);
	lv_obj_align(vol_slider, vol_text, LV_ALIGN_OUT_TOP_MID, 0, -16);
	lv_obj_set_event_cb(vol_slider, intercom_call_volome_mic_slider_event);
	lv_slider_set_value(vol_slider, user_data_get()->audio.inter_ring_volume, true);

	lv_obj_set_style_local_bg_opa(vol_slider, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_90);
	lv_obj_set_style_local_bg_color(vol_slider, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));

	lv_label_set_text_fmt(vol_text, "%d", lv_slider_get_value(vol_slider));

	static obj_click_data click_data = obj_click_data_up_create(intercom_call_volome_btn_up);
	obj_click_event_listen(vol_btn, &click_data);

	return vol_slider;
}

/*************************************************************************
 * @brief  麦克风按钮弹起时执行的函数
 * @date   2022-09-01 11:55
 * @author xiaoele
 * @param  obj
 **************************************************************************/
static void intercom_call_mic_btn_up(lv_obj_t *obj)
{
	lv_obj_t *mic_slider_cont = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_CALL_MIC_SLIDER_CONT_ID);

	if (mic_slider_cont == NULL)
	{
		LOG_WHITE("mic_slider_cont not found!\n");
		return;
	}

	if (lv_obj_get_hidden(mic_slider_cont) == true)
	{
		lv_obj_set_hidden(mic_slider_cont, false);
	}
	else
	{
		lv_obj_set_hidden(mic_slider_cont, false);
	}
}

/*************************************************************************
 * @brief  麦克风 按钮 滑块 容器
 * @date   2022-09-01 11:54
 * @author xiaoele
 **************************************************************************/
lv_obj_t* intercom_call_mic_btn_create(void)
{
	lv_obj_t *mic_btn = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(mic_btn, 80, 80);
	lv_obj_set_pos(mic_btn, 28, 428);
	// lv_obj_align(mic_btn, NULL, LV_ALIGN_IN_BOTTOM_RIGHT, -12, -12);
	lv_obj_set_hidden(mic_btn, false);

	lv_obj_set_style_local_radius(mic_btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(mic_btn));
	lv_obj_set_style_local_bg_opa(mic_btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_30);
	lv_obj_set_style_local_bg_color(mic_btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));

	static rom_bin_info png = rom_bin_info_get(ROM_UI_SMALL_MIC_PNG);
	lv_obj_set_style_local_pattern_image(mic_btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &png);

	/* 滑块容器 */
	lv_obj_t *mic_slider_cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(mic_slider_cont, INTERCOM_CALL_MIC_SLIDER_CONT_ID);
	lv_obj_set_size(mic_slider_cont, 200, 390);
	// lv_obj_align(mic_slider_cont, NULL, LV_ALIGN_IN_BOTTOM_RIGHT, 0, -lv_obj_get_height(mic_btn));
	lv_obj_align(mic_slider_cont, NULL, LV_ALIGN_IN_BOTTOM_LEFT, 0, -lv_obj_get_height(mic_btn));
	lv_obj_set_hidden(mic_slider_cont, false);

	/* 滑块文字 */
	mic_text = lv_label_create(mic_slider_cont, NULL);
	lv_label_set_long_mode(mic_text, LV_LABEL_LONG_CROP);
	lv_label_set_align(mic_text, LV_LABEL_ALIGN_CENTER);
	lv_obj_set_size(mic_text, 80, 40);
	lv_obj_align(mic_text, mic_btn, LV_ALIGN_OUT_TOP_MID, 0, -4);

	/* 滑块 */
	mic_slider = lv_slider_create(mic_slider_cont, NULL);
	lv_slider_set_range(mic_slider, 0, 4);
	lv_obj_set_size(mic_slider, 16, 220);
	lv_obj_set_ext_click_area(mic_slider, 16, 16, 8, 8);
	lv_obj_align(mic_slider, mic_text, LV_ALIGN_OUT_TOP_MID, 0, -16);
	lv_obj_set_event_cb(mic_slider, intercom_call_volome_mic_slider_event);
	lv_slider_set_value(mic_slider, user_data_get()->audio.inter_talk_volume, true);

	lv_obj_set_style_local_bg_opa(mic_slider, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_90);
	lv_obj_set_style_local_bg_color(mic_slider, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));

	lv_label_set_text_fmt(mic_text, "%d", lv_slider_get_value(mic_slider));

	static obj_click_data click_data = obj_click_data_up_create(intercom_call_mic_btn_up);
	obj_click_event_listen(mic_btn, &click_data);

	return mic_slider;
}

/***
**   日期:2022-05-30 16:59:15
**   作者: leo.liu
**   函数作用：显示本地id
**   参数说明:
***/
static void intercom_local_id_label_create(void)
{
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
	// lv_obj_set_pos(label, 489, 104);
	lv_obj_set_size(label, 301, 43);
	lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_label_set_align(label, LV_LABEL_ALIGN_CENTER);
	lv_obj_align(label, NULL, LV_ALIGN_IN_TOP_MID, 0, 80);

	int loc_dev = user_data_get()->etc.deive_id;
	int id = loc_dev == 0 ? SETTING_ETC_LANG_ID_DEVICE_ID1 : loc_dev == 1 ? SETTING_ETC_LANG_ID_DEVICE_ID2
														 : loc_dev == 2	  ? SETTING_ETC_LANG_ID_DEVICE_ID3
																		  : SETTING_ETC_LANG_ID_DEVICE_ID4;
	lv_label_set_text(label, lang_str_get(id));
	lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));

	/***** 画一条线 *****/
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_pos(obj, 0, 80);
	lv_obj_set_size(obj, LV_HOR_RES_MAX, 1);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));
	lv_obj_set_click(obj, false);
}

static void time_display_task(lv_task_t* task)
{
	static struct tm tm, pre_tm;
	user_time_read(&tm);
	
	if(pre_tm.tm_sec != tm.tm_sec)
	{
		pre_tm.tm_min = tm.tm_min;
		lv_label_set_text_fmt((lv_obj_t*)task->user_data, "%02d:%02d", tm.tm_hour, tm.tm_min);
	}
}

void layout_intercom_time_label_create()
{
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_pos(label, 939, 28);
	lv_label_set_text(label, "");

	lv_layout_task_create(time_display_task, 1000, LV_TASK_PRIO_LOW, label);
}

static bool user1 = false;
static bool user2 = false;
static bool user3 = false;
static void layout_intercom_button_cb(unsigned int key)
{
	lv_obj_t* obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t* obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t* obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t* obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t* obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *room1 = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_1);
	lv_obj_t *room2 = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_2);
	lv_obj_t *room3 = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_SCR_ACTL_OBJ_ID_CALL_NUM_3);
	lv_obj_t *call = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_CALL_BTN_ID);
	
	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);

		if(user1 == false)
		{
			lv_obj_set_state(room1, LV_STATE_CHECKED);
			lv_obj_set_state(room2, LV_STATE_DEFAULT);
			lv_obj_set_state(room3, LV_STATE_DEFAULT);
			user1 = true;
			user2 = false;
			user3 = false;
		}
		else
		{
			lv_obj_set_state(room1, LV_STATE_DEFAULT);
			user1 = false;
		}
		// user1 = !user1;
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		
		if(user2 == false)
		{
			lv_obj_set_state(room2, LV_STATE_CHECKED);
			lv_obj_set_state(room1, LV_STATE_DEFAULT);
			lv_obj_set_state(room3, LV_STATE_DEFAULT);
			user2 = true;
			user1 = false;
			user3 = false;
		}
		else
		{
			lv_obj_set_state(room2, LV_STATE_DEFAULT);
			user2 = false;
		}
		// user2 = !user2;
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		
		if(user3 == false)
		{
			lv_obj_set_state(room3, LV_STATE_CHECKED);
			lv_obj_set_state(room1, LV_STATE_DEFAULT);
			lv_obj_set_state(room2, LV_STATE_DEFAULT);
			user3 = true;
			user1 = false;
			user2 = false;
		}
		else
		{
			lv_obj_set_state(room3, LV_STATE_DEFAULT);
			user3 = false;
		}
		// user3 = !user3;
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);

		// if(user1 == false && user2 == false && user3 == false)
		// {
		// 	lv_obj_set_state(room1, LV_STATE_CHECKED);
		// 	lv_obj_set_state(room2, LV_STATE_CHECKED);
		// 	lv_obj_set_state(room3, LV_STATE_CHECKED);
		// 	user1 = user2 = user3 = true;
		// }

		intercom_call_call_btn_up(call);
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

static void LAYOUT_ENTER_FUNC(intercom)
{
	backlight_enable(true);
	layout_intercom_call_mask_set(0x00);
	intercom_call_cancel_btn_create(); /* 返回 */
	intercom_call_head_label_create(); /* 标题 */
	layout_intercom_time_label_create();/*时间显示*/

	intercom_local_id_label_create();	/* 本地ID */
	intercom_call_call_id_btn_create(); /* 可拨打的ID */

	intercom_call_call_btn_create();   /* 呼叫按钮 */

	// intercom_call_volome_btn_create(); /* 声音/铃声调节按钮 */
	// intercom_call_mic_btn_create();	   /* 麦克风调节按钮 */

	static rom_bin_info button = rom_bin_info_get(ROM_UI_INTERCOM_ROOM_PNG);
	static rom_bin_info call = rom_bin_info_get(ROM_UI_INTERCOM_CALL_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	button_tips_display(&button, &button, &button, &call, &back);
	layout_button_callback_register(layout_intercom_button_cb);
}

static void LAYOUT_QUIT_FUNC(intercom)
{
	const layout *p = cur_layout_get();
	if ((intercom_mastar_id_get() == OWNID) && (p != pLAYOUT(intercom_out)) && (p != pLAYOUT(monitor)))
	{
		usleep(200 * 1000);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
	}
	layout_button_callback_register(NULL);
	user1 = false;
 	user2 = false;
  	user3 = false;
}
CREATE_LAYOUT(intercom);