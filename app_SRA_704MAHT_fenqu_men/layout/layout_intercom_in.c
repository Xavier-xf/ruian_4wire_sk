#include "layout_define.h"
#include "layout_intercom_in_out_talk.h"

#define LAYOUT_INTERCOM_IN_SLIDER_ID  0x01
static void intercom_in_talk_up(lv_obj_t *obj)
{
	LOG_WHITE("click 接听\n");
	intercom_cmd_send(CODE_ALL_ID, CMD_INTERPHONE_ANSWER);
	ak_sleep_ms(100);
	intercom_cmd_send(CODE_ALL_ID, CMD_INTERPHONE_ANSWER);//wxj 这里有概率丢包，多发一次
	goto_layout(pLAYOUT(intercom_talk));
}
static void intercom_in_handup_up(lv_obj_t *obj)
{
	LOG_WHITE("click 挂断\n");
	goto_layout(pLAYOUT(home));
}

static void intercom_in_hang_up_btn_create()
{
	static obj_click_data click_data = obj_click_data_up_create(intercom_in_handup_up);
	static rom_bin_info img_handup = rom_bin_info_get(ROM_UI_INTERCOM_PHONE_0_DEGREE_PNG);

	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, INTERCOM_IN_OBJ_ID_HANDUP_BTN);
	lv_obj_set_size(obj, 100, 100);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_BOTTOM_MID, -100, -43);
	lv_obj_set_hidden(obj, true);
	
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(obj)/2);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_handup);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xCD5A5A));
	obj_click_event_listen(obj, &click_data);
}

static void intercom_in_accept_btn_create()
{
	static obj_click_data click_data = obj_click_data_up_create(intercom_in_talk_up);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_INTERCOM_PHONE_45_DEGREE_PNG);
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, INTERCOM_IN_OBJ_ID_ACCEPT_BTN);
	lv_obj_set_size(obj, 100, 100);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_BOTTOM_MID, 100, -43);
	lv_obj_set_hidden(obj, true);
	
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(obj)/2);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x369D12));
	obj_click_event_listen(obj, &click_data);
}

/*************************************************************************
 * @brief  带接听界面 超时任务
 * @date   2022-10-12 09:38
 * @author xiaoele
 **************************************************************************/
static void intercom_in_timeout_task(lv_task_t *task_t)
{
	lv_obj_t *label = (lv_obj_t *)task_t->user_data;
	int timeout = *((int *)label->user_data);
	if (timeout == 0)
	{
		LOG_WHITE("呼入 超时 \n");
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
 * @brief  带接听界面 倒计时
 * @date   2022-10-12 09:37
 * @author xiaoele
 **************************************************************************/
static void intercom_in_timeout_label_create(int obj_id, int t)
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
	lv_layout_task_create(intercom_in_timeout_task, 1000, LV_TASK_PRIO_MID, label);
}


static int intercom_in_get_call_num(void)
{
	switch (layout_intercom_call_mask_get())
	{
	case 0x01:
		return 1;
		break;
	
	case 0x02:
		return 2;
		break;
	
	case 0x04:
		return 3;
		break;
	
	case 0x08:
		return 4;
		break;
	
	default:
		return -1;
		break;
	}

}

extern void intercom_call_volome_mic_slider_event(lv_obj_t *obj, lv_event_t event);
static void layout_intercom_in_button_cb(unsigned int key)
{
	lv_obj_t* obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t* obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t* obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t* obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t* obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);
	lv_obj_t* accept = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_IN_OBJ_ID_ACCEPT_BTN);
	lv_obj_t* hand_down = lv_obj_get_child_form_id(lv_scr_act(), INTERCOM_IN_OBJ_ID_HANDUP_BTN);
	lv_obj_t* slider = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), 6), LAYOUT_INTERCOM_IN_SLIDER_ID);
	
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
		intercom_in_talk_up(accept);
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
		intercom_in_handup_up(hand_down);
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

static void LAYOUT_ENTER_FUNC(intercom_in)
{
	LOG_WHITE("enter \n");
	ringplay_touchsound_mute_set(true);//wxj 关闭按键音，防止按键音打断内线铃声
	standby_timer_close();
	intercom_head_cont_crate(INTERCOM_OBJ_ID_HEAD_CONT, lang_str_get(LAYOUT_INTERCOM_LANGUAGE_ID_CALLING));
	intercom_in_timeout_label_create(INTERCOM_OBJ_ID_TIMEOUT_LABEL, 30);
	
	intercom_center_icon_create(false);

	intercom_call_id_label_create(INTERCOM_OBJ_ID_CALLID_LABEL);
	intercom_call_id_label_display(INTERCOM_OBJ_ID_CALLID_LABEL);

	lv_obj_t* slider = intercom_call_volome_btn_create();
	lv_obj_set_id(slider, LAYOUT_INTERCOM_IN_SLIDER_ID);
	
	intercom_in_hang_up_btn_create();
	intercom_in_accept_btn_create();

	
	door_audio_talk(AUDIO_CH_CLOSE);
	if ((user_data_get()->audio.ring_mute == false) && (user_data_get()->audio.inter_ring_volume != 0) && user_data_get()->home_mode != 2)
	{
		ring_output_gpio_ctrl_volume(user_data_get()->audio.inter_ring_volume);
		ringplay_play_form_index(user_data_get()->audio.inter_tone, 100, ringplay_intercom_start_default_func, ringplay_intercom_finish_default_func, true, user_data_get()->audio.inter_ring_volume);
	}

	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info img2 = rom_bin_info_get(ROM_UI_INTERCOM_CALL_PNG);
	static rom_bin_info img3 = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info img4 = rom_bin_info_get(ROM_UI_INTERCOM_HANG_DOWN_PNG);
	static rom_bin_info img5 = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&img1, &img2, &img3, &img4, &img5);
	

	layout_button_callback_register(layout_intercom_in_button_cb);
}

static void LAYOUT_QUIT_FUNC(intercom_in)
{
	LOG_WHITE("quit\n");
	standby_timer_restart(true);
	ringplay_play_stop();
	const layout *p = cur_layout_get();
	if (p != pLAYOUT(intercom_talk) && (p != pLAYOUT(monitor)))
	{	
		LOG_WHITE(" 发送挂断指令  \n");
		usleep(200 * 1000);
		intercom_cmd_send(intercom_in_get_call_num(), CMD_INTERPHONE_QUIT);
	}
	layout_button_callback_register(NULL);
	ringplay_touchsound_mute_set(user_data_get()->audio.key_sound ? false : true);//wxj 打开按键音
}

CREATE_LAYOUT(intercom_in);