#include "layout_define.h"
#include "layout_intercom_in_out_talk.h"



/***
**   日期:2022-05-31 14:06:44
**   作者: leo.liu
**   函数作用：判断mask是否发生变化
**   参数说明:
***/
static void intercom_talk_id_label_task(lv_task_t *task_t)
{
	unsigned int *mask = (unsigned int *)task_t->user_data;
	if ((*mask) != layout_intercom_call_mask_get())
	{
		*mask = layout_intercom_call_mask_get();
		intercom_call_id_label_display(INTERCOM_OBJ_ID_CALLID_LABEL);
	}
}
/***
** 日期: 2022-04-28 09:53
** 作者: leo.liu
** 函数作用：监控被按下执行的回调函数
** 返回参数说明：
***/
void layout_intercom_talk_click_down_func(lv_obj_t *obj)
{
	//***** 控制声音流向 *****/
	touch_sound_play(NULL, NULL);
}

static void intercom_talk_handup_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(home));
}

/*************************************************************************
 * @brief  通话界面的挂断按钮
 * @date   2022-09-28 09:55
 * @author xiaoele
 **************************************************************************/
static void intercom_talk_hang_up_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(intercom_talk_handup_up);
	static rom_bin_info img_handup = rom_bin_info_get(ROM_UI_INTERCOM_PHONE_0_DEGREE_PNG);

	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, INTERCOM_TALK_OBJ_ID_HANDUP_BTN);
	lv_obj_set_size(obj, 100, 100);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -43);
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(obj)/2);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_handup);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xCD5A5A));
	obj_click_event_listen(obj, &click_data);
	lv_obj_set_hidden(obj, true);
}

/*************************************************************************
 * @brief  通话 超时任务
 * @date   2022-10-12 09:41
 * @author xiaoele
 **************************************************************************/
static void intercom_talk_timeout_task(lv_task_t *task_t)
{
	lv_obj_t *label = (lv_obj_t *)task_t->user_data;
	int timeout = *((int *)label->user_data);
	if (timeout == 0)
	{
		LOG_WHITE("通话 超时\n");
		goto_layout(pLAYOUT(home));
	}
	else
	{
		timeout--;
		*((int *)label->user_data) = timeout;
		lv_label_set_text_fmt(label, "%02d:%02d", timeout / 60, timeout % 60);
	}
}

/*************************************************************************
 * @brief  通话倒计时
 * @date   2022-10-12 09:41
 * @author xiaoele
 **************************************************************************/
static void intercom_talk_timeout_label_create(int obj_id, int t)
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
	lv_layout_task_create(intercom_talk_timeout_task, 1000, LV_TASK_PRIO_MID, label);
}


#define LAYOUT_INTERCOM_TALK_SLIDER_ID  0x01
extern void intercom_call_volome_mic_slider_event(lv_obj_t *obj, lv_event_t event);
static void layout_intercom_talk_button_cb(unsigned int key)
{
	lv_obj_t* obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t* obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t* obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t* obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t* obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);
	lv_obj_t* accept = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_IN_OBJ_ID_ACCEPT_BTN);
	lv_obj_t* hand_down = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_IN_OBJ_ID_HANDUP_BTN);
	lv_obj_t* slider = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), 5), LAYOUT_INTERCOM_TALK_SLIDER_ID);
	
	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if(user_data_get()->audio.inter_talk_volume < 4)//wxj
			user_data_get()->audio.inter_talk_volume++;
		intercom_call_volome_mic_slider_event(slider, LV_EVENT_VALUE_CHANGED);
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if(user_data_get()->audio.inter_talk_volume > 0)//wxj
			user_data_get()->audio.inter_talk_volume--;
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


static void LAYOUT_ENTER_FUNC(intercom_talk)
{
	
	standby_timer_close();
	intercom_head_cont_crate(INTERCOM_OBJ_ID_HEAD_CONT, lang_str_get(LAYOUT_INTERCOM_LANGUAGE_ID_TALKING));
	intercom_talk_timeout_label_create(INTERCOM_OBJ_ID_TIMEOUT_LABEL, 60);

	intercom_center_icon_create(true);
	intercom_call_id_label_create(INTERCOM_OBJ_ID_CALLID_LABEL);
	intercom_call_id_label_display(INTERCOM_OBJ_ID_CALLID_LABEL);

	lv_obj_t* slider = intercom_call_mic_btn_create();
	lv_obj_set_id(slider, LAYOUT_INTERCOM_TALK_SLIDER_ID);
	intercom_talk_hang_up_btn_create();


	static unsigned int mask = 0;
	mask = layout_intercom_call_mask_get();
	lv_layout_task_create(intercom_talk_id_label_task, 1000, LV_TASK_PRIO_MID, &mask);

	ringplay_play_stop();
	lv_obj_click_down_callback_register(layout_intercom_talk_click_down_func);
	door_audio_talk(AUDIO_CH_INTER);

	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info img2 = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info img3 = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info img4 = rom_bin_info_get(ROM_UI_INTERCOM_HANG_DOWN_PNG);
	static rom_bin_info img5 = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&img1, &img2, &img3, &img4, &img5);
	

	layout_button_callback_register(layout_intercom_talk_button_cb);
}
static void LAYOUT_QUIT_FUNC(intercom_talk)
{
	
	standby_timer_restart(true);
	lv_obj_click_down_callback_register(layout_obj_click_down_func);
	layout_button_callback_register(NULL);
	door_audio_talk(AUDIO_CH_CLOSE);
	if(cur_layout_get() != pLAYOUT(monitor))
	{
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
		ak_sleep_ms(100);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);//wxj 这里有概率丢包，多发一次
	}
}
CREATE_LAYOUT(intercom_talk);