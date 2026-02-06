#include "layout_define.h"
#include "layout_intercom_in_out_talk.h"

#define LAYOUT_INTERCOM_OUT_SLIDER_ID 0x01
unsigned int layout_intercom_call_mask_get(void);
/***
**   日期:2022-05-30 15:05:27
**   作者: leo.liu
**   函数作用：创建顶部容器
**   参数说明:
***/
void intercom_head_cont_crate(int obj_id, const char *string)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, obj_id);
	lv_obj_set_pos(cont, 0, 0);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, 90);
	lv_obj_set_style_local_bg_opa(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x00));

	lv_obj_set_style_local_value_str(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, string);
	lv_obj_set_style_local_value_align(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_IN_LEFT_MID);
	lv_obj_set_style_local_value_ofs_x(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, 20);

	lv_obj_t *line = lv_obj_create(cont, NULL);
	lv_obj_set_size(line, LV_HOR_RES_MAX, 2);
	lv_obj_align(line, cont, LV_ALIGN_IN_BOTTOM_MID, 0, 0);
	lv_obj_set_click(line, false);
	lv_obj_set_style_local_bg_opa(line, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(line, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));
}

/***
**   日期:2022-05-30 16:41:18
**   作者: leo.liu
**   函数作用：超时任务
**   参数说明:
***/
static void intercom_out_timeout_task(lv_task_t *task_t)
{
	lv_obj_t *label = (lv_obj_t *)task_t->user_data;
	int timeout = *((int *)label->user_data);
	if (timeout == 0)
	{
		LOG_WHITE("呼出 超时 \n");
		goto_layout(pLAYOUT(home));
	}
	else
	{
		timeout--;
		*((int *)label->user_data) = timeout;
		lv_label_set_text_fmt(label, "%02d:%02d", timeout / 60, timeout % 60);
	}
}
/***
**   日期:2022-05-30 15:06:44
**   作者: leo.liu
**   函数作用：创建超时文本
**   参数说明:
***/
static void intercom_out_timeout_label_create(int obj_id, int t)
{
	lv_obj_t *head_cont = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_OBJ_ID_HEAD_CONT);
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_id(label, obj_id);
	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
	lv_obj_set_size(label, 80, 43);
	lv_obj_align(label, head_cont, LV_ALIGN_IN_RIGHT_MID, -20, 8);
	lv_label_set_align(label, LV_LABEL_ALIGN_RIGHT);
	static int timeout = 0;
	label->user_data = &timeout;
	timeout = t;
	lv_label_set_text_fmt(label, "%02d:%02d", timeout / 60, timeout % 60);
	lv_layout_task_create(intercom_out_timeout_task, 1000, LV_TASK_PRIO_MID, label);
}



/*************************************************************************
 * @brief  中间的大图标
 * @date   2022-09-28 14:02
 * @author xiaoele
 **************************************************************************/
void intercom_center_icon_create(bool talk)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, INTERCOM_OBJ_ID_CENTER_ICON_CONT);
	lv_obj_set_size(cont, 360, 360);
	lv_obj_align(cont, NULL, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_click(cont, false);


	lv_obj_t * circel = lv_obj_create(cont, NULL);
	lv_obj_set_size(circel, 190, 190);
	lv_obj_align(circel, cont, LV_ALIGN_CENTER,0, 0);
	lv_obj_set_style_local_radius(circel, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(circel)/2); 
	lv_obj_set_style_local_border_width(circel, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
	lv_obj_set_style_local_border_opa(circel, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_30);
	lv_obj_set_style_local_border_color(circel, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));

	circel = lv_obj_create(cont, circel);
	lv_obj_set_size(circel, 170, 170);
	lv_obj_align(circel, cont, LV_ALIGN_CENTER,0, 0);
	lv_obj_set_style_local_radius(circel, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(circel)/2);

	circel = lv_obj_create(cont, circel);
	lv_obj_set_size(circel, 236, 236);
	lv_obj_align(circel, cont, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_local_radius(circel, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(circel)/2);
	lv_obj_set_style_local_border_opa(circel, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);

	if(talk)
	{
		// lv_obj_set_style_local_bg_color(circel, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
	}

}


/*************************************************************************
 * @brief  设置 label 显示的文字
 * @date   2022-09-28 13:32
 * @author xiaoele
 **************************************************************************/
void intercom_call_id_label_display(int find_id)
{
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), find_id);
	if (label == NULL)
	{
		return;
	}

	unsigned int flag = layout_intercom_call_mask_get();
	char buffer[128] = {0};
	if (flag & 0x01)
	{
		sprintf(&buffer[strlen(buffer)], "%s %s\n", ((flag & 0x100) == 0x100) ? "#00FF00" : "#FFFFFF", lang_str_get(SETTING_ETC_LANG_ID_DEVICE_ID1));
	}
	if (flag & 0x02)
	{
		sprintf(&buffer[strlen(buffer)], "%s %s\n", ((flag & 0x200) == 0x200) ? "#00FF00" : "#FFFFFF", lang_str_get(SETTING_ETC_LANG_ID_DEVICE_ID2));
	}
	if (flag & 0x04)
	{
		sprintf(&buffer[strlen(buffer)], "%s %s\n", ((flag & 0x400) == 0x400) ? "#00FF00" : "#FFFFFF", lang_str_get(SETTING_ETC_LANG_ID_DEVICE_ID3));
	}
	if (flag & 0x08)
	{
		sprintf(&buffer[strlen(buffer)], "%s %s\n", ((flag & 0x800) == 0x800) ? "#00FF00" : "#FFFFFF", lang_str_get(SETTING_ETC_LANG_ID_DEVICE_ID4));
	}
	lv_label_set_text(label, buffer);
}


/*************************************************************************
 * @brief  创建文本id label
 * @date   2022-09-28 13:32
 * @author xiaoele
 **************************************************************************/
void intercom_call_id_label_create(int obj_id)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_OBJ_ID_CENTER_ICON_CONT);
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_id(label, obj_id);
	lv_label_set_recolor(label, true);
	lv_label_set_align(label, LV_LABEL_ALIGN_CENTER);
	lv_label_set_long_mode(label, LV_LABEL_LONG_BREAK);

	lv_obj_set_size(label, 396, 396);
	lv_obj_set_auto_realign(label, true);
	lv_obj_align(label, cont, LV_ALIGN_CENTER, 0, 20);

	lv_obj_set_style_local_text_font(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));

	// lv_obj_set_style_local_bg_opa(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	// lv_obj_set_style_local_bg_color(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x223344));
}

/***
**   日期:2022-05-30 15:32:16
**   作者: leo.liu
**   函数作用：隐藏和显示按钮
**   参数说明:
***/
void intercom_obj_hidden(int vol_id, int talk_id, int hand_up, bool en, int cont_id, void (*vol_other_up)(lv_obj_t *obj))
{
	if (vol_id > 0)
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), vol_id);
		lv_obj_set_hidden(obj, en);
	}
	if (talk_id > 0)
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), talk_id);
		lv_obj_set_hidden(obj, en);
	}
	if (hand_up > 0)
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), hand_up);
		lv_obj_set_hidden(obj, en);
	}
	if (cont_id > 0)
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), cont_id);
		lv_obj_set_hidden(obj, !en);
		lv_obj_set_ext_click_area(obj, 0, 0, en == true ? 680 : 0, 0);
		static obj_click_data click_data = obj_click_data_up_create(NULL);
		click_data.up = vol_other_up;
		obj_click_event_listen(obj, &click_data);
	}
}

/***
**   日期:2022-05-30 15:21:09
**   作者: leo.liu
**   函数作用：创建
**   参数说明:
***/
static void intercom_out_handup_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(home));
}

/*************************************************************************
 * @brief  呼出界面的挂断按钮
 * @date   2022-09-28 09:37
 * @author xiaoele
 **************************************************************************/
static void intercom_out_hang_up_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(intercom_out_handup_up);
	static rom_bin_info img_handup = rom_bin_info_get(ROM_UI_INTERCOM_PHONE_0_DEGREE_PNG);

	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, INTERCOM_OUT_OBJ_ID_HANDUP_BTN);
	lv_obj_set_size(obj, 100, 100);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -43);
	lv_obj_set_hidden(obj, true);
	
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(obj)/2);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_handup);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xCD5A5A));
	obj_click_event_listen(obj, &click_data);
}

extern void intercom_call_volome_mic_slider_event(lv_obj_t *obj, lv_event_t event);
static void layout_intercom_out_button_cb(unsigned int key)
{
	lv_obj_t* obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t* obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t* obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t* obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t* obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);
	lv_obj_t* slider = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), 6), LAYOUT_INTERCOM_OUT_SLIDER_ID);
	
	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if(user_data_get()->audio.inter_ring_volume < 4)
			user_data_get()->audio.inter_ring_volume++;
		if((user_data_get()->home_mode != 2) && (!ringplay_ing_check()))//wxj 音量不为为0，打开铃声
		{
			ringplay_play_form_index(user_data_get()->audio.inter_tone, 100, ringplay_intercom_start_default_func, ringplay_intercom_finish_default_func, true, user_data_get()->audio.inter_ring_volume);
		}
		intercom_call_volome_mic_slider_event(slider, LV_EVENT_VALUE_CHANGED);
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if(user_data_get()->audio.inter_ring_volume > 0)
			user_data_get()->audio.inter_ring_volume--;
		if(user_data_get()->audio.inter_ring_volume == 0 && ringplay_ing_check())//wxj 音量为0，关闭铃声
		{
			ringplay_play_stop();
		}
		intercom_call_volome_mic_slider_event(slider, LV_EVENT_VALUE_CHANGED);
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(home));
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



static void LAYOUT_ENTER_FUNC(intercom_out)
{
	LOG_WHITE("enter\n");
	ringplay_touchsound_mute_set(true);//wxj 关闭按键音，防止按键音打断内线铃声
	standby_timer_close();
	intercom_head_cont_crate(INTERCOM_OBJ_ID_HEAD_CONT, lang_str_get(LAYOUT_INTERCOM_LANGUAGE_ID_CALLING));
	intercom_out_timeout_label_create(INTERCOM_OBJ_ID_TIMEOUT_LABEL, 30);

	intercom_center_icon_create(false);
	intercom_call_id_label_create(INTERCOM_OBJ_ID_CALLID_LABEL);
	intercom_call_id_label_display(INTERCOM_OBJ_ID_CALLID_LABEL);

	lv_obj_t* slider = intercom_call_volome_btn_create();
	lv_obj_set_id(slider, LAYOUT_INTERCOM_OUT_SLIDER_ID);

	intercom_out_hang_up_btn_create();

	if ((user_data_get()->audio.ring_mute == false) && (user_data_get()->audio.inter_ring_volume != 0) && user_data_get()->home_mode != 2)
	{
		ring_output_gpio_ctrl_volume(user_data_get()->audio.inter_ring_volume);
		ringplay_play_form_index(user_data_get()->audio.inter_tone, 100, ringplay_intercom_start_default_func, ringplay_intercom_finish_default_func, true, user_data_get()->audio.inter_ring_volume);
	}

	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info img2 = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info img3 = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info img4 = rom_bin_info_get(ROM_UI_INTERCOM_HANG_DOWN_PNG);
	static rom_bin_info img5 = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&img1, &img2, &img3, &img4, &img5);
	

	layout_button_callback_register(layout_intercom_out_button_cb);
}

static void LAYOUT_QUIT_FUNC(intercom_out)
{
	LOG_WHITE("quit\n");
	standby_timer_restart(true);
	ringplay_play_stop();
	const layout *p = cur_layout_get();
	if ((intercom_mastar_id_get() == OWNID) && (p != pLAYOUT(intercom_talk)) && (p != pLAYOUT(monitor)) )
	{
		usleep(200 * 1000);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
	}

	layout_button_callback_register(NULL);
	ringplay_touchsound_mute_set(user_data_get()->audio.key_sound ? false : true);//wxj 打开按键音
}
CREATE_LAYOUT(intercom_out);