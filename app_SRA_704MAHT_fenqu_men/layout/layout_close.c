#include "layout_define.h"
#include "motion_detection.h"
static void layout_motion_rec_icon_hidden(bool en);
static void layout_motion_timer_task(lv_task_t *task_t);
bool frame_display_timeout_check(void);
static int door_open_reach_count = 0;
/***
**   日期:2022-06-09 11:18:51
**   作者: leo.liu
**   函数作用：开启移动侦测事件戳
**   参数说明:
***/
static unsigned long long motion_detection_timestap = 0;

static void motion_move_check_task(lv_task_t *task);
static bool motion_timer_timeout_check(void);

static void close_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(home));
}

static void close_cancel_btn_create(void)
{
	lv_obj_t *obj = lv_scr_act();
	static obj_click_data click_data = obj_click_data_up_create(close_cancel_btn_up);
	obj_click_event_listen(obj, &click_data);
}

/***
**   日期:2022-06-09 10:57:01
**   作者: leo.liu
**   函数作用：开启移动侦测监控
**   参数说明:
***/
static void layout_motion_monitor_open(void)
{
	char camera = user_data_get()->motion.select_camera;
	MON_CH ch = camera == 0 ? MON_CH_DOOR1 : camera == 1 ? MON_CH_DOOR2
										 : camera == 2	 ? MON_CH_CCTV1
														 : MON_CH_CCTV2;
	monitor_channel_set(ch);
	printf("hlf:ch %d\n", camera);
	monitor_open(true, 0x01);
	if ((ch == MON_CH_DOOR1) || (ch == MON_CH_DOOR2))//wxj 在打开监控时，打开音频输入设备，优化移动侦测触发时图像抖动问题
	{
		audio_input_capture_enable(true);
	}
}

/***
**   日期:2022-06-09 10:57:09
**   作者: leo.liu
**   函数作用：关闭移动侦测监控
**   参数说明:
***/
static void layout_motion_monitor_close(void)
{
	monitor_close();
}

static void layout_motion_restart_motion_delay_task(lv_task_t *task)
{
	if (motion_timer_timeout_check() == true)
	{
		layout_motion_monitor_open();
		motion_detection_start();
		motion_detection_timestap = user_timestamp_us_get();
		lv_layout_task_create(motion_move_check_task, 200, LV_TASK_PRIO_MID, NULL);
		lv_task_del(task);
	}
}
/***
**   日期:2022-06-09 11:23:26
**   作者: leo.liu
**   函数作用：重新开启移动侦测
**   参数说明:
***/
static void layout_motion_restart_motion_detection(void)
{
	backlight_enable(false);
	layout_motion_monitor_close();
	lv_layout_task_create(layout_motion_restart_motion_delay_task, 3000, LV_TASK_PRIO_MID, NULL);
}
/***
**   日期:2022-06-09 11:13:14
**   作者: leo.liu
**   函数作用：记录处理
**   参数说明:
***/
static void layout_motion_record_process(void)
{
	if ((media_sdcard_insert_check() == false) || (user_data_get()->motion.saving_fmt == 0))
	{
		record_jpeg_start(REC_MODE_MOTION | REC_MODE_TUYA_MOTION);
	}
	else
	{
		// MON_CH ch = monitor_channel_get();//wxj 在打开监控时，已经打开音频输入设备，如果在这里打开可能会出现图像抖动
		// if ((ch == MON_CH_DOOR1) || (ch == MON_CH_DOOR2))
		// {
		// 	// audio_input_capture_enable(true);
		// }
		record_video_start(REC_MODE_MOTION);
		record_jpeg_start(REC_MODE_TUYA_MOTION);
	}
	if (user_data_get()->motion.lcd_en == true)
	{
		backlight_enable(true);
	}
	layout_motion_rec_icon_hidden(false);
	lv_layout_task_create(layout_motion_timer_task, 1000, LV_TASK_PRIO_MID, NULL);
}

/***
**   日期:2022-06-09 11:05:29
**   作者: leo.liu
**   函数作用：开启移动检测
**   参数说明:
***/
static void motion_move_check_task(lv_task_t *task)
{
	if (motion_detection_check() == false)
	{
		unsigned long long time = user_timestamp_us_get();
		if (abs(motion_detection_timestap - time) > (1 * 60 * 60 * 1000))
		{
			motion_detection_stop();
			layout_motion_restart_motion_detection();
			lv_task_del(task);
		}
		return;
	}
	motion_detection_stop();
	layout_motion_record_process();
	lv_task_del(task);
}

static bool motion_timer_timeout_check(void)
{
	if ((user_data_get()->motion.timer_en == false) && (intercom_busy_ack_mask_get() == false))
	{
		return true;
	}
	struct tm tm;
	struct tm m_start;
	struct tm m_end;
	m_start = user_data_get()->motion.start;
	m_end = user_data_get()->motion.end;
	user_time_read(&tm);
	int cur = user_tm_conver_sec(&tm);
	int start = user_tm_conver_sec(&m_start);
	int end = user_tm_conver_sec(&m_end);
	if (end < start)
	{
		end += 24 * 60 * 60;
	}
	if ((cur > start) && (cur < end))
	{
		return true;
	}
	return false;
}

/***
**   日期:2022-06-09 11:40:01
**   作者: leo.liu
**   函数作用：定时超时处理
**   参数说明:
***/
static void motion_timer_check_task(lv_task_t *task)
{
	if (motion_timer_timeout_check() == true)
	{
		layout_motion_monitor_open();
		motion_detection_sensivity(user_data_get()->motion.sensivity);
		motion_detection_init();
		motion_detection_start();
		motion_detection_timestap = user_timestamp_us_get();
		lv_layout_task_create(motion_move_check_task, 200, LV_TASK_PRIO_MID, NULL);
		lv_task_del(task);
	}
}
/**************************************************************逻辑部分，以上**************************************************************/
typedef enum
{
	motion_scr_act_obj_id_head_cont,
} motion_scr_act_obj_id;
typedef enum
{
	motion_head_con_obj_id_rec_icon,
	motion_head_con_obj_id_channel_label,
	motion_head_con_obj_id_time_label,
	motion_head_con_obj_id_timeout_label,
	motion_head_con_obj_id_sd_icon
} motion_head_con_obj_id;
/***
** 日期: 2022-05-13 10:40
** 作者: leo.liu
** 函数作用：创建显示通道
** 返回参数说明：
***/
static void layout_motion_channel_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_label_create(parent, NULL);
	lv_obj_set_id(obj, motion_head_con_obj_id_channel_label);
	lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
	lv_obj_set_size(obj, 100, 47);
	lv_label_set_align(obj, LV_LABEL_ALIGN_CENTER);
	lv_obj_align(obj, parent, LV_ALIGN_CENTER, 0, 8);

	char camera = user_data_get()->motion.select_camera;
	MON_CH ch = camera == 0 ? MON_CH_DOOR1 : camera == 1 ? MON_CH_DOOR2
										 : camera == 2	 ? MON_CH_CCTV1
														 : MON_CH_CCTV2;

	const char *string = lang_str_get(ch + LAN_DOOR1 - MON_CH_DOOR1);
	lv_label_set_text(obj, string);
}

/***
** 日期: 2022-05-13 11:17
** 作者: leo.liu
** 函数作用：时间文本希纳是
** 返回参数说明：
***/
static void layout_motion_time_label_display(lv_obj_t *label)
{
	if (label == NULL)
	{
		lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), motion_scr_act_obj_id_head_cont);
		label = lv_obj_get_child_form_id(parent, motion_head_con_obj_id_time_label);
	}
	struct tm *tm = (struct tm *)label->user_data;
	lv_label_set_text_fmt(label, "%04d-%02d-%02d %02d:%02d", tm->tm_year, tm->tm_mon, tm->tm_mday, tm->tm_hour, tm->tm_min);
}
/***
** 日期: 2022-05-13 10:53
** 作者: leo.liu
** 函数作用：创建时间
** 返回参数说明：
***/
static void layout_motion_time_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_label_create(parent, NULL);
	lv_obj_set_id(obj, motion_head_con_obj_id_time_label);
	lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
	lv_obj_set_size(obj, 300, 47);
	lv_label_set_align(obj, LV_LABEL_ALIGN_LEFT);
	lv_obj_align(obj, parent, LV_ALIGN_IN_LEFT_MID, 16, 4);

	static struct tm tm;
	user_time_read(&tm);
	obj->user_data = &tm;
	layout_motion_time_label_display(obj);
}
/***
** 日期: 2022-05-13 11:15
** 作者: leo.liu
** 函数作用：超时文本显示
** 返回参数说明：
***/
static int layout_motion_timeout_label_display(lv_obj_t *parent)
{
	lv_obj_t *label = lv_obj_get_child_form_id(parent, motion_head_con_obj_id_timeout_label);
	int *ptimeout = (int *)label->user_data;
	int timeout = *ptimeout;
	if (timeout == 0)
	{
		*ptimeout = 10;
		// timeout = 10;
	}
	lv_label_set_text_fmt(label, "%02d:%02d", timeout / 60, timeout % 60);

	if (video_input_state_get() == false)
	{
		LOG_WHITE("移动侦测状态 视频还未打开 暂不开始计时 \n");
		return timeout;
	}

	if (timeout != 0)
	{
		(*ptimeout)--;
	}
	return timeout;
}

/***
** 日期: 2022-05-13 10:53
** 作者: leo.liu
** 函数作用：创建超时文本
** 返回参数说明：
***/
static void layout_motion_timeout_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_label_create(parent, NULL);
	lv_obj_set_id(obj, motion_head_con_obj_id_timeout_label);
	lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
	lv_obj_set_size(obj, 100, 47);
	lv_label_set_align(obj, LV_LABEL_ALIGN_LEFT);
	lv_obj_align(obj, parent, LV_ALIGN_CENTER, -200, 4);

	static int timeout = 0;
	timeout = 10;
	obj->user_data = &timeout;
	layout_motion_timeout_label_display(parent);
}

static void layout_motion_rec_icon_hidden(bool en)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), motion_scr_act_obj_id_head_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, motion_head_con_obj_id_rec_icon);
	if (lv_obj_get_hidden(obj) != en)
	{
		lv_obj_set_hidden(obj, en);
	}
}
/***
**   日期:2022-06-09 17:24:52
**   作者: leo.liu
**   函数作用：记录创建
**   参数说明:
***/
static void layout_motion_rec_icon_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_id(obj, motion_head_con_obj_id_rec_icon);
	lv_obj_set_size(obj, 54, 54);
	lv_obj_set_click(obj, false);
	lv_obj_align(obj, parent, LV_ALIGN_IN_RIGHT_MID, -208, 4);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_34_MONITORING_RECORDING_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	layout_motion_rec_icon_hidden(true);
}
/***
** 日期: 2022-05-17 14:26
** 作者: leo.liu
** 函数作用：移动侦测图标创建
** 返回参数说明：
***/
static void layout_motion_motion_icon_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(obj, 54, 54);

	lv_obj_align(obj, parent, LV_ALIGN_IN_RIGHT_MID, -144, 4);
	lv_obj_set_click(obj, false);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_01_IC_IC_LIST_VISITOR_IMG_PNG);
	if (user_data_get()->motion.saving_fmt == 0)
	{
		img.offset = ROM_UI_01_IC_IC_LIST_VISITOR_IMG_PNG;
		img.size = ROM_UI_01_IC_IC_LIST_VISITOR_IMG_PNG_SIZE;
	}
	else
	{
		img.offset = ROM_UI_01_IC_IC_LIST_VISITOR_VIDEO_PNG;
		img.size = ROM_UI_01_IC_IC_LIST_VISITOR_VIDEO_PNG_SIZE;
	}
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
}

static void layout_motion_auto_icon_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(obj, 54, 54);
	lv_obj_align(obj, parent, LV_ALIGN_IN_RIGHT_MID, -80, 4);
	lv_obj_set_click(obj, false);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_01_IC_IC_MONITORING_AUTO_PNG);
	if (user_data_get()->auto_record_mode == 0)
	{
		img.offset = ROM_UI_01_IC_IC_MONITORING_MANUAL_PNG;
		img.size = ROM_UI_01_IC_IC_MONITORING_MANUAL_PNG_SIZE;
	}
	else
	{
		img.offset = ROM_UI_01_IC_IC_MONITORING_AUTO_PNG;
		img.size = ROM_UI_01_IC_IC_MONITORING_AUTO_PNG_SIZE;
	}
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
}

static void layout_motion_sd_icon_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), motion_scr_act_obj_id_head_cont);
	lv_obj_t *icon = lv_obj_get_child_form_id(parent, motion_head_con_obj_id_sd_icon);
	if (media_sdcard_insert_check() == true)
	{
		lv_obj_set_hidden(icon, false);
		lv_obj_set_state(icon, media_sdcard_full_check() == true ? LV_STATE_CHECKED : LV_STATE_DEFAULT);
	}
	else
	{
		lv_obj_set_hidden(icon, true);
	}
	if (video_record_status_get() == true)
	{
		video_record_stop();
	}
}

/***
** 日期: 2022-05-17 14:34
** 作者: leo.liu
** 函数作用：sd创建
** 返回参数说明：
***/
static void layout_motion_sd_icon_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_id(obj, motion_head_con_obj_id_sd_icon);
	lv_obj_set_size(obj, 54, 54);
	lv_obj_set_click(obj, false);
	lv_obj_align(obj, parent, LV_ALIGN_IN_RIGHT_MID, -16, 4);
	static rom_bin_info img_n = rom_bin_info_get(ROM_UI_01_IC_IC_MONITORING_SDCARD_PNG);
	static rom_bin_info img_f = rom_bin_info_get(ROM_UI_01_IC_IC_SYSTEM_SDCARD_FULL_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_n);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, &img_f);
}
static void layout_motion_timer_task(lv_task_t *task_t)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), motion_scr_act_obj_id_head_cont);
	lv_obj_t *time_label = lv_obj_get_child_form_id(parent, motion_head_con_obj_id_time_label);
	struct tm *label_tm = (struct tm *)time_label->user_data;
	struct tm cur_tm;
	user_time_read(&cur_tm);
	if (cur_tm.tm_min != label_tm->tm_min)
	{
		*label_tm = cur_tm;
		layout_motion_time_label_display(time_label);
	}
	int timeout = layout_motion_timeout_label_display(parent);

	if(video_input_state_get() == false)//wxj 无视频信号，倒计时归零，停止录像
	{
		if(parent)
		{
			lv_obj_t *label = lv_obj_get_child_form_id(parent, motion_head_con_obj_id_timeout_label);
			if(label)
			{
				int *ptimeout = (int *)label->user_data;
				*ptimeout = 10;
				layout_motion_timeout_label_display(parent);
			}
		}
		timeout = 0;
	}

	if (timeout == 0)
	{
		if (video_record_status_get() == true)
		{
			video_record_stop();
		}
		audio_input_capture_enable(false);
		layout_motion_restart_motion_detection();
		lv_task_del(task_t);
	}
	else if ((video_record_status_get() == false) && (mjpeg_encode_status_get() == false))
	{
		layout_motion_rec_icon_hidden(true);
	}
}

/***
** 日期: 2022-05-13 10:29
** 作者: leo.liu
** 函数作用：创建顶部显示区域
** 返回参数说明：
***/
static void layout_motion_head_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, motion_scr_act_obj_id_head_cont);
	lv_obj_set_pos(cont, 0, 0);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, 70);
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x00008));

	layout_motion_time_label_create(cont);
	layout_motion_timeout_label_create(cont);
	layout_motion_channel_label_create(cont);

	layout_motion_rec_icon_create(cont);
	layout_motion_motion_icon_create(cont);
	layout_motion_auto_icon_create(cont);
	layout_motion_sd_icon_create(cont);
	layout_motion_sd_icon_display();
}

/*************************************************************************
 * @brief  开启摄像头时给开锁高低电平
 * @date   2023-07-12 15:44
 * @author lfa
 **************************************************************************/

static void monitor_monitor_open_reach_task(lv_task_t *task)
{
	MON_CH ch = monitor_channel_get();
	if(ch == MON_CH_DOOR1)
	{
		open_reach_door1_power();
	}
	else if(ch == MON_CH_DOOR2)
	{
		open_reach_door2_power();
	}
	lv_task_del(task);
}

/*************************************************************************
 * @brief  移动侦测处理函数
 * @date   2022-09-30 13:48
 * @author xiaoele
 **************************************************************************/
static void enable_motion_detection(void)
{
	if ((user_data_get()->motion.timer_en == false))
	{
		LOG_WHITE("开启移动侦测  \n");
		refresh_area_t area = {0, 0, LV_HOR_RES_MAX, 70};
		gui_refresh_area(&area, 1);
		layout_motion_monitor_open(); /* 开启移动侦测 */
		motion_detection_sensivity(user_data_get()->motion.sensivity);
		motion_detection_init();
		motion_detection_start();
		motion_detection_timestap = user_timestamp_us_get();
		lv_layout_task_create(motion_move_check_task, 200, LV_TASK_PRIO_MID, NULL);
		if (user_data_get()->door1_reach_enable || user_data_get()->door2_reach_enable)
		{
			door_open_reach_count = 0;
			lv_layout_task_create(monitor_monitor_open_reach_task, 100, LV_TASK_PRIO_MID, NULL);
		}
	}
	else
	{
		lv_layout_task_create(motion_timer_check_task, 1000, LV_TASK_PRIO_MID, NULL);
	}

	layout_motion_head_cont_create();
	layout_sd_state_callback_register(layout_motion_sd_icon_display);
	// h264_encode_capture_enable(true);
}

/*************************************************************************
 * @brief  移动侦测已开启,检查当前是否为忙碌状态
 * @date   2022-09-30 13:53
 * @author xiaoele
 **************************************************************************/
static void motion_device_is_busy_check_task(lv_task_t *task)
{
	LOG_WHITE("busy ack mask %d \n", intercom_busy_ack_mask_get());
	if (intercom_busy_ack_mask_get() == false)
	{
		enable_motion_detection();
		lv_task_del(task);
	}
	else
	{
		LOG_WHITE(" continue check busy \n");
	}
}

static void close_goto_intercom_task(lv_task_t *task_t)
{
	/* FIXME 仍有问题 */
	lv_task_del(task_t);
	if (intercom_data_busy_get() == false)
	{
		intercom_mastar_id_set(OWNID);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
		goto_layout(pLAYOUT(intercom));
	}
}

static void close_inter_btn_up()
{

	LOG_WHITE("click\n");
	if (intercom_data_busy_get() == true)
	{
		msg_toast(lang_str_get(DEVICE_IS_BUSY), 1, 0, 0);
		return;
	}
	lv_layout_task_create(close_goto_intercom_task, 100 * (OWNID - 1) + 5, LV_TASK_PRIO_MID, NULL);
}

static void device_is_busy_check_task(lv_task_t *task)
{
	if (intercom_data_busy_get() == true)
	{
		goto_layout(pLAYOUT(home));
	}
}

static void layout_setting_display_cb(unsigned int key)
{
	if (key == KEY_1)
	{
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
	if (key == KEY_2)
	{
		close_inter_btn_up();
	}
	if (key == KEY_3)
	{
		layout_playback_parm_init();
		goto_layout(pLAYOUT(playback));
	}
	if (key == KEY_4)
	{
		goto_layout(pLAYOUT(setting_record));
	}
	if (key == KEY_5)
	{
		goto_layout(pLAYOUT(home));
	}
}

bool key_sleep = false;
static void LAYOUT_ENTER_FUNC(close)
{
	LOG_WHITE("enter \n");
	standby_timer_close();
	backlight_enable(false);
	key_sleep = true;

	extern int setting_modules_flag;
	setting_modules_flag = 0; // 复位设置界面模块选择标志

	if ((OWNID == 1) && (user_data_get()->motion.enable == true))
	{
		lv_task_t *task = lv_layout_task_create(motion_device_is_busy_check_task, 500, LV_TASK_PRIO_MID, NULL);
		lv_task_ready(task);
	}
	else if ((user_data_get()->display.standby_mode == 1) && (user_data_get()->display.frame_list & 0x1F) && (frame_display_timeout_check() == false))
	{
		goto_layout(pLAYOUT(frame_show));
	}

	lv_layout_task_create(device_is_busy_check_task, 500, LV_TASK_PRIO_MID, NULL);
	layout_button_callback_register(layout_setting_display_cb);
}

static void LAYOUT_QUIT_FUNC(close)
{
	layout_button_callback_register(NULL);

	lv_obj_t *obj = lv_scr_act();
	obj->clict_data = NULL;
	lv_obj_set_event_cb(obj, NULL);
	layout_sd_state_callback_register(NULL);

	audio_input_capture_enable(false);
	motion_detection_destory();
	// h264_encode_capture_enable(false);
	record_video_close();
	if ((user_data_get()->door1_reach_enable || user_data_get()->door2_reach_enable) && (user_data_get()->motion.enable == true))
	{
		//hlf:分机进监控和call机不关闭摄像头
		MON_ENTER_FLG flg = monitor_enter_mask_get();
		if(flg != MON_ENTER_CALL && flg != MON_ENTER_MANUAL_DOOR)
		{
			MON_CH ch = monitor_channel_get();
			if (ch == MON_CH_DOOR1)
			{
				close_reach_door1_power();
			}
			else if (ch == MON_CH_DOOR2)
			{
				close_reach_door2_power();
			}
		}
	}

	if (intercom_data_busy_get() != true)
	{
		monitor_close();
	}
	else
	{
		LOG_WHITE(" is busy and not close monitor \n");
	}

	video_display_preview_enable(false);
	video_input_skip_frame_count_set(1000);
	fb_gui_layer_rect_fill(0x0, 0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	screen_force_refresh();
	usleep(100 * 1000);
	standby_timer_restart(true);
	backlight_enable(true);
}

CREATE_LAYOUT(close);