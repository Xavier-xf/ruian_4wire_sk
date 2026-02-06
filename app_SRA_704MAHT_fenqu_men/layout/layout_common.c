#include "layout_define.h"
#include "ringplay.h"
#include "layout_home.h"
extern lv_task_t *lv_task_create(lv_task_cb_t task_xcb, uint32_t period, lv_task_prio_t prio, void *user_data);
static lv_task_t *tuya_preview_busy_task = NULL;
/***
**   日期:2022-06-27 14:34:04
**   作者: leo.liu
**   函数作用：播放按键音
**   参数说明:
***/
void ringplay_keysound_start_default_func(int index)
{
	ring_output_gpio_ctrl_volume(3);
}
/***
** 日期: 2022-05-20 17:30
** 作者: leo.liu
** 函数作用：铃声结束的默认处理
** 返回参数说明：
***/
void ringplay_keysound_finish_default_func(int index)
{
	/***** 关闭功放 *****/
	power_amplifier_enable(false);
}

/***
** 日期: 2022-04-28 09:53
** 作者: leo.liu
** 函数作用：控件被按下执行的回调函数
** 返回参数说明：
***/
void layout_obj_click_down_func(lv_obj_t *obj)
{
	//***** 播放按键音 *****/

	touch_sound_play(ringplay_keysound_start_default_func, ringplay_keysound_finish_default_func);

}

/***
** 日期: 2022-05-21 08:12
** 作者: leo.liu
** 函数作用：门口机铃声开始
** 返回参数说明：
***/
void ringplay_doorcall_start_default_func(int index)
{
	/******************************* <修改内容> *******************************
	 * 1. @brief  仅在主机的monitor界面打开铃声传输到室外功能
	 *    @date   2022-10-26 14:00
	 *    @author xiaoele
	 ***************************************************************************/
	if(cur_layout_get() == pLAYOUT(monitor) && OWNID == 1)
	{
		MON_CH ch = monitor_channel_get();
		call_ring_to_outdoor_ctrl(ch == MON_CH_DOOR1 ? AUDIO_CH_DOOR1 : AUDIO_CH_DOOR2, true);
	}

	ring_output_gpio_ctrl_volume(user_data_get()->audio.door_ring_volume);

	if ((user_data_get()->audio.ring_mute == true) || (user_data_get()->audio.door_ring_volume == 0))
	{
		power_amplifier_enable(false);
	}
}


/***
** 日期: 2022-05-21 08:12
** 作者: leo.liu
** 函数作用：门口机铃声结束
** 返回参数说明：
***/
void ringplay_doorcall_finish_default_func(int index)
{
	power_amplifier_enable(false);
	if (video_record_status_get() == false)//hlf
	{
		call_ring_to_outdoor_ctrl(AUDIO_CH_CLOSE, false);
	}
}

/***
** 日期: 2022-05-21 08:12
** 作者: leo.liu
** 函数作用：intercom铃声开始
** 返回参数说明：
***/
void ringplay_intercom_start_default_func(int index)
{
	ring_output_gpio_ctrl_volume(user_data_get()->audio.inter_ring_volume);
}
/***
** 日期: 2022-05-21 08:12
** 作者: leo.liu
** 函数作用：inter铃声结束
** 返回参数说明：
***/
void ringplay_intercom_finish_default_func(int index)
{
	/***** 开启功放 *****/
	power_amplifier_enable(false);
}

static lv_task_t *door_call_ring_play_task = NULL;
lv_task_t * door_call_ring_play_task_handle_get(void)
{
	return door_call_ring_play_task;
}



static void door_call_default_ring_time_stop(lv_task_t *task)
{
	if (ringplay_ing_check() == true)
	{
		ringplay_play_stop();
	}

	lv_task_del(task);
	door_call_ring_play_task = NULL;
}

static bool call_flag = false;
bool call_flag_get()
{
	return call_flag;
}
void call_flag_set(bool flag)
{
	call_flag = flag;
}
/***
** 日期: 2022-05-12 10:27
** 作者: leo.liu
** 函数作用：door1 call 默认处理函数
** 返回参数说明：
***/
void layout_door1_call_default(void)
{
	LOG_RED("室内机call机\n");
	if(cur_layout_get() == pLAYOUT(tuya))
	{
		LOG_BLUE("door 1 call while in tuya \n");
		return ;
	}
	
	open_reach_door1_power();//hlf:24/10/30
	MON_ENTER_FLG flg = monitor_enter_mask_get();
	MON_CH ch = monitor_channel_get();
	// monitor_valid_channel_set(MON_CH_DOOR1, true);
	if ((flg == MON_ENTER_TALK) || ((ch == MON_CH_DOOR1) && (flg == MON_ENTER_CALL)))
	{
		LOG_WHITE("this way \n");
		if (ch != MON_CH_DOOR1)
		{
			monitor_channel_set(MON_CH_DOOR1);
			monitor_open(false, 0x02);
		}

		if (OWNID == 1)
		{
			intercom_cmd_send(CODE_ALL_ID, CMD_INDOOR1_CALL);
		}
	}
	else
	{
		LOG_WHITE("this way \n");
		MON_CH old_ch = monitor_channel_get();
		monitor_channel_set(MON_CH_DOOR1);
		if (tuya_api_app_preview_check() == false)		/* tuya 没有在预览 */
		{
			monitor_enter_mask_set(MON_ENTER_CALL);
			if (cur_layout_get() == pLAYOUT(alarm))
			{
				alarm_trigger_call_set(true);
			}

			goto_layout(pLAYOUT(monitor));
			if (OWNID == 1)
			{
				intercom_cmd_send(CODE_ALL_ID, CMD_DOOR1_CALL);
			}
		}
		else if ((is_monior_enable() == false) || (old_ch != MON_CH_DOOR1))
		{	
			/* tuya 在预览  打开monitor */
			monitor_open(false, 0x01);
		}
		
		if(tuya_api_app_talk_check())
		{
			LOG_WHITE("return \n");
			return;
		}


		if (alarm_trigger_call_get() == true)
		{
			ringplay_play_form_index(ALARM_MP3, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, 1);

		}
		else
		{
			/* 休眠 */
			if (user_data_get()->home_mode == 2)
			{
				LOG_BLUE("sleep mode \n");
				return;
			}

			/* 留言 */
			if (user_data_get()->home_mode == 1)
			{
				LOG_BLUE("leave mode \n");

				switch (language_id_get())
				{
				case LANGUAGE_ID_CHINESE:
					ringplay_play_form_index(LV_MSG_CH_PCM, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, user_data_get()->audio.door_ring_volume);
					break;
				// case LANGUAGE_ID_ENGLISH:
				// case LANGUAGE_ID_KOREAN:
				// case LANGUAGE_ID_RUSSIA:
				// case LANGUAGE_ID_SPAIN:
				// case LANGUAGE_ID_TURKEY:
				// case LANGUAGE_ID_POLAND:
				// case LANGUAGE_ID_JIEKE:
				// case LANGUAGE_ID_ARABIC:

				case LANGUAGE_ID_ENGLISH:
				case LANGUAGE_ID_KOREAN:
				case LANGUAGE_ID_RUSSIA:
				case LANGUAGE_ID_SPAIN:
				case LANGUAGE_ID_POLAND:
				case LANGUAGE_ID_ARABIC:
				case LANGUAGE_ID_DEYU:
				case LANGUAGE_ID_XIBOLAI:
				case LANGUAGE_ID_PUTAOYA:
				case LANGUAGE_ID_WUKELAN:
					ringplay_play_form_index(LV_MSG_EN_PCM, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, user_data_get()->audio.door_ring_volume);
					break;
				case LANGUAGE_ID_FAYU:
					ringplay_play_form_index(RING8_MP3, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, user_data_get()->audio.door_ring_volume);
					break;

				case LANGUAGE_ID_YIDALI:
					ringplay_play_form_index(RING7_MP3, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, user_data_get()->audio.door_ring_volume);
					break;				
				default:
					break;
				}
			}

			/* 在家 */
			if (user_data_get()->home_mode == 0)
			{
				LOG_BLUE("at home mode \n");
				ringplay_play_form_index(user_data_get()->audio.door1_tone, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, true, user_data_get()->audio.door_ring_volume);

				if(door_call_ring_play_task != NULL)
				{
					LOG_CYAN("task reset\n");
					lv_task_del(door_call_ring_play_task);
					door_call_ring_play_task = NULL;

				}
				door_call_ring_play_task = lv_task_create(door_call_default_ring_time_stop, user_data_get()->audio.ring_time*1000, LV_TASK_PRIO_MID, NULL);
				// lv_task_reset();  /* FIXME 任务冲突， 需在下次开启时， 将时间重置 */
			}
			
		}
	}
	call_flag = true;
}

/***
** 日期: 2022-05-12 10:27
** 作者: leo.liu
** 函数作用：door2 call 默认处理函数
** 返回参数说明：通道设置必须放在goto后面，
***/
void layout_door2_call_default(void)
{
	if(cur_layout_get() == pLAYOUT(tuya))
	{
		LOG_BLUE("door 1 call while in tuya \n");
		return ;
	}

	open_reach_door2_power();//hlf:24/10/30
	MON_ENTER_FLG flg = monitor_enter_mask_get();
	MON_CH ch = monitor_channel_get();
	// monitor_valid_channel_set(MON_CH_DOOR2, true);
	if ((flg == MON_ENTER_TALK) || ((ch == MON_CH_DOOR2) && (flg == MON_ENTER_CALL)))
	{

		if (ch != MON_CH_DOOR2)
		{
			monitor_channel_set(MON_CH_DOOR2);
			monitor_open(false, 0x02);
		}
		if (OWNID == 1)
		{
			intercom_cmd_send(CODE_ALL_ID, CMD_INDOOR2_CALL);
		}
	}
	else
	{
		MON_CH old_ch = monitor_channel_get();
		monitor_channel_set(MON_CH_DOOR2);
		if (tuya_api_app_preview_check() == false)
		{
			monitor_enter_mask_set(MON_ENTER_CALL);
			if (cur_layout_get() == pLAYOUT(alarm))
			{
				alarm_trigger_call_set(true);
			}

			goto_layout(pLAYOUT(monitor));
			if (OWNID == 1)
			{
				intercom_cmd_send(CODE_ALL_ID, CMD_DOOR2_CALL);
			}
		}
		else if ((is_monior_enable() == false) || (old_ch != MON_CH_DOOR2))
		{
			monitor_open(false, 0x01);
		}

		if(tuya_api_app_talk_check())
		{
			LOG_WHITE("return \n");
			return;
		}

		if (alarm_trigger_call_get() == true)
		{
			ringplay_play_form_index(ALARM_MP3, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, 1);
		}
		else
		{
			if (user_data_get()->home_mode == 2)
			{
				LOG_BLUE("sleep mode \n");
				return;
			}

			if (user_data_get()->home_mode == 1)
			{
				LOG_BLUE("leave mode \n");

				switch (language_id_get())
				{
				case LANGUAGE_ID_CHINESE:
					ringplay_play_form_index(LV_MSG_CH_PCM, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, 1);
					break;
				// case LANGUAGE_ID_ENGLISH:
				// case LANGUAGE_ID_KOREAN:
				// case LANGUAGE_ID_RUSSIA:
				// case LANGUAGE_ID_SPAIN:
				// case LANGUAGE_ID_TURKEY:
				// case LANGUAGE_ID_POLAND:
				// case LANGUAGE_ID_JIEKE:
				// case LANGUAGE_ID_ARABIC:
				case LANGUAGE_ID_ENGLISH:
				case LANGUAGE_ID_KOREAN:
				case LANGUAGE_ID_RUSSIA:
				case LANGUAGE_ID_SPAIN:
				case LANGUAGE_ID_POLAND:
				case LANGUAGE_ID_ARABIC:
				case LANGUAGE_ID_FAYU:
				case LANGUAGE_ID_DEYU:
				case LANGUAGE_ID_YIDALI:
				case LANGUAGE_ID_XIBOLAI:
				case LANGUAGE_ID_PUTAOYA:
				case LANGUAGE_ID_WUKELAN:
					ringplay_play_form_index(LV_MSG_EN_PCM, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, 1);
					break;
				
				default:
					break;
				}
				
			}

			if (user_data_get()->home_mode == 0)
			{
				LOG_BLUE("at home mode \n");
				ringplay_play_form_index(user_data_get()->audio.door2_tone, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, true, user_data_get()->audio.door_ring_volume);

				if(door_call_ring_play_task != NULL)
				{
					LOG_CYAN("task reset\n");
					lv_task_del(door_call_ring_play_task);
					door_call_ring_play_task = NULL;

				}
				door_call_ring_play_task = lv_task_create(door_call_default_ring_time_stop, user_data_get()->audio.ring_time*1000, LV_TASK_PRIO_MID, NULL);
			}


			
		}
	}
	call_flag = true;
}
/***
**   日期:2022-05-28 08:11:18
**   作者: leo.liu
**   函数作用：警报触发默认处理
**   参数说明:
***/
void layout_alarm1_trigger_default(void)
{
	alarm_trigger_call_set(false);
	LOG_WHITE("user data set alarm 1 trigger to true and save \n");
	user_data_get()->alarm.alarm_1_trigger = true;
	user_data_save();
	goto_layout(pLAYOUT(alarm));
	
	if (OWNID == 1)
	{
		intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_SENSOR1);
	}
}
/***
**   日期:2022-05-28 08:12:01
**   作者: leo.liu
**   函数作用：警报触发默认处理
**   参数说明:
***/
void layout_alarm2_trigger_default(void)
{
	alarm_trigger_call_set(false);
	user_data_get()->alarm.alarm_2_trigger = true;
	user_data_save();
	goto_layout(pLAYOUT(alarm));
	if (OWNID == 1)
	{
		intercom_cmd_send(CODE_ALL_ID, CMD_ALARM_SENSOR2);
	}
}

static MON_ENTER_FLG layout_monitor_enter_flag = MON_ENTER_MANUAL_DOOR;
/***
** 日期: 2022-05-13 11:05
** 作者: leo.liu
** 函数作用：设置进入监控的标志位
** 返回参数说明：
***/
void monitor_enter_mask_set(MON_ENTER_FLG flg)
{
	layout_monitor_enter_flag = flg;
}

/***
** 日期: 2022-05-13 11:05
** 作者: leo.liu
** 函数作用：获取进入监控的标志位
** 返回参数说明：
***/
MON_ENTER_FLG monitor_enter_mask_get(void)
{
	return layout_monitor_enter_flag;
}

/***
** 日期: 2022-05-17 08:13
** 作者: leo.liu
** 函数作用：获取当前通道的亮度值
** 返回参数说明：
***/
int monitor_display_brightness_vol_get(void)
{
	MON_CH channel = monitor_channel_get();
	if (channel == MON_CH_DOOR1)
	{
		return user_data_get()->display.door1.bright;
	}
	else if (channel == MON_CH_DOOR2)
	{
		return user_data_get()->display.door2.bright;
	}
	else if (channel == MON_CH_CCTV1)
	{
		return user_data_get()->display.cctv1.bright;
	}
	else
	{
		return user_data_get()->display.cctv2.bright;
	}
}

/***
** 日期: 2022-05-17 08:15
** 作者: leo.liu
** 函数作用：设置亮度值
** 返回参数说明：
***/
void monitor_display_brightness_vol_set(int vol)
{
	MON_CH channel = monitor_channel_get();
	if (channel == MON_CH_DOOR1)
	{
		user_data_get()->display.door1.bright = vol;
	}
	else if (channel == MON_CH_DOOR2)
	{
		user_data_get()->display.door2.bright = vol;
	}
	else if (channel == MON_CH_CCTV1)
	{
		user_data_get()->display.cctv1.bright = vol;
	}
	else
	{
		user_data_get()->display.cctv2.bright = vol;
	}
	user_data_save();
}

/***
** 日期: 2022-05-17 08:13
** 作者: leo.liu
** 函数作用：获取当前通道的亮度值
** 返回参数说明：
***/
int monitor_display_cont_vol_get(void)
{
	MON_CH channel = monitor_channel_get();
	if (channel == MON_CH_DOOR1)
	{
		LOG_WHITE("door1 cont %d \n", user_data_get()->display.door1.cont);
		return user_data_get()->display.door1.cont;
	}
	else if (channel == MON_CH_DOOR2)
	{
		LOG_WHITE("door2 cont %d \n", user_data_get()->display.door2.cont);
		return user_data_get()->display.door2.cont;
	}
	else if (channel == MON_CH_CCTV1)
	{
		LOG_WHITE("cctv1 cont %d \n", user_data_get()->display.cctv1.cont);
		return user_data_get()->display.cctv1.cont;
	}
	else
	{
		LOG_WHITE("cctv2 cont %d \n", user_data_get()->display.cctv2.cont);
		return user_data_get()->display.cctv2.cont;
	}
}

/***
** 日期: 2022-05-17 08:15
** 作者: leo.liu
** 函数作用：设置亮度值
** 返回参数说明：
***/
void monitor_display_cont_vol_set(int vol)
{
	MON_CH channel = monitor_channel_get();
	if (channel == MON_CH_DOOR1)
	{
		user_data_get()->display.door1.cont = vol;
	}
	else if (channel == MON_CH_DOOR2)
	{
		user_data_get()->display.door2.cont = vol;
	}
	else if (channel == MON_CH_CCTV1)
	{
		user_data_get()->display.cctv1.cont = vol;
	}
	else
	{
		user_data_get()->display.cctv2.cont = vol;
	}
	user_data_save();
}

/***
** 日期: 2022-05-17 08:13
** 作者: leo.liu
** 函数作用：获取当前通道的色度值
** 返回参数说明：
***/
int monitor_display_color_vol_get(void)
{
	MON_CH channel = monitor_channel_get();
	if (channel == MON_CH_DOOR1)
	{
		return user_data_get()->display.door1.color;
	}
	else if (channel == MON_CH_DOOR2)
	{
		return user_data_get()->display.door2.color;
	}
	else if (channel == MON_CH_CCTV1)
	{
		return user_data_get()->display.cctv1.color;
	}
	else
	{
		return user_data_get()->display.cctv2.color;
	}
}

/***
** 日期: 2022-05-17 08:15
** 作者: leo.liu
** 函数作用：设置亮度值
** 返回参数说明：
***/
void monitor_display_color_vol_set(int vol)
{
	MON_CH channel = monitor_channel_get();
	if (channel == MON_CH_DOOR1)
	{
		user_data_get()->display.door1.color = vol;
	}
	else if (channel == MON_CH_DOOR2)
	{
		user_data_get()->display.door2.color = vol;
	}
	else if (channel == MON_CH_CCTV1)
	{
		user_data_get()->display.cctv1.color = vol;
	}
	else
	{
		user_data_get()->display.cctv2.color = vol;
	}
	user_data_save();
}

/************************************************************** tuya处理  **************************************************************/
/***
**   日期:2022-06-07 16:36:51
**   作者: leo.liu
**   函数作用：tuya通话状态
**   参数说明:
***/
static bool is_tuya_app_talk = false;
/***
**   日期:2022-06-09 17:52:36
**   作者: leo.liu
**   函数作用：涂鸦监控中
**   参数说明:
***/
static bool is_tuya_app_preview = false;




static void tuya_preview_busy_task_func(lv_task_t *task)
{
	intercom_busy_ack_mask_set(0x00);
	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY_NORMAL);
}
/***
**   日期:2022-06-08 08:07:57
**   作者: leo.liu
**   函数作用：tuya默认进入的检控
**   参数说明:
***/
static MON_CH tuya_monitor_channel = MON_CH_DOOR1;

extern void tuya_audio_input_config(void);
extern void default_audio_input_config(void);

/***
**   日期:2022-06-07 15:43:30
**   作者: leo.liu
**   函数作用：tuya查看视频
**   参数说明:
***/
static bool tuya_event_cmd_video_start(void)
{
	LOG_BLUE("############  tuya video pview start @1############### \n");
	
	intercom_cmd_send(CODE_ALL_ID, CMD_INDOOR_CALL_ANSWER);
	if(monitor_channel_get() == MON_CH_NONE)
	{
		monitor_channel_set(MON_CH_DOOR1);
	}
	
	if (cur_layout_get() != pLAYOUT(tuya))
	{
		// if (cur_layout_get() == pLAYOUT(monitor))
		{
			tuya_monitor_channel = monitor_channel_get();
		}
		goto_layout(pLAYOUT(tuya));
	}

	// if (monitor_valid_channel_check(tuya_monitor_channel) == true)
	// {
	// 	monitor_channel_set(tuya_monitor_channel);
	// }
	// else if (monitor_valid_channel_check(MON_CH_DOOR1) == true)
	// {
	// 	monitor_channel_set(MON_CH_DOOR1);
	// }
	// else if (monitor_valid_channel_check(MON_CH_DOOR2) == true)
	// {
	// 	monitor_channel_set(MON_CH_DOOR2);
	// }
	// else if (monitor_valid_channel_check(MON_CH_CCTV1) == true)
	// {
	// 	monitor_channel_set(MON_CH_CCTV1);
	// }
	// else if (monitor_valid_channel_check(MON_CH_CCTV2) == true)
	// {
	// 	monitor_channel_set(MON_CH_CCTV2);
	// }
	
	
	

	standby_timer_close();
	

	/*****  发送设备忙信号 *****/
	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
	intercom_cmd_send(CODE_ALL_ID, CMD_INDOOR_CALL_ANSWER);
	intercom_data_busy_enbale(true);


	/*****  开启视频并编码 *****/
	monitor_open(false, 0x01);
	h264_encode_capture_enable(true);
	h264_encode_open(0x02);
	h264_encode_skip_frame(5);
	is_tuya_app_preview = true;
	LOG_BLUE("############  tuya video pview start @2############### \n");

	tuya_preview_busy_task = lv_layout_task_create(tuya_preview_busy_task_func, 30000, LV_TASK_PRIO_MID, NULL);
	tuya_preview_busy_task->clean_lock = false;

	return true;
}

/***
**   日期:2022-06-07 16:21:27
**   作者: leo.liu
**   函数作用：app退出查看监控
**   参数说明:
***/
static bool tuya_event_cmd_video_stop(void)
{
	LOG_BLUE("tuya video stop \n");
	if(cur_layout_get() == pLAYOUT(tuya))
	{
		goto_layout(pLAYOUT(home));
	}


	if (is_tuya_app_preview == false)
	{
		return false;
	}

	standby_timer_restart(true);

	monitor_enter_mask_set(MON_ENTER_NONE);
	intercom_data_busy_enbale(false);
	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
	h264_encode_close(0x02);
	monitor_close();

	door_audio_talk(AUDIO_CH_CLOSE);
	tuya_spk_sw_pin_enable(false);
	tuya_mic_sw_pin_enable(false);

	audio_input_close(0x02);
	audio_input_capture_enable(false);
	h264_encode_capture_enable(false);

	is_tuya_app_talk = false;
	is_tuya_app_preview = false;
	lv_task_del(tuya_preview_busy_task);
	return true;
}

/***
**   日期:2022-06-07 16:35:49
**   作者: leo.liu
**   函数作用：app与设备通话处理
**   参数说明:
***/
static bool tuya_event_cmd_audio_start(void)
{
	LOG_BLUE("tuya audio start \n");
	// if (is_tuya_app_talk == true)
	// {
	// 	LOG_WHITE("tuya preview quit \n");
	// 	tuya_api_preview_quit();
	// 	return false;
	// }


	is_tuya_app_talk = true;
	tuya_spk_sw_pin_enable(true);
	tuya_mic_sw_pin_enable(true);

	audio_input_open(0x02);
	audio_input_capture_enable(true);

	MON_CH ch = monitor_channel_get();
	if (ch == MON_CH_DOOR1)
	{
		audio_to_outdoor1_pin_ctrl(true);
		audio_to_outdoor2_pin_ctrl(false);
	}
	else if (ch == MON_CH_DOOR2)
	{
		audio_to_outdoor1_pin_ctrl(false);
		audio_to_outdoor2_pin_ctrl(true);
	}

	extern void il34118_enable_pin_ctrl(bool en);
	il34118_enable_pin_ctrl(true);

	intercom_cmd_send(CODE_ALL_ID, CMD_INDOOR_CALL_ANSWER);
	return true;
}
/***
**   日期:2022-06-18 10:36:39
**   作者: leo.liu
**   函数作用：tuya 预览
**   参数说明:
***/
bool tuya_api_app_preview_check(void)
{
	return is_tuya_app_preview;
}
/***
**   日期:2022-06-08 09:34:33
**   作者: leo.liu
**   函数作用：获取tuya app是否在通话
**   参数说明:
***/
bool tuya_api_app_talk_check(void)
{
	return is_tuya_app_talk;
}

/***
**   日期:2022-06-07 19:37:59
**   作者: leo.liu
**   函数作用：通道切换
**   参数说明:
***/
static bool tuya_event_cmd_ch_channge(int channel)
{
	LOG_BLUE("tuya change channel \n");
	if (monitor_valid_channel_check(channel) == false)
	{
		return false;
	}
	
	/*****  记录上次的通道 *****/
	tuya_monitor_channel = channel;
	if (monitor_channel_get() == channel)
	{
		return layout_monitor_report_vaild_channel();
	}
	h264_encode_skip_frame(50);
	monitor_channel_set(channel);
	monitor_open(false, 0x01);

	return true;
}
/***
**   日期:2022-06-08 08:30:44
**   作者: leo.liu
**   函数作用：开启或关闭移动侦测
**   参数说明:
***/
static bool tuya_event_cmd_motion_enable(int arg)
{
	LOG_BLUE("tuya emable motion \n");
	user_data_get()->motion.enable = (bool)arg;
	user_data_save();
	return true;
}

/***
**   日期:2022-06-08 09:03:59
**   作者: leo.liu
**   函数作用：延时关闭锁
**   参数说明:
***/
static void tuya_door_close_delay_task(lv_task_t *task_t)
{
	LOG_BLUE("TUYA CLOSE DOOR \n");
	monitor_unlcok_close();
	tuya_api_open_door_report(false);
	lv_task_del(task_t);
}
/***
**   日期:2022-06-08 08:53:21
**   作者: leo.liu
**   函数作用：开锁处理
**   参数说明:
***/
static bool tuya_event_cmd_door_open(int arg)
{
	if(arg)
	{
		MON_CH ch = monitor_channel_get();
		LOG_BLUE("TUYA OPEN DOOR %d \n", ch);
		lock_state_ctrl(ch, true);

		uint32_t delay = ch == MON_CH_DOOR1 ? user_data_get()->etc.door_1_open_time * 1000 : user_data_get()->etc.door_2_open_time * 1000;
		extern lv_task_t *lv_task_create(lv_task_cb_t task_xcb, uint32_t period, lv_task_prio_t prio, void *user_data);
		lv_task_create(tuya_door_close_delay_task, delay, LV_TASK_PRIO_MID, NULL);
		
		tuya_api_open_door_report(true);
	}
	else
	{
		LOG_BLUE("TUYA CLOSE DOOR \n");
		monitor_unlcok_close();
		tuya_api_open_door_report(false);
	}

	return true;
}


/*************************************************************************
 * @brief  涂鸦延迟关闭闸门锁
 * @date   2022-12-10 15:30
 * @author xiaoele
 **************************************************************************/
static void tuya_event_cmd_gate_close_delay(lv_task_t *task)
{
	LOG_BLUE("TUYA CLOSE GATE \n");

	gate_unlock_pin_ctrl(false);
	tuya_api_gate_ctrl_report(false);

	lv_task_del(task);
}

/*************************************************************************
 * @brief  涂鸦开闸门锁
 * @date   2022-12-10 15:30
 * @author xiaoele
 **************************************************************************/
static void tuya_event_cmd_gate_open(int arg)
{
	if(arg)
	{
		LOG_BLUE("TUYA OPEN GATE \n");
		
		gate_unlock_pin_ctrl(true);
		
		uint32_t delay = user_data_get()->etc.door_1_open_time * 1000;
		extern lv_task_t *lv_task_create(lv_task_cb_t task_xcb, uint32_t period, lv_task_prio_t prio, void *user_data);
		lv_task_create(tuya_event_cmd_gate_close_delay, delay, LV_TASK_PRIO_MID, NULL);

		tuya_api_gate_ctrl_report(true);

	}
	else
	{
		LOG_BLUE("TUYA CLOSE GATE \n");

		gate_unlock_pin_ctrl(true);
		tuya_api_gate_ctrl_report(false);
	}
}

/*************************************************************************
 * @brief  app切换到居家模式
 * @date   2022-10-08 17:22
 * @author xiaoele
 **************************************************************************/
static bool tuya_event_cmd_at_mode(int arg)
{
	LOG_BLUE("TUYA SWITCH TO AT MODE \n");
	user_data_get()->home_mode = 0;
	user_data_save();
	tuya_api_home_mode_report(user_data_get()->home_mode);

	if(cur_layout_get() == pLAYOUT(home))
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), home_mode_btn_id_get());
		if(obj == NULL)
		{
			LOG_RED("obj is NULL \n");
			return false;
		}
		home_mode_btn_display(obj);
	}

	return true;
}

/*************************************************************************
 * @brief  app切换到离家模式
 * @date   2022-10-08 17:23
 * @author xiaoele
 **************************************************************************/
static bool tuya_event_cmd_leave_mode(int arg)
{
	LOG_BLUE("TUYA SWITCH TO LEAVE MODE \n");
	user_data_get()->home_mode = 1;
	user_data_save();
	tuya_api_home_mode_report(user_data_get()->home_mode);
	
	if(cur_layout_get() == pLAYOUT(home))
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), home_mode_btn_id_get());
		if(obj == NULL)
		{
			LOG_RED("obj is NULL \n");
			return false;
		}
		home_mode_btn_display(obj);
	}
	
	return true;
}


/*************************************************************************
 * @brief  app 切换到睡眠模式
 * @date   2022-10-08 17:22
 * @author xiaoele
 **************************************************************************/
static bool tuya_event_cmd_sleep_mode(int arg)
{
	LOG_BLUE("TUYA SWITCH TO SLEEP MODE \n");
	user_data_get()->home_mode = 2;
	user_data_save();
	tuya_api_home_mode_report(user_data_get()->home_mode);

	if(cur_layout_get() == pLAYOUT(home))
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), home_mode_btn_id_get());
		if(obj == NULL)
		{
			LOG_RED("obj is NULL \n");
			return false;
		}
		home_mode_btn_display(obj);
	}

	return true;
}



/*************************************************************************
 * @brief  更新情景模式
 * @date   2022-10-08 17:22
 * @author xiaoele
 **************************************************************************/
static bool tuya_event_updata_mode(int arg)
{
	LOG_BLUE("TUYA UPDATA MODE \n");
	
	switch (user_data_get()->home_mode)
	{
	case 0:
		tuya_event_cmd_at_mode(true);
		break;
	case 1:
		tuya_event_cmd_leave_mode(true);
		break;
	case 2:
		tuya_event_cmd_sleep_mode(true);
		break;
	
	default:
		break;
	}

	
	return true;
}


/***
**   日期:2022-06-07 15:41:21
**   作者: leo.liu
**   函数作用：涂鸦事件处理
**   参数说明:
***/
bool layout_tuya_event_default(TUYA_CMD cmd, int arg)
{
	switch ((cmd))
	{
	case TUYA_EVENT_CMD_VIDEO_START:
		tuya_event_cmd_video_start();
	case TUYA_EVENT_CMD_AUDIO_START:
		tuya_event_cmd_audio_start();
		break;
	case TUYA_EVENT_CMD_VIDEO_STOP:
		tuya_event_cmd_video_stop();
		break;
	case TUYA_EVENT_CMD_ONLINE:
		layout_monitor_report_vaild_channel();
		break;
	case TUYA_EVENT_CMD_CH_CHANGE:
		tuya_event_cmd_ch_channge(arg);
		break;
	case TUYA_EVENT_CMD_MOTION_ENBALE:
		tuya_event_cmd_motion_enable(arg);
		break;
	case TUYA_EVENT_CMD_UPDATE_MODE:
		tuya_event_updata_mode(arg);
		break;
	case TUYA_EVENT_CMD_AT_MODE:
		tuya_event_cmd_at_mode(arg);
		break;
	case TUYA_EVENT_CMD_LEAVE_MODE:
		tuya_event_cmd_leave_mode(arg);
		break;
	case TUYA_EVENT_CMD_SLEEP_MODE:
		tuya_event_cmd_sleep_mode(arg);
		break;
	
	case TUYA_EVENT_CMD_GATE_OPEN:
		tuya_event_cmd_gate_open(arg);
		break;
	case TUYA_EVENT_CMD_DOOR_OPEN:
		tuya_event_cmd_door_open(arg);
		break;
	default:
		break;
	}
	return true;
}
/***
**   日期:2022-06-07 18:35:56
**   作者: leo.liu
**   函数作用：上传有效通道
**   参数说明:
***/
bool layout_monitor_report_vaild_channel(void)
{
	LOG_BLUE("tuya report valid channel %s, %s, %s, %s\n", lang_str_get(LAN_DOOR1), lang_str_get(LAN_DOOR2), lang_str_get(LAN_CCTV1), lang_str_get(LAN_CCTV2));


	return tuya_api_channel_report(monitor_channel_get(),
								   monitor_valid_channel_check(MON_CH_DOOR1), lang_str_get(LAN_DOOR1),
								   monitor_valid_channel_check(MON_CH_DOOR2), lang_str_get(LAN_DOOR2),
								   monitor_valid_channel_check(MON_CH_CCTV1), lang_str_get(LAN_CCTV1),
								   monitor_valid_channel_check(MON_CH_CCTV2), lang_str_get(LAN_CCTV2));
}


#define TOAST_BG_COLOR (0XB0B0B0)
#define TOAST_TEXT_COLOR (0X0A0A0A)

/*************************************************************************
 * @brief  toast动画结束后执行的函数 删除控件
 * @date   2022-09-03 11:41
 * @author xiaoele
 **************************************************************************/
static void lv_toast_obj_del(lv_anim_t *a)
{
	lv_obj_del(a->var);
}

/*************************************************************************
 * @brief  消息弹窗 0>success 1>warning 2>error 3>notice
 * @date   2022-09-03 10:55
 * @author xiaoele
 * @param  str
 * @param  type
 * @param  repeat  0->不重复， n->重复次数 LV_ANIM_REPEAT_INFINITE->无限循环
 * @param  offset  [0]不偏移 [1]向下偏移 [-1]向上偏移
 **************************************************************************/
void msg_toast(const char *str, short int type, int repeat, int offset)
{
	static rom_bin_info imgarr[] = {rom_bin_info_get(ROM_UI_SMALL_SUCCESS_PNG), rom_bin_info_get(ROM_UI_SMALL_WARNING_PNG), rom_bin_info_get(ROM_UI_SMALL_ERROR_PNG), rom_bin_info_get(ROM_UI_SMALL_NOTICE_PNG)};
	lv_obj_t *toast_cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_t *label = lv_label_create(toast_cont, NULL);
	lv_obj_t *icon = lv_obj_create(toast_cont, NULL);

	lv_obj_set_click(label, false);
	lv_obj_set_click(icon, false);

	lv_obj_set_size(icon, 24, 24);

	lv_label_set_text_fmt(label, "%s", str);
	lv_label_set_long_mode(label, LV_LABEL_LONG_EXPAND);

	lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &imgarr[type]);

	lv_obj_set_style_local_pad_top(toast_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 12);
	lv_obj_set_style_local_pad_left(toast_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 24);
	lv_obj_set_style_local_pad_right(toast_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 24);
	lv_obj_set_style_local_pad_bottom(toast_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 12);

	lv_obj_set_style_local_radius(toast_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 8);
	lv_obj_set_style_local_bg_opa(toast_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(toast_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(TOAST_BG_COLOR));

	lv_obj_set_style_local_text_color(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(TOAST_TEXT_COLOR));
	lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(20));

	lv_obj_set_auto_realign(toast_cont, true);
	lv_obj_set_auto_realign(icon, true);
	lv_obj_set_auto_realign(label, true);



	lv_obj_align(toast_cont, NULL, LV_ALIGN_CENTER, 0, LV_VER_RES_MAX * (0.2 + offset*0.1));
	lv_obj_align(icon, toast_cont, LV_ALIGN_IN_LEFT_MID, 24, 0);
	lv_obj_align(label, icon, LV_ALIGN_OUT_RIGHT_MID, 8, 0);

	lv_cont_set_fit(toast_cont, LV_FIT_TIGHT);

	/* 动画 自动删除 */
	lv_anim_t toast_anim;
	lv_anim_init(&toast_anim);
	lv_anim_set_time(&toast_anim, 300);
	lv_anim_set_delay(&toast_anim, 2000);
	lv_anim_set_var(&toast_anim, toast_cont);
	lv_anim_set_repeat_count(&toast_anim, repeat);
	lv_anim_set_exec_cb(&toast_anim, (lv_anim_exec_xcb_t)lv_obj_set_height);
	lv_anim_set_values(&toast_anim, lv_obj_get_height(toast_cont), 0);
	lv_anim_set_ready_cb(&toast_anim, lv_toast_obj_del);
	lv_anim_start(&toast_anim);
	
}

/*************************************************************************
 * @brief  进入SECURITY 的状态     0-HOME  1-SETTING
 * @date   2022-10-07 10:34
 * @author xiaoele
 **************************************************************************/
int security_enter_flag = 0;


/*************************************************************************
 * @brief  正在加载的弹窗
 * @date   2022-10-17 11:55
 * @author xiaoele
 **************************************************************************/
void loading_message(const char *str, int id)
{
	LOG_WHITE("%s\n", str);
	lv_obj_t *loading_bg = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_size(loading_bg, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	lv_obj_align(loading_bg, NULL, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_style_local_bg_opa(loading_bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_50);
	lv_obj_set_style_local_bg_color(loading_bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));

	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	if(id != 0)
	{
		lv_obj_set_id(cont, id);
	}
	lv_obj_set_size(cont, 400, 300);
	lv_obj_align(cont, NULL, LV_ALIGN_CENTER, 0, 0);

	lv_obj_set_style_local_bg_color(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x404040));
	lv_obj_set_style_local_bg_opa(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_radius(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 8);
	lv_obj_set_style_local_value_str(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, str);
	lv_obj_set_style_local_value_align(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	lv_obj_set_style_local_value_font(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_value_ofs_y(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, 100);

	lv_obj_set_style_local_border_width(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 2);
	lv_obj_set_style_local_border_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x5E5E5E));
	lv_obj_set_style_local_border_side(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_BORDER_SIDE_FULL);

	lv_obj_t *preload = lv_spinner_create(cont, NULL);
	lv_obj_set_size(preload, 120, 120);
	lv_obj_align(preload, NULL, LV_ALIGN_CENTER, 0, 0);

	lv_obj_set_style_local_line_color(preload, LV_SPINNER_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0XDBB878));
	lv_obj_set_style_local_line_color(preload, LV_SPINNER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0XFFFFFF));
	lv_obj_set_style_local_line_width(preload, LV_SPINNER_PART_INDIC, LV_STATE_DEFAULT, 12);
	lv_obj_set_style_local_line_width(preload, LV_SPINNER_PART_BG, LV_STATE_DEFAULT, 12);
}



void layout_button_monitor_default(void)
{
	LOG_BLUE("button monitor down\n");

	if(cur_layout_get() == pLAYOUT(monitor))
	{
		return;
	}

	if (intercom_data_busy_get() == true)
	{
		msg_toast(lang_str_get(DEVICE_IS_BUSY), 1, 0, 0);
		return;
	}

	if (OWNID == 1)
	{		
		monitor_channel_set(MON_CH_DOOR1);
		intercom_mastar_id_set(OWNID);

		LOG_WHITE("monitor btn up and set intercom to busy...\n");
		intercom_data_busy_enbale(true);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
		monitor_enter_mask_set(MON_ENTER_MANUAL_DOOR);
		goto_layout(pLAYOUT(monitor));
	}
	else
	{
		intercom_cmd_send(1, CMD_DOOR_ENTER);
	}
}

//按键提示图片显示hlf
static lv_obj_t* button_obj_display(int x, int w, lv_opa_t opa)
{
	lv_obj_t* obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(obj, w, 70);
	lv_obj_set_pos(obj, x, 530);
	
	const layout *lay = cur_layout_get();
	if(lay == pLAYOUT(playback_video) || lay == pLAYOUT(playback_photo) || lay == pLAYOUT(display2))
	{
		lv_obj_set_style_local_bg_opa(obj, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_40);
		lv_obj_set_style_local_bg_opa(obj, LV_CONT_PART_MAIN, LV_STATE_PRESSED, LV_OPA_10);
		lv_obj_set_style_local_bg_color(obj, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x161616));
		lv_obj_set_style_local_bg_color(obj, LV_CONT_PART_MAIN, LV_STATE_PRESSED, lv_color_hex(0xFFFFFF));
	}
	else
	{
		lv_obj_set_style_local_bg_opa(obj, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
		lv_obj_set_style_local_bg_opa(obj, LV_CONT_PART_MAIN, LV_STATE_PRESSED, LV_OPA_10);
		lv_obj_set_style_local_bg_color(obj, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
		lv_obj_set_style_local_bg_color(obj, LV_CONT_PART_MAIN, LV_STATE_PRESSED, lv_color_hex(0xFFFFFF));
	}

	return obj;
} 

void button_tips_display(rom_bin_info *img1, rom_bin_info *img2, rom_bin_info *img3, rom_bin_info *img4, rom_bin_info *img5)
{
	button_obj_display(0, 100, LV_OPA_100);
	button_obj_display(200, 86, LV_OPA_100);
	button_obj_display(386, 86, LV_OPA_100);
	button_obj_display(572, 86, LV_OPA_100);
	button_obj_display(758, 86, LV_OPA_100);
	button_obj_display(944, 80, LV_OPA_100);

	lv_obj_t* button1 = button_obj_display(30+70, 100, LV_OPA_100);
	lv_obj_t* button2 = button_obj_display(246+40, 100, LV_OPA_100);
	lv_obj_t* button3 = button_obj_display(462+10, 100, LV_OPA_100);
	lv_obj_t* button4 = button_obj_display(678-20, 100, LV_OPA_100);
	lv_obj_t* button5 = button_obj_display(894-50, 100, LV_OPA_100);

	lv_obj_set_id(button1, BUTTON_1);
	lv_obj_set_id(button2, BUTTON_2);
	lv_obj_set_id(button3, BUTTON_3);
	lv_obj_set_id(button4, BUTTON_4);
	lv_obj_set_id(button5, BUTTON_5);

	lv_obj_set_style_local_pattern_image(button1, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img1);
	lv_obj_set_style_local_pattern_image(button2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img2);
	if(img3 != NULL)
		lv_obj_set_style_local_pattern_image(button3, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img3);
	lv_obj_set_style_local_pattern_image(button4, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img4);
	lv_obj_set_style_local_pattern_image(button5, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img5);

	lv_obj_set_style_local_pattern_align(button1, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
}




