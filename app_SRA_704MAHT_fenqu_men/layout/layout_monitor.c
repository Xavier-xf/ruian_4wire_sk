#include "layout_define.h"
#include "video_input.h"
#include "audio_output.h"
#include "gpio_ctrl.h"

typedef enum
{
	LAYOUT_MONITOR_OBJ_ID_HEAD_CONT = 0x01,
	LAYOUT_MONITOR_OBJ_ID_HEAD_CH,
	LAYOUT_MONITOR_OBJ_ID_TIME_CONT,
	LAYOUT_MONITOR_OBJ_ID_COUNTDOWN_CONT,
	LAYOUT_MONITOR_OBJ_ID_HEAD_TIME,
	LAYOUT_MONITOR_OBJ_ID_HEAD_COUNTDOWN,
	LAYOUT_MONITOR_OBJ_ID_HEAD_SD,
	LAYOUT_MONITOR_OBJ_ID_HEAD_TIMEOUT,
	LAYOUT_MONITOR_OBJ_ID_COUNTDOWN,
	LAYOUT_MONITOR_OBJ_ID_TALK,
	LAYOUT_MONITOR_OBJ_ID_CANCEL,
	LAYOUT_MONITOR_OBJ_ID_NORMAL_LOCK,
	LAYOUT_MONITOR_OBJ_ID_INDOOR_LOCK,
	LAYOUT_MONITOR_OBJ_ID_DISABLE_ANSWER,
	LAYOUT_MONITOR_OBJ_ID_DISABLE_GATE,
	LAYOUT_MONITOR_OBJ_ID_DISABLE_DOOR,
	LAYOUT_MONITOR_OBJ_ID_1_LOCK,
	LAYOUT_MONITOR_OBJ_ID_2_LOCK,
	LAYOUT_MONITOR_OBJ_ID_REC,
	LAYOUT_MONITOR_OBJ_ID_SNAP,
	LAYOUT_MONITOR_OBJ_ID_CCTV_SWAP,
	LAYOUT_MONITOR_OBJ_ID_DOOR_SWAP,
	LAYOUT_MONITOR_OBJ_ID_UNLOCK_ICON,
	LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT,
	LAYOUT_MONITOR_OBJ_ID_ADJ_CONT,
	LAYOUT_MONITOR_OBJ_ID_ADJ_CONT_CONT,
	LAYOUT_MONITOR_OBJ_ID_ADJ_BRIGHNESS,
	LAYOUT_MONITOR_OBJ_ID_ADJ_CONST,
	LAYOUT_MONITOR_OBJ_ID_ADJ_COLOR,
	LAYOUT_MONITOR_OBJ_ID_VOL_CONT,
	LAYOUT_MONITOR_OBJ_ID_VOL_CONT_CONT,
	LAYOUT_MONITOR_OBJ_ID_VOL_VOL,
	LAYOUT_MONITOR_OBJ_ID_SD,
	LAYOUT_MONITOR_OBJ_ID_CCTV_CANCEL,
	LAYOUT_MONITOR_OBJ_ID_MUTE_ICON,

	LAYOUT_MONITOR_ADJUST_CONT_ID,
	LAYOUT_MONITOR_ADJUST_BTN_ID,
	LAYOUT_MONITOR_SLIDER_VOICE_ID,
	LAYOUT_MONITOR_SLIDER_VOICE_LABEL_ID,
	LAYOUT_MONITOR_SLIDER_MIC_ID,
	LAYOUT_MONITOR_SLIDER_MIC_LABEL_ID,
	LAYOUT_MONITOR_SLIDER_BRIGHT_ID,
	LAYOUT_MONITOR_SLIDER_BRIGHT_LABEL_ID,
	LAYOUT_MONITOR_SLIDER_COLOR_ID,
	LAYOUT_MONITOR_SLIDER_COLOR_LABEL_ID,
	LAYOUT_MONITOR_SLIDER_CONTRAST_ID,
	LAYOUT_MONITOR_SLIDER_CONTRAST_LABEL_ID,
	LAYOUT_MONITOR_ADJUST_RESET_ID,

	TOTAL
} LAYOUT_MONITOR_ID;

static lv_task_t *layout_monitor_call_record_task = NULL;
static lv_task_t *layout_monitor_call_snap_task = NULL;
static void layout_montior_timeout_reset(int timeout);
static void monitor_call_record_delay_task(lv_task_t *task);
static void layout_monitor_call_when_in_door(void);
static void layout_monitor_call_when_in_cctv(void);

static int time_out_delay_cont = 0; /* 无视频信号时重新检测次数 */
static int monitor_time_out = 60;	/* 监控的超时时间 */
static bool no_one_answer_flg = false;
static bool layout_monitor_unlock_enable = false;
static int door_open_reach_count = 0;
static int countdown = 60; // 倒计时
static lv_task_t *countdown_task = NULL;

static bool layout_monitor_indoor_unlock_enable = false;

/***
** 日期: 2022-05-14 14:14
** 作者: leo.liu
** 函数作用：通话状态
** 返回参数说明：
***/
static bool layout_monitor_talk_enable = false;
bool layout_monitor_talk_state_get(void)
{
	return layout_monitor_talk_enable;
}

static void layout_monitor_talk_btn_display(void);
static void layout_monitor_talk_btn_up(lv_obj_t *obj);

static void layout_monitor_door_swap_btn_display(void);
static void layout_monitor_unlock_icon_display(void);
static void layout_monitor_door1_call_func(void);
static void layout_monitor_door2_call_func(void);
static void layout_monitor_adjust_cont_hide(bool hide);
static void button_monitor_record_refresh(void);

/*************************************************************************
 * @brief  在视频界面，UI可能会被视频刷新时给覆盖掉，所以为了重新显示UI，就要指定这些坐标
 * @date   2022-08-30 14:51
 * @author xiaoele
 **************************************************************************/
static void layout_monitor_refresh_1(void)
{
	LOG_WHITE("refresh 1\n");
	refresh_area_t area[] = {
		{58, 33, 146, 59},	  /* channel */
		{820, 33, 170, 59},	  /* time */
		{900, 104, 100, 100}, /*sd card*/
		{0, 33, 1024, 50},
		// {887, 124, 27, 28},
		{0, 390, LV_HOR_RES_MAX, 210}}; /* 底部的6个大按钮 */

	gui_refresh_area(area, sizeof(area) / sizeof(refresh_area_t));
}

/*************************************************************************
 * @brief  开锁时GUI显示的区域
 * @date   2022-09-02 13:55
 * @author xiaoele
 **************************************************************************/
static void layout_monitor_refresh_2(void)
{
	LOG_WHITE("refresh 2\n");
	refresh_area_t area[] = {
		{58, 33, 146, 59},	  /* channel */
		{820, 33, 170, 59},	  /* time */
		{900, 104, 100, 100}, /*sd card*/
		// {887, 124, 27, 28},
		{0, 390, LV_HOR_RES_MAX, 210},
		{436, 225, 160, 150}}; /* 正中间的的开锁图标 */
	gui_refresh_area(area, sizeof(area) / sizeof(refresh_area_t));
}

/*************************************************************************
 * @brief  切换摄像头后重新获取参数
 * @date   2022-09-23 15:44
 * @author xiaoele
 **************************************************************************/
static void adjust_param_reget(void)
{
	LOG_WHITE("adjust param reget\n");
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_ADJUST_CONT_ID);
	lv_obj_t *s_bright = lv_obj_get_child_form_id(cont, LAYOUT_MONITOR_SLIDER_BRIGHT_ID);
	lv_obj_t *l_bright = lv_obj_get_child_form_id(cont, LAYOUT_MONITOR_SLIDER_BRIGHT_LABEL_ID);

	lv_obj_t *s_contrast = lv_obj_get_child_form_id(cont, LAYOUT_MONITOR_SLIDER_CONTRAST_ID);
	lv_obj_t *l_contrast = lv_obj_get_child_form_id(cont, LAYOUT_MONITOR_SLIDER_CONTRAST_LABEL_ID);

	lv_obj_t *s_color = lv_obj_get_child_form_id(cont, LAYOUT_MONITOR_SLIDER_COLOR_ID);
	lv_obj_t *l_color = lv_obj_get_child_form_id(cont, LAYOUT_MONITOR_SLIDER_COLOR_LABEL_ID);

	lv_label_set_text_fmt(l_bright, "%d", monitor_display_brightness_vol_get());
	lv_slider_set_value(s_bright, monitor_display_brightness_vol_get(), false);
	display_bright_adj(monitor_display_brightness_vol_get(), INVALID_FORMAT);

	lv_label_set_text_fmt(l_contrast, "%d", monitor_display_cont_vol_get());
	lv_slider_set_value(s_contrast, monitor_display_cont_vol_get(), false);
	display_color_adj(monitor_display_cont_vol_get(), INVALID_FORMAT);

	lv_label_set_text_fmt(l_color, "%d", monitor_display_color_vol_get());
	lv_slider_set_value(s_color, monitor_display_color_vol_get(), false);
	display_const_adj(monitor_display_color_vol_get(), INVALID_FORMAT);
}

/*************************************************************************
 * @brief  开启摄像头时给开锁高低电平
 * @date   2023-07-12 15:44
 * @author lfa
 **************************************************************************/

static void monitor_monitor_open_reach_task(lv_task_t *task)
{
	MON_CH ch = monitor_channel_get();
	if (ch == MON_CH_DOOR1)
	{
		open_reach_door1_power();
	}
	else if (ch == MON_CH_DOOR2)
	{
		open_reach_door2_power();
	}
	lv_task_del(task);
}

/***
** 日期: 2022-05-13 10:44
** 作者: leo.liu
** 函数作用：通道显示
** 返回参数说明：
***/
static void layout_monitor_channel_label_display(void)
{
	// lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_HEAD_CONT);
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_HEAD_CH);

	MON_CH ch = monitor_channel_get();
	const char *string = lang_str_get(LAN_DOOR1 + ch - 1);
	lv_obj_set_style_local_value_str(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string);
}

/***
** 日期: 2022-05-13 10:40
** 作者: leo.liu
** 函数作用：创建显示通道
** 返回参数说明：
***/
static void layout_monitor_channel_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_id(obj, LAYOUT_MONITOR_OBJ_ID_HEAD_CH);
	lv_obj_set_size(obj, 120, 40);
	lv_obj_align(obj, parent, LV_ALIGN_IN_TOP_LEFT, 58, 33);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_60);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x393939));
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 42);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));

	layout_monitor_channel_label_display();
}

/***
** 日期: 2022-05-13 11:17
** 作者: leo.liu
** 函数作用：时间文本希纳是
** 返回参数说明：
***/
static void layout_monitor_time_label_display(lv_obj_t *label)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_TIME_CONT);
	if (label == NULL)
	{
		// lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_HEAD_CONT);
		label = lv_obj_get_child_form_id(cont, LAYOUT_MONITOR_OBJ_ID_HEAD_TIME);
	}
	struct tm *tm = (struct tm *)label->user_data;
	lv_label_set_text_fmt(label, "%02d:%02d", tm->tm_hour, tm->tm_min);
	lv_obj_align(label, cont, LV_ALIGN_CENTER, 0, 0);
}

static void time_display_task(lv_task_t *task)
{
	static struct tm tm, pre_tm;
	user_time_read(&tm);

	if (pre_tm.tm_sec != tm.tm_sec)
	{
		pre_tm.tm_min = tm.tm_min;
		lv_label_set_text_fmt((lv_obj_t *)task->user_data, "%02d:%02d", tm.tm_hour, tm.tm_min);
	}
}

static void countdown_display_task(lv_task_t *task)
{
	lv_label_set_text_fmt((lv_obj_t *)task->user_data, "%02d", monitor_time_out);
}
/***
** 日期: 2022-05-13 10:53
** 作者: leo.liu
** 函数作用：创建时间
** 返回参数说明：
***/
static void layout_monitor_time_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(obj, 100, 40);
	lv_obj_set_id(obj, LAYOUT_MONITOR_OBJ_ID_TIME_CONT);
	lv_obj_align(obj, parent, LV_ALIGN_IN_TOP_LEFT, 890, 33);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_60);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x393939));
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 30);

	lv_obj_t *label = lv_label_create(obj, NULL);
	lv_obj_set_id(label, LAYOUT_MONITOR_OBJ_ID_HEAD_TIME);
	// lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
	lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_align(label, obj, LV_ALIGN_CENTER, 0, 0);
	// lv_label_set_align(obj, LV_LABEL_ALIGN_CENTER);

	static struct tm tm;
	user_time_read(&tm);
	label->user_data = &tm;
	layout_monitor_time_label_display(label);

	lv_layout_task_create(time_display_task, 1000, LV_TASK_PRIO_MID, label);
}

static void layout_monitor_countdown_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(obj, 80, 40);
	lv_obj_set_id(obj, LAYOUT_MONITOR_OBJ_ID_COUNTDOWN_CONT);
	lv_obj_align(obj, parent, LV_ALIGN_IN_TOP_MID, 0, 33);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_60);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x393939));
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 30);

	lv_obj_t *label = lv_label_create(obj, NULL);
	lv_obj_set_id(label, LAYOUT_MONITOR_OBJ_ID_HEAD_COUNTDOWN);
	// lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
	lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_align(label, obj, LV_ALIGN_CENTER, 10, 0);
	lv_label_set_align(label, LV_LABEL_ALIGN_CENTER);
	lv_label_set_text(label, "");
	// lv_label_set_align(obj, LV_LABEL_ALIGN_CENTER);

	lv_layout_task_create(countdown_display_task, 1000, LV_TASK_PRIO_MID, label);
}

/***
**   日期:2022-06-15 11:54:19
**   作者: leo.liu
**   函数作用：延时退出任务
**   参数说明:
***/
static void layout_monitor_delay_goto_task(lv_task_t *task)
{
	goto_layout(pLAYOUT(home));
}

/***
** 日期: 2022-05-13 11:15
** 作者: leo.liu
** 函数作用：超时文本显示
** 返回参数说明：
***/
static void layout_monitor_timeout_label_display(lv_obj_t *parent)
{
	lv_obj_t *label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_OBJ_ID_HEAD_TIMEOUT);
	int *ptimeout = (int *)label->user_data;
	int timeout = *ptimeout;

	lv_label_set_text_fmt(label, "%02ds", timeout);
	// LOG_WHITE("%02d %02d\n", timeout%60, timeout);

	{
		/*************************************************************************
		 * @brief  没有视屏输入时 延迟倒计时5s
		 * @date   2022-10-17 17:21
		 * @author xiaoele
		 **************************************************************************/
		if (video_input_state_get() == false && time_out_delay_cont++ < 5)
		{
			LOG_WHITE("return cont :%d \n", time_out_delay_cont);
			if (time_out_delay_cont == 5)
			{
				if (user_data_get()->door1_reach_enable || user_data_get()->door2_reach_enable)
				{
					door_open_reach_count = 0;
					lv_layout_task_create(monitor_monitor_open_reach_task, 100, LV_TASK_PRIO_MID, NULL);
				}
			}
			return;
		}
	}

	if (timeout != 0)
	{

		(*ptimeout)--;
		if (timeout == 30 && monitor_enter_mask_get() == MON_ENTER_CALL && layout_monitor_talk_state_get() == false)
		{
			LOG_WHITE("need play no one answer\n");
			no_one_answer_flg = true;

			/* 播放留言提示语 */
			if (!user_data_get()->nobody_message)
				goto record_task;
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

		/* 自动录像任务 */
		record_task:
			if (layout_monitor_call_record_task == NULL)
			{
				LOG_WHITE("create record task\n");
				layout_monitor_call_record_task = lv_layout_task_create(monitor_call_record_delay_task, 500, LV_TASK_PRIO_MID, NULL);
			}
			else
			{
				LOG_WHITE("task is not null\n");
			}
		}
	}
	else
	{

		lv_layout_task_create(layout_monitor_delay_goto_task, 1000, LV_TASK_PRIO_MID, NULL);
	}
}
/***
** 日期: 2022-05-13 10:53
** 作者: leo.liu
** 函数作用：创建超时文本
** 返回参数说明：
***/
static void layout_monitor_timeout_label_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_label_create(parent, NULL);
	lv_obj_set_id(obj, LAYOUT_MONITOR_OBJ_ID_HEAD_TIMEOUT);
	lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
	lv_obj_set_size(obj, 100, 35);
	lv_label_set_align(obj, LV_LABEL_ALIGN_LEFT);
	lv_obj_align(obj, lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_TIME_CONT), LAYOUT_MONITOR_OBJ_ID_HEAD_TIME), LV_ALIGN_OUT_RIGHT_MID, 16, 0);
	obj->user_data = &monitor_time_out;
	layout_monitor_timeout_label_display(parent);
}

static void layout_monitor_timer_task(lv_task_t *task_t)
{
	lv_obj_t *parent = (lv_obj_t *)task_t->user_data;
	lv_obj_t *time_label = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_TIME_CONT), LAYOUT_MONITOR_OBJ_ID_HEAD_TIME);
	struct tm *label_tm = (struct tm *)time_label->user_data;
	struct tm cur_tm;
	user_time_read(&cur_tm);

	if (cur_tm.tm_min != label_tm->tm_min)
	{
		*label_tm = cur_tm;
		layout_monitor_time_label_display(time_label);
	}
	layout_monitor_timeout_label_display(parent);
}

/***
** 日期: 2022-05-17 14:26
** 作者: leo.liu
** 函数作用：移动侦测图标创建
** 返回参数说明：
***/
#if 1
static void layout_monitor_motion_icon_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(obj, 54, 54);
	lv_obj_align(obj, lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_OBJ_ID_SD), LV_ALIGN_OUT_LEFT_MID, -66, 2);
	lv_obj_set_click(obj, false);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_01_IC_IC_LIST_VISITOR_IMG_PNG);
	if (user_data_get()->motion.saving_fmt == 0)
	{
		img.offset = ROM_UI_01_IC_IC_LIST_VISITOR_IMG_PNG; /* img */
		img.size = ROM_UI_01_IC_IC_LIST_VISITOR_IMG_PNG_SIZE;
	}
	else
	{
		img.offset = ROM_UI_01_IC_IC_LIST_VISITOR_VIDEO_PNG; /* video */
		img.size = ROM_UI_01_IC_IC_LIST_VISITOR_VIDEO_PNG_SIZE;
	}
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
}

static void layout_monitior_auto_icon_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(obj, 54, 54);
	lv_obj_align(obj, lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_OBJ_ID_SD), LV_ALIGN_OUT_LEFT_MID, -4, 2);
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
#endif

static void layout_monitor_sd_icon_display(void)
{
	// lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_HEAD_CONT);
	lv_obj_t *icon = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_SD);
	if (media_sdcard_insert_check() == true)
	{
		static rom_bin_info img_n = rom_bin_info_get(ROM_UI_MONITOR_SD_CARD_PNG);
		lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_n);
		// lv_obj_set_hidden(icon, false);
		// lv_obj_set_state(icon, media_sdcard_full_check() == true ? LV_STATE_CHECKED : LV_STATE_DEFAULT);
	}
	else
	{
		// lv_obj_set_hidden(icon, true);
		static rom_bin_info img_n = rom_bin_info_get(ROM_UI_MONITOR_NO_SD_CARD_PNG);
		lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_n);
	}

	if (video_record_status_get() == true)
	{
		video_record_stop();
		lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT);
		if (parent != NULL)
		{
			lv_obj_t *obj = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_OBJ_ID_REC);
			if (obj != NULL)
			{
				lv_obj_set_state(obj, LV_STATE_DEFAULT);
			}
		}
	}
}

static void layout_monitor_countdown_task(lv_task_t *task)
{
	countdown--;
	lv_label_set_text_fmt((lv_obj_t *)countdown_task->user_data, "%02d", countdown);
	if (video_input_state_get() == false) // wxj 检测到没有视频输入，停止录像
	{
		record_video_close();																	 // 结束录像
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_COUNTDOWN); // hlf
		lv_obj_del(obj);
		obj = NULL;
		lv_task_del(countdown_task);
		countdown_task = NULL;
		countdown = 60;
		button_monitor_record_refresh();
	}
	if (countdown == 0)
	{
		countdown = 60;
		video_record_stop();
		lv_task_del(countdown_task);
		countdown_task = NULL;
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_COUNTDOWN); // hlf
		lv_obj_del(obj);
		button_monitor_record_refresh();
		// layout_montor_rec_btn_up(lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
		// 																			   LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
		// 													  LAYOUT_MONITOR_OBJ_ID_REC));
		// lv_layout_task_create(layout_monitor_delay_goto_task, 1000, LV_TASK_PRIO_MID, NULL);
	}
}
static void layout_monitor_countdown_display()
{
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
	// lv_obj_set_pos(label, 887, 124);
	lv_obj_align(label, NULL, LV_ALIGN_IN_TOP_RIGHT, -84, 104);
	lv_obj_set_size(label, 30, 30);
	lv_obj_set_id(label, LAYOUT_MONITOR_OBJ_ID_COUNTDOWN);
	lv_label_set_text(label, "");
	lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_text_color(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xdd3d3d));
	countdown_task = lv_layout_task_create(layout_monitor_countdown_task, 1000, LV_TASK_PRIO_MID, label);
}

/***
** 日期: 2022-05-17 14:34
** 作者: leo.liu
** 函数作用：sd创建
** 返回参数说明：
***/
static void layout_monitor_sd_icon_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	lv_obj_set_id(obj, LAYOUT_MONITOR_OBJ_ID_SD);
	lv_obj_set_size(obj, 24, 28);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_TOP_RIGHT, -34, 104);
	lv_obj_set_click(obj, false);
}

/***
** 日期: 2022-05-13 10:29
** 作者: leo.liu
** 函数作用：创建顶部显示区域
** 返回参数说明：
***/
static void layout_monitor_head_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, LAYOUT_MONITOR_OBJ_ID_HEAD_CONT);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, 75);
	lv_obj_align(cont, NULL, LV_ALIGN_IN_TOP_MID, 0, 0);
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_60);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x303030));
	lv_obj_set_hidden(cont, true);

	// layout_monitor_channel_label_create(cont); // DOOR1
	// layout_monitor_time_label_create(cont);	   // 2020-05-07 09:19
	layout_monitor_timeout_label_create(cont); // 倒计时

	// layout_monitor_sd_icon_create(cont);
	// layout_monitor_sd_icon_display();

	// layout_monitior_auto_icon_create(cont);

	if ((OWNID == 1) && (user_data_get()->motion.enable == true))
	{
		layout_monitor_motion_icon_create(cont);
	}

	lv_layout_task_create(layout_monitor_timer_task, 1000, LV_TASK_PRIO_MID, cont);
}

/***
** 日期: 2022-05-13 14:17
** 作者: leo.liu
** 函数作用：监控页面的按钮创建基础函数
** 返回参数说明：
***/
lv_obj_t *layout_monitor_btn_base_create(lv_obj_t *parent, int x, int y, int w, int h, const char *text, obj_click_data *click_data, rom_bin_info *img_1, rom_bin_info *img_2, int btn_id)
{
	lv_obj_t *btn_cont = lv_cont_create(parent ? parent : lv_scr_act(), NULL);

	if (btn_id > 0)
	{
		lv_obj_set_id(btn_cont, btn_id);
	}
	lv_obj_set_pos(btn_cont, x, y);
	lv_obj_set_size(btn_cont, w, h);
	lv_obj_set_style_local_bg_opa(btn_cont, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(btn_cont, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x393939));
	lv_obj_set_style_local_bg_color(btn_cont, LV_BTN_PART_MAIN, LV_STATE_PRESSED, lv_color_hex(0x636161));

	lv_obj_t *btn_icon = lv_img_create(btn_cont, NULL);
	lv_obj_set_size(btn_icon, w, h);
	lv_obj_align(btn_icon, btn_cont, LV_ALIGN_CENTER, 0, -12);
	lv_obj_set_auto_realign(btn_icon, false);
	lv_obj_set_style_local_pattern_align(btn_icon, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);

	if (img_1 != NULL)
	{
		lv_obj_set_style_local_pattern_image(btn_icon, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img_1);
	}

	if (img_2 != NULL)
	{
		lv_obj_set_style_local_pattern_image(btn_icon, LV_BTN_PART_MAIN, LV_STATE_CHECKED, img_2);
	}

	if (text != NULL)
	{
		lv_obj_set_style_local_value_font(btn_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(20));
		lv_obj_set_style_local_value_str(btn_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, text);
		lv_obj_set_style_local_value_ofs_y(btn_cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 36);
	}

	if (click_data != NULL)
	{
		obj_click_event_listen(btn_cont, click_data);
	}

	return btn_cont;
}

static void layout_monitor_door_swap_btn_display(void)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_DOOR_SWAP);

	if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
	{
		lv_obj_set_hidden(obj, true);
		return;
	}
	else
	{
		lv_obj_set_hidden(obj, false);
	}
}

/*************************************************************************
 * @brief  阻止此按钮重复点击,所以设置了3秒缓冲
 * @date   2022-09-23 15:44
 * @author xiaoele
 **************************************************************************/
static void layout_monitor_door_swap_btn_task(lv_task_t *task)
{
	lv_obj_t *obj = (lv_obj_t *)task->user_data;
	lv_obj_set_state(obj, LV_STATE_DEFAULT); // hlf
	lv_task_del(task);
}

static void layout_montor_rec_btn_up(lv_obj_t *obj);

void layout_monitor_door_swap_btn_up(lv_obj_t *obj)
{

	// if (layout_monitor_talk_state_get() == true)
	// {
	// 	LOG_WHITE("You're on a call\n");
	// 	return;
	// }
	time_out_delay_cont = 0;
	layout_monitor_talk_enable = false;
	layout_monitor_talk_btn_display();

	MON_ENTER_FLG flg = monitor_enter_mask_get();
	if (flg == MON_ENTER_CALL)
	{
		return;
	}

	video_record_stop();

	lv_obj_t *obj_1 = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_REC);
	lv_obj_set_state(obj_1, LV_STATE_DEFAULT);
	lv_obj_set_state(lv_obj_get_child(obj_1, NULL), LV_STATE_DEFAULT);

	lv_obj_t *count_label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_COUNTDOWN); // hlf
	if (count_label != NULL)
	{
		lv_obj_del(count_label);
		count_label = NULL;
	}
	if (countdown_task != NULL)
	{
		lv_task_del(countdown_task);
		countdown_task = NULL;
		countdown = 60;
	}

	char channel = monitor_channel_get();
	if ((OWNID != 1) && (obj != NULL))
	{
		channel = monitor_channel_get();
		if (channel == MON_CH_DOOR1)
		{
			intercom_cmd_send(1, CMD_SWITCH_DOOR2);
			// monitor_channel_set(MON_CH_DOOR2);
		}
		else if (channel == MON_CH_DOOR2)
		{
			intercom_cmd_send(1, CMD_SWITCH_CCTV1);
			monitor_channel_set(MON_CH_CCTV1);
			layout_monitor_call_when_in_cctv();
		}
		else if (channel == MON_CH_CCTV1)
		{
			intercom_cmd_send(1, CMD_SWITCH_CCTV2);
			monitor_channel_set(MON_CH_CCTV2);
		}
		else if (channel == MON_CH_CCTV2)
		{
			intercom_cmd_send(1, CMD_SWITCH_DOOR1);
			monitor_channel_set(MON_CH_DOOR1);
			layout_monitor_call_when_in_door();
		}
	}
	else if (OWNID == 1)
	{
		if ((channel == MON_CH_DOOR1))
		{
			monitor_channel_set(MON_CH_DOOR2);

			if (user_data_get()->door1_reach_enable)
			{
				close_reach_door1_power();
			}
		}
		else if ((channel == MON_CH_DOOR2))
		{
			monitor_channel_set(MON_CH_CCTV1);
			layout_monitor_call_when_in_cctv();

			if (user_data_get()->door2_reach_enable)
			{
				close_reach_door2_power();
			}
		}
		else if ((channel == MON_CH_CCTV1))
		{
			monitor_channel_set(MON_CH_CCTV2);
		}
		else if ((channel == MON_CH_CCTV2))
		{
			monitor_channel_set(MON_CH_DOOR1);
			layout_monitor_call_when_in_door();
		}
		else
		{
			msg_toast(lang_str_get(OTHER_DEVICE_NOT_FOUND), 2, 0, 0);
			return;
		}
	}

	if ((OWNID == 1) || (obj == NULL))
	{
		layout_monitor_door_swap_btn_display();
		layout_monitor_channel_label_display();
		layout_monitor_talk_btn_display();

		monitor_open(true, 0x03);
	}

	if (obj != NULL)
	{

		lv_obj_set_state(obj, LV_STATE_CHECKED);
		lv_layout_task_create(layout_monitor_door_swap_btn_task, 3000, LV_TASK_PRIO_MID, obj);
	}

	if (user_data_get()->door1_reach_enable || user_data_get()->door2_reach_enable)
	{
		door_open_reach_count = 0;
		lv_layout_task_create(monitor_monitor_open_reach_task, 100, LV_TASK_PRIO_MID, NULL);
	}

	layout_montior_timeout_reset(60);
	adjust_param_reget();

	// fb_gui_layer_rect_fill(0x00, 0, 0, 1024, 600);//hlf
}

/***
** 日期: 2022-05-14 13:52
** 作者: leo.liu
** 函数作用：创建门口机切换按钮
** 返回参数说明：
***/
static void layout_monitor_door_swap_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(layout_monitor_door_swap_btn_up);
	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_MONITOR_SWAP_MONITOR_PNG);
	lv_obj_t *obj = layout_monitor_btn_base_create(parent, 82, 0, 116, 116, lang_str_get(MONITOR_LANGUAGE_SWAP), &click_data, &img1, NULL, LAYOUT_MONITOR_OBJ_ID_DOOR_SWAP);

	layout_monitor_door_swap_btn_display();

	MON_ENTER_FLG flg = monitor_enter_mask_get();
	if (flg == MON_ENTER_CALL)
	{
		lv_obj_set_hidden(obj, true);
	}
}

void layout_monitor_cctv_swap_btn_up(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	layout_monitor_adjust_cont_hide(true);
	MON_ENTER_FLG flg = monitor_enter_mask_get();

	if (flg == MON_ENTER_CALL)
	{
		LOG_RED("MON_ENTER_CALL\n");
		return;
	}

	video_record_stop();
	lv_obj_t *obj_1 = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_REC);
	lv_obj_set_state(obj_1, LV_STATE_DEFAULT); /*解决停止记录了，但是ui还在显示录像问题*/

	MON_CH ch = monitor_channel_get();
	if ((OWNID != 1) && (obj != NULL))
	{
		LOG_WHITE("OWNID is :%d\n", OWNID);

		if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
		{

			monitor_channel_set(ch == MON_CH_CCTV1 ? MON_CH_CCTV2 : MON_CH_CCTV1);
		}

		intercom_cmd_send(1, ch == MON_CH_CCTV1 ? CMD_SWITCH_CCTV2 : CMD_SWITCH_CCTV1);
	}
	else
	{
		LOG_WHITE("OWNID is :%d\n", OWNID);
		if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
		{
			LOG_WHITE("enter mask is cctv\n");
			if (OWNID == 1)
			{

				if (ch == MON_CH_CCTV1)
				{
					monitor_channel_set(MON_CH_CCTV2);
				}
				else
				{
					monitor_channel_set(MON_CH_CCTV1);
				}
			}

			monitor_open(true, 0x03);
			layout_monitor_channel_label_display();
		}
		else
		{
			LOG_WHITE("enter mask is not cctv\n");
			if (OWNID == 1)
			{
				ch = ch == MON_CH_DOOR1 ? MON_CH_CCTV1 : ch == MON_CH_DOOR2 ? MON_CH_CCTV2
													 : ch == MON_CH_CCTV1	? MON_CH_DOOR1
																			: MON_CH_DOOR2;
			}

			monitor_channel_set(ch);
			monitor_open(true, 0x03);

			layout_monitor_door_swap_btn_display();

			layout_monitor_channel_label_display();
			layout_monitor_talk_btn_display();
		}
	}

	layout_montior_timeout_reset(60);
	adjust_param_reget();
}
/***
** 日期: 2022-05-14 13:52
** 作者: leo.liu
** 函数作用：创建CCTV切换按钮
** 返回参数说明：
***/
static void layout_monitor_cctv_swap_btn_create(lv_obj_t *parent)
{

	if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
	{
		static obj_click_data click_data = obj_click_data_up_create(layout_monitor_cctv_swap_btn_up);
		static rom_bin_info img1 = rom_bin_info_get(ROM_UI_MONITOR_SWAP_CCTV_PNG);

		layout_monitor_btn_base_create(parent, 274, 0, 116, 116, lang_str_get(MONITOR_LANGUAGE_SWAP), &click_data, &img1, NULL, LAYOUT_MONITOR_OBJ_ID_CCTV_SWAP);
	}
}

/***
** 日期: 2022-05-14 14:11
** 作者: leo.liu
** 函数作用：通话按钮显示
** 返回参数说明：
***/
static void layout_monitor_talk_btn_display(void)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_TALK);
	MON_CH ch = monitor_channel_get();
	if ((ch == MON_CH_CCTV1) || (ch == MON_CH_CCTV2) || (layout_monitor_talk_state_get() == true))
	{
		/* 正在通话 */
		lv_obj_set_state(obj, LV_STATE_CHECKED);
		lv_obj_set_state(lv_obj_get_child(obj, NULL), LV_STATE_CHECKED);
		LOG_WHITE("ck\n");
		lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LANGUAGE_HANG_UP));
	}
	else
	{
		lv_obj_set_state(obj, LV_STATE_DEFAULT);
		lv_obj_set_state(lv_obj_get_child(obj, NULL), LV_STATE_DEFAULT);
		lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(MONITOR_LANGUAGE_ANSWER));
		LOG_WHITE("def\n");
	}
}

/***
**   日期:2022-06-15 11:59:39
**   作者: leo.liu
**   函数作用：延时才能点击返回按钮任务
**   参数说明:
***/
static void layout_monitor_cancel_delay_click_task(lv_task_t *task_t)
{
	lv_obj_t *obj = (lv_obj_t *)task_t->user_data;
	lv_obj_set_click(obj, true);
	lv_task_del(task_t);
}

static void layout_monitor_talk_btn_up(lv_obj_t *obj)
{
	// layout_monitor_adjust_cont_hide(true);

	if (layout_monitor_talk_state_get() == false)
	{
		layout_monitor_talk_enable = true;
		layout_monitor_talk_btn_display();

		if (ringplay_ing_check() == true)
		{
			ringplay_play_stop();
			int timeout = 1000;
			while (audio_output_buffer_query() != 0)
			{
				usleep(1000);
				if (timeout-- <= 0)
				{
					break;
				}
			}
		}

		/***** 开锁处理 *****/
		MON_CH ch = monitor_channel_get();
		if (OWNID == 1)
		{
			if (ch == MON_CH_DOOR1)
			{
				door_audio_talk(AUDIO_CH_DOOR1);
			}
			else if (ch == MON_CH_DOOR2)
			{
				door_audio_talk(AUDIO_CH_DOOR2);
			}
			intercom_cmd_send(CODE_ALL_ID, CMD_INDOOR_CALL_ANSWER);
		}
		else
		{
			if (ch == MON_CH_DOOR1)
			{
				intercom_cmd_send(CODE_ALL_ID, CMD_DOOR1_AUDIO);
			}
			else if (ch == MON_CH_DOOR2)
			{
				intercom_cmd_send(CODE_ALL_ID, CMD_DOOR2_AUDIO);
			}
			door_audio_talk(AUDIO_CH_INTER);
		}

		monitor_enter_mask_set(MON_ENTER_TALK);

		/*****  通话1sec后才能失能退出按钮 *****/
		lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT);
		obj = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_OBJ_ID_CANCEL);
		lv_obj_set_click(obj, false);
		lv_layout_task_create(layout_monitor_cancel_delay_click_task, 1000, LV_TASK_PRIO_MID, obj);

		layout_montior_timeout_reset(60);
	}
	else
	{
		goto_layout(pLAYOUT(home));
	}
	if (monitor_channel_get() == MON_CH_CCTV1 || monitor_channel_get() == MON_CH_CCTV2) // hlf
	{
		goto_layout(pLAYOUT(home));
	}
}

/***
** 日期: 2022-05-14 13:52
** 作者: leo.liu
** 函数作用：创建通话按钮
** 返回参数说明：
***/
static void layout_monitor_answer_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(layout_monitor_talk_btn_up);
	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_MONITOR_MNT_ACCEPT_PNG);
	static rom_bin_info img2 = rom_bin_info_get(ROM_UI_MONITOR_MNT_HANG_UP_PNG);
	lv_obj_t *obj = layout_monitor_btn_base_create(parent, 278, 0, 116, 116, lang_str_get(MONITOR_LANGUAGE_ANSWER), &click_data, &img1, &img2, LAYOUT_MONITOR_OBJ_ID_TALK);

	// lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0xABABAB));
	// lv_obj_set_style_local_border_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	// lv_obj_set_style_local_border_color(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0xFFFFFF));
	// lv_obj_set_style_local_border_width(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, 4);

	layout_monitor_talk_btn_display();

	if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
	{
		LOG_WHITE("hide answer btn \n");
		lv_obj_set_hidden(obj, true);
	}
}

static void layout_monitor_cancel_btn_up(lv_obj_t *obj)
{
	layout_monitor_adjust_cont_hide(true);
	goto_layout(pLAYOUT(home));
}

/***
** 日期: 2022-05-16 09:35
** 作者: leo.liu
** 函数作用：返回按钮创建
** 返回参数说明：
***/
static void layout_monitor_back_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(layout_monitor_cancel_btn_up);
	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_MONITOR_BACK_PNG);
	lv_obj_t *obj = layout_monitor_btn_base_create(parent, 82, 0, 116, 116, lang_str_get(MONITOR_LANGUAGE_BACK), &click_data, &img1, NULL, LAYOUT_MONITOR_OBJ_ID_CANCEL);

	MON_ENTER_FLG flg = monitor_enter_mask_get();
	if (flg != MON_ENTER_CALL)
	{
		lv_obj_set_hidden(obj, true);
	}
	// if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
	// {
	// 	lv_obj_set_x(obj, 634);
	// }
}

static void unlock_ringa_start_func(int index)
{
	/***** 开启功放 *****/
	tuya_spk_sw_pin_enable(false);
}

static void layout_monitor_unlock_icon_task(lv_task_t *task_t)
{
	layout_monitor_unlock_icon_display();
	if (OWNID != 1)
		layout_monitor_unlock_enable = false; /* 因为分机是通过指令来控制关锁的， 关锁时， 主机没有发出指令 */
	lv_task_del(task_t);
}

void layout_monitor_close_door_task(lv_task_t *task_t)
{
	LOG_WHITE("close that shit door now!\n");
	if (cur_layout_get() != pLAYOUT(monitor))
	{
		goto finish;
	}

	layout_monitor_unlock_enable = false;

	lock_state_ctrl((MON_CH)task_t->user_data, false);
	lv_task_del(task_t);
// tuya_api_open_door_report(false);
finish:
	lv_task_del(task_t);
}

static void unlock_ring_finish_func(int index)
{
	if (layout_monitor_talk_state_get() == false)
	{
		if (video_record_status_get() == false) // hlf
		{
			// 	while(ringplay_ing_check())
			// 	{
			call_ring_to_outdoor_ctrl(AUDIO_CH_CLOSE, false);
			printf("=============================call_ring_to_outdoor_ctrl111111111=======data:%d\n", audio_output_buffer_query());
			// }
		}
		else // wxj 录像时开室内机锁播放铃声会关闭门口机的音频通道，导致录像没声音，铃声结束后需要重新打开
		{
			MON_CH ch = monitor_channel_get();
			if (ch == MON_CH_DOOR1)
			{
				call_ring_to_outdoor_ctrl(AUDIO_CH_DOOR1, true);
			}
			else if (ch == MON_CH_DOOR2)
			{
				call_ring_to_outdoor_ctrl(AUDIO_CH_DOOR2, true);
			}
		}
	}
}

static void unlock_ringa_start_func_2(int index)
{
	MON_CH ch = monitor_channel_get();
	if (OWNID == 1)
	{
		lock_state_ctrl(ch, true);

		if (ch == MON_CH_DOOR1)
		{
			printf("============================MON_CH_DOOR1\n");
			call_ring_to_outdoor_ctrl(AUDIO_CH_DOOR1, true);
		}
		else if (ch == MON_CH_DOOR2)
		{
			call_ring_to_outdoor_ctrl(AUDIO_CH_DOOR2, true);
		}
	}
}
static void layout_monitor_lock_normal_btn_up(lv_obj_t *obj)
{
	layout_monitor_adjust_cont_hide(true);
	// if (video_input_state_get() == false)
	// {
	// 	return;
	// }

	if (layout_monitor_unlock_enable == true)
	{
		// call_ring_to_outdoor_ctrl(AUDIO_CH_DOOR1, true);
		LOG_WHITE("the door is opened \n");
		return;
	}

	layout_monitor_unlock_enable = true;
	layout_monitor_unlock_icon_display();
	lv_layout_task_create(layout_monitor_unlock_icon_task, 3000, LV_TASK_PRIO_MID, NULL);

	MON_CH ch = monitor_channel_get();
	if (OWNID == 1)
	{
		LOG_WHITE("open the door [%d]\n", ch);
		lock_state_ctrl(ch, true);
		// tuya_api_open_door_report(true);
		// LOG_WHITE("report_the_door_open \n");

		if (ch == MON_CH_DOOR1)
		{
			printf("============================MON_CH_DOOR1\n");
			call_ring_to_outdoor_ctrl(AUDIO_CH_DOOR1, true);
			lv_task_t *door1_task = lv_layout_task_create(layout_monitor_close_door_task, user_data_get()->etc.door_1_open_time * 1000, LV_TASK_PRIO_MID, (void *)ch);
			door1_task->clean_lock = 0; /* 防止在开锁后 进入其他界面 直接关锁的问题 */
		}
		else if (ch == MON_CH_DOOR2)
		{
			call_ring_to_outdoor_ctrl(AUDIO_CH_DOOR2, true);
			lv_task_t *door2_task = lv_layout_task_create(layout_monitor_close_door_task, user_data_get()->etc.door_2_open_time * 1000, LV_TASK_PRIO_MID, (void *)ch);
			door2_task->clean_lock = 0; /* 防止在开锁后 进入其他界面 直接关锁的问题 */
		}
	}
	else
	{
		LOG_WHITE("OWNID is not [%d] \n", OWNID);
		LOG_WHITE("send open door %d to id1 \n", ch);
		if (ch == MON_CH_DOOR1)
		{
			intercom_cmd_send(1, CMD_OPEN_DOOR1);
		}
		else
		{
			intercom_cmd_send(1, CMD_OPEN_DOOR2);
		}
	}

	ringplay_play_form_index(UNLOCK_MP3, 100, unlock_ringa_start_func_2, unlock_ring_finish_func, false, 1);
}

/***
** 日期: 2022-05-16 10:06
** 作者: leo.liu
** 函数作用：正常锁
** 返回参数说明：
***/
static void layout_monitor_unlock_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(layout_monitor_lock_normal_btn_up);
	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_MONITOR_KEY_PNG);
	lv_obj_t *obj = layout_monitor_btn_base_create(parent, 836, 0, 116, 116, lang_str_get(MONITOR_LANGUAGE_UNLOCK), &click_data, &img1, NULL, LAYOUT_MONITOR_OBJ_ID_NORMAL_LOCK);

	if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
	{
		LOG_WHITE("hide unlock btn \n");
		lv_obj_set_hidden(obj, true);
	}
}

static void home_gate_close_task(lv_task_t *task)
{
	lv_layout_task_create(layout_monitor_unlock_icon_task, 3000, LV_TASK_PRIO_MID, NULL);
	layout_monitor_indoor_unlock_enable = false;
	gate_unlock_pin_ctrl(false);
	// tuya_api_gate_ctrl_report(false);
	lv_task_del(task);
}

static void layout_monitor_lock_indoor_btn_up(lv_obj_t *obj)
{
	layout_monitor_adjust_cont_hide(true);
	// if (video_input_state_get() == false)
	// {
	// 	return;
	// }

	if (layout_monitor_indoor_unlock_enable == true)
	{
		LOG_WHITE("the door is opened \n");
		return;
	}

	layout_monitor_indoor_unlock_enable = true;
	if (monitor_enter_mask_get() != MON_ENTER_TALK)
		call_ring_to_outdoor_ctrl(AUDIO_CH_CLOSE, false);
	layout_monitor_unlock_icon_display();

	gate_unlock_pin_ctrl(true);
	// tuya_api_gate_ctrl_report(true);

	lv_task_t *task = lv_layout_task_create(home_gate_close_task, user_data_get()->etc.door_1_open_time * 1000, LV_TASK_PRIO_MID, NULL);
	task->clean_lock = 0; /* 防止在开锁后 进入其他界面 导致锁不会关闭的现象出现 */

	ringplay_play_form_index(UNLOCK_MP3, 100, unlock_ringa_start_func, unlock_ring_finish_func, false, 1);
}

/***
** 日期: 2022-05-16 10:06
** 作者: leo.liu
** 函数作用：室内机锁
** 返回参数说明：
***/
static void layout_monitor_indoor_unlock_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(layout_monitor_lock_indoor_btn_up);
	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_MONITOR_GATE_UNLOCK_PNG);
	lv_obj_t *obj = layout_monitor_btn_base_create(parent, 650, 0, 116, 116, lang_str_get(MONITOR_LANGUAGE_UNLOCK), &click_data, &img1, NULL, LAYOUT_MONITOR_OBJ_ID_INDOOR_LOCK);

	if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
	{
		LOG_WHITE("hide unlock btn \n");
		lv_obj_set_hidden(obj, true);
	}
}

static void layout_monitor_mjpeg_snap_task(lv_task_t *task_t)
{
	lv_obj_t *obj = (lv_obj_t *)task_t->user_data;
	int *count = (int *)obj->user_data;
	lv_obj_t *child = lv_obj_get_child(obj, NULL);
	if (mjpeg_encode_status_get() == false)
	{
		LOG_WHITE("set photo btn state to def\n");
		lv_obj_set_state(child, LV_STATE_DEFAULT);
		lv_obj_set_state(obj, LV_STATE_DEFAULT);
		lv_task_del(task_t);
		return;
	}
	else if ((*count) > 20)
	{
		record_jpeg_close();
		LOG_WHITE("set photo btn state to def\n");
		lv_obj_set_state(child, LV_STATE_DEFAULT);
		lv_obj_set_state(obj, LV_STATE_DEFAULT);
		lv_task_del(task_t);
		return;
	}
	(*count)++;
}

/***
**   日期:2022-06-08 11:28:02
**   作者: leo.liu
**   函数作用：监控图纸视频处理
**   参数说明:
***/
static bool layout_monitor_snap_process(int mode)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_OBJ_ID_SNAP);
	lv_obj_t *child = lv_obj_get_child(obj, NULL);
	if (record_jpeg_start(mode) == true)
	{
		if (mode & (REC_MODE_AUTO | REC_MODE_MANUAL))
		{
			LOG_WHITE("set photo btn state to check\n");
			lv_obj_set_state(obj, LV_STATE_CHECKED);
			lv_obj_set_state(child, LV_STATE_CHECKED);
			static int count = 0;
			count = 0;
			obj->user_data = &count;

			lv_layout_task_create(layout_monitor_mjpeg_snap_task, 100, LV_TASK_PRIO_MID, obj);
		}

		return true;
	}
	else
	{

		LOG_RED("record hepg start err...\n");
		return false;
	}
}

static void layout_monitor_snap_btn_up(lv_obj_t *obj)
{
	layout_monitor_adjust_cont_hide(true);
	if (obj->state == LV_STATE_CHECKED || video_input_state_get() == false)
	{
		return;
	}

	layout_monitor_snap_process(REC_MODE_MANUAL);
}

/***
** 日期: 2022-05-16 16:56
** 作者: leo.liu
** 函数作用：抓拍按钮
** 返回参数说明：
***/
static void layout_monitor_photo_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(layout_monitor_snap_btn_up);
	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_MONITOR_SNAP_PNG);
	static rom_bin_info img2 = rom_bin_info_get(ROM_UI_MONITOR_RECORD_PHOTO_PNG);
	lv_obj_t *obj = layout_monitor_btn_base_create(parent, 454, 0, 116, 116, lang_str_get(MONITOR_LANGUAGE_PHOTO), &click_data, &img1, &img2, LAYOUT_MONITOR_OBJ_ID_SNAP);
	// lv_obj_set_style_local_bg_color(obj, LV_BTN_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0xABABAB));
	if (user_data_get()->record_type == 0)
	{
		lv_obj_set_hidden(obj, true);
	}
	if (media_sdcard_insert_check() == false)
	{
		lv_obj_set_hidden(obj, false);
	}

	if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
	{
		lv_obj_set_x(obj, 394);
	}
}

static void button_monitor_record_refresh(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_OBJ_ID_REC);
	lv_obj_t *icon = lv_obj_get_child(obj, NULL);

	if (video_record_status_get() == false)
	{
		LOG_WHITE("def\n");
		lv_obj_set_state(icon, LV_STATE_DEFAULT);
		lv_obj_set_state(obj, LV_STATE_DEFAULT);
	}
	else
	{
		LOG_WHITE("ck\n");
		lv_obj_set_state(icon, LV_STATE_CHECKED);
		lv_obj_set_state(obj, LV_STATE_CHECKED);
	}
}

static void layout_monitor_record_process(int mode)
{

	if (media_sdcard_insert_check() == false)
	{
		msg_toast(lang_str_get(SDCARD_NOT_FOUND), 2, 0, 0);
		return;
	}

	if (ringplay_ing_check() == true)
	{
		ringplay_play_stop();
	}
	if (video_record_status_get() == false)
	{
		record_video_start(mode);			// 开始录像
		layout_monitor_countdown_display(); // hlf
	}
	else
	{
		record_video_close();																	 // 结束录像
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_COUNTDOWN); // hlf
		lv_obj_del(obj);
		obj = NULL;
		lv_task_del(countdown_task);
		countdown_task = NULL;
		countdown = 60;
	}

	button_monitor_record_refresh();
}

static void layout_montor_rec_btn_up(lv_obj_t *obj)
{
	layout_monitor_adjust_cont_hide(true);
	if (video_input_state_get() == false)
	{
		return;
	}
	layout_monitor_record_process(REC_MODE_MANUAL);
}
/***
** 日期: 2022-05-16 16:56
** 作者: leo.liu
** 函数作用：录制按钮
** 返回参数说明：
***/
static void layout_monitor_rec_btn_create(lv_obj_t *parent)
{
	static obj_click_data click_data = obj_click_data_up_create(layout_montor_rec_btn_up);
	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_MONITOR_RECORD_OFF_PNG);
	static rom_bin_info img2 = rom_bin_info_get(ROM_UI_MONITOR_RECORD_VIDEO_PNG);
	lv_obj_t *obj = layout_monitor_btn_base_create(parent, 464, 0, 116, 116, lang_str_get(MONITOR_LANGUAGE_RECORD), &click_data, &img1, &img2, LAYOUT_MONITOR_OBJ_ID_REC);

	if (user_data_get()->record_type == 1)
	{
		lv_obj_set_hidden(obj, true);
	}
	if (media_sdcard_insert_check() == false)
	{
		lv_obj_set_hidden(obj, true);
	}

	if (monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
	{
		lv_obj_set_x(obj, 514);
	}
}

/***
** 日期: 2022-05-16 17:36
** 作者: leo.liu
** 函数作用：开锁图标显示
** 返回参数说明：
***/
static void layout_monitor_unlock_icon_display(void)
{
	if (cur_layout_get() != pLAYOUT(monitor))
	{
		return;
	}
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_UNLOCK_ICON);
	if (lv_obj_get_hidden(obj) == true)
	{
		lv_obj_set_hidden(obj, false);
		layout_monitor_refresh_2();
	}
	else
	{
		lv_obj_set_hidden(obj, true);
		layout_monitor_refresh_1();
	}
}

static void layout_monitor_unlock_icon_create(void)
{
	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_MONITOR_DOOR_PNG);
	lv_obj_t *obj = layout_monitor_btn_base_create(NULL, 437, 225, 150, 150, NULL, NULL, NULL, NULL, LAYOUT_MONITOR_OBJ_ID_UNLOCK_ICON);

	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img1);
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_obj_get_width(obj) / 2);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_30);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));
	lv_obj_align(obj, NULL, LV_ALIGN_CENTER, 0, 0);

	lv_obj_set_hidden(obj, true);
}

static lv_obj_t *layout_monitor_normal_btn_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, 120);
	lv_obj_align(cont, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -36);
	return cont;
}

/***
** 日期: 2022-05-17 09:22
** 作者: leo.liu
** 函数作用：将隐藏其他容器，显示btn需要的容器
** 返回参数说明：
***/
static void layout_montior_normal_cont_visiable(void)
{
	lv_obj_t *normal = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT);
	lv_obj_t *adj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_ADJ_CONT);
	lv_obj_t *vol = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_VOL_CONT);
	if ((normal && adj && vol) && (lv_obj_get_hidden(normal) == true))
	{

		fb_gui_layer_rect_fill(0x00, lv_obj_get_x(normal), lv_obj_get_y(normal), lv_obj_get_width(normal), lv_obj_get_height(normal));
		lv_obj_set_hidden(normal, false);
		lv_obj_set_hidden(adj, true);
		lv_obj_set_hidden(vol, true);
		layout_monitor_refresh_1();
	}
}

/*************************************************************************
 * @brief  显示/隐藏调整窗口
 * @date   2022-11-18 08:15
 * @author xiaoele
 **************************************************************************/
static void layout_monitor_adjust_cont_hide(bool hide)
{

	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_ADJUST_CONT_ID);
	lv_obj_t *adj_rst = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_ADJUST_RESET_ID);
	lv_obj_t *adj_set = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_ADJUST_BTN_ID);
	if (cont == NULL)
	{
		LOG_RED("cont not found!\n");
		return;
	}

	lv_obj_set_hidden(cont, hide);	  /* 调整的窗口 */
	lv_obj_set_hidden(adj_rst, hide); /* 参数重置按钮 */
	lv_obj_set_state(adj_set, hide ? LV_STATE_DEFAULT : LV_STATE_CHECKED);
}

static lv_obj_t *layout_monitor_adjust_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, LAYOUT_MONITOR_ADJUST_CONT_ID);
	lv_obj_set_pos(cont, 640, 75);
	lv_obj_set_size(cont, 384, 330);

	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_70);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x404040));

	lv_obj_set_hidden(cont, true);
	return cont;
}

static void layout_monitor_slider_event(lv_obj_t *obj, lv_event_t event)
{
	lv_obj_t *parent = lv_obj_get_parent(obj);
	lv_obj_t *label = NULL;
	switch (event)
	{
	case LV_EVENT_VALUE_CHANGED:

		/* 根据slider的ID获取对应的label */
		switch (obj->obj_id)
		{
		case LAYOUT_MONITOR_SLIDER_VOICE_ID:
			label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_VOICE_LABEL_ID);
			break;
		case LAYOUT_MONITOR_SLIDER_MIC_ID:
			label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_MIC_LABEL_ID);
			break;
		case LAYOUT_MONITOR_SLIDER_BRIGHT_ID:
			label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_BRIGHT_LABEL_ID);
			display_bright_adj(lv_slider_get_value(obj), INVALID_FORMAT);
			break;
		case LAYOUT_MONITOR_SLIDER_COLOR_ID:
			label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_COLOR_LABEL_ID);
			display_color_adj(lv_slider_get_value(obj), INVALID_FORMAT);
			break;
		case LAYOUT_MONITOR_SLIDER_CONTRAST_ID:
			label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_CONTRAST_LABEL_ID);
			display_const_adj(lv_slider_get_value(obj), INVALID_FORMAT);
			break;
		default:
			break;
		}

		/* 改变label的值 */
		lv_label_set_text_fmt(label, "%d", lv_slider_get_value(obj));
		break;
	case LV_EVENT_RELEASED:

		switch (obj->obj_id)
		{
		case LAYOUT_MONITOR_SLIDER_VOICE_ID:
			user_data_get()->audio.door_ring_volume = lv_slider_get_value(obj);
			ring_output_gpio_ctrl_volume(lv_slider_get_value(obj));
			break;
		case LAYOUT_MONITOR_SLIDER_MIC_ID:
			user_data_get()->audio.door_talk_volume = lv_slider_get_value(obj);
			talk_output_gpio_ctrl_volume(lv_slider_get_value(obj));
			break;
		case LAYOUT_MONITOR_SLIDER_BRIGHT_ID:
			monitor_display_brightness_vol_set(lv_slider_get_value(obj));
			break;
		case LAYOUT_MONITOR_SLIDER_COLOR_ID:
			monitor_display_color_vol_set(lv_slider_get_value(obj));
			break;
		case LAYOUT_MONITOR_SLIDER_CONTRAST_ID:
			monitor_display_cont_vol_set(lv_slider_get_value(obj));
			break;
		default:
			break;
		}
		/* 保存数据 */
		user_data_save();
		label = NULL;
		break;
	case LV_EVENT_DEFOCUSED:
		if (obj->obj_id == LAYOUT_MONITOR_OBJ_ID_ADJ_CONT)
		{
			LOG_WHITE("LV_EVENT_DEFOCUSED\n\r");
		}
	default:
		break;
	}
}

static void layout_monitor_slider_base_create(lv_obj_t *parent, int x, int y, int max, int id, int value, rom_bin_info *png)
{

	lv_obj_t *png_obj = lv_obj_create(parent, NULL);
	lv_obj_set_size(png_obj, 44, 44);
	lv_obj_set_pos(png_obj, x + 8, y);
	lv_obj_set_style_local_pattern_image(png_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, png);
	lv_obj_set_style_local_pattern_align(png_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);

	lv_obj_t *slider = lv_slider_create(parent, NULL);
	lv_obj_set_id(slider, id);
	lv_obj_set_size(slider, 256, 16);
	lv_obj_align(slider, png_obj, LV_ALIGN_OUT_RIGHT_MID, 16, 0);
	lv_slider_set_range(slider, 0, max);
	lv_slider_set_value(slider, value, false);
	lv_obj_set_style_local_bg_opa(slider, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(slider, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0xAAAAAA));

	lv_obj_set_event_cb(slider, layout_monitor_slider_event);

	lv_obj_t *text = lv_label_create(parent, NULL);
	lv_label_set_long_mode(text, LV_LABEL_LONG_CROP);
	lv_label_set_align(text, LV_LABEL_ALIGN_CENTER);
	lv_obj_set_id(text, id + 1);
	lv_obj_set_size(text, 35, 35);
	lv_obj_align(text, slider, LV_ALIGN_OUT_RIGHT_MID, 20, 0);
	lv_label_set_text_fmt(text, "%d", lv_slider_get_value(slider));
}

/***
** 日期: 2022-05-06 13:58
** 作者: leo.liu
** 函数作用：进度条调整
** 返回参数说明：flg:0x01 亮度，flg = 0x02 对比度，flg 0x03色度
***/
void layout_monitor_adj_bar_base_create(lv_obj_t *parent, int x, int w, int y, int max, obj_click_data *left_click, obj_click_data *right_click, int bar_id, int vol, char flg)
{
	/***** bar *****/
	lv_obj_t *bar = lv_bar_create(parent ? parent : lv_scr_act(), NULL);
	lv_obj_set_id(bar, bar_id);
	lv_obj_set_pos(bar, x, y + 22);
	lv_obj_set_size(bar, w, 8);
	lv_bar_set_range(bar, 0, max);
	lv_bar_set_value(bar, vol, false);

	lv_obj_set_style_local_bg_opa(bar, LV_BAR_PART_BG, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(bar, LV_BAR_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0x666666));
	lv_obj_set_style_local_bg_color(bar, LV_BAR_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0x0096ff));

	/***** btn *****/
	lv_obj_t *left_obj = lv_obj_create(parent ? parent : lv_scr_act(), NULL);
	lv_obj_set_pos(left_obj, x - 60, y);
	lv_obj_set_size(left_obj, 54, 54);
	static rom_bin_info left_img = rom_bin_info_get(ROM_UI_VOL_SUB_PNG);
	lv_obj_set_style_local_pattern_image(left_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &left_img);
	obj_click_event_listen(left_obj, left_click);

	lv_obj_t *right_obj = lv_obj_create(parent ? parent : lv_scr_act(), left_obj);
	lv_obj_set_x(right_obj, x + w);
	static rom_bin_info right_img = rom_bin_info_get(ROM_UI_VOL_ADD_PNG);
	lv_obj_set_style_local_pattern_image(right_obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &right_img);
	obj_click_event_listen(right_obj, right_click);

	/***** label *****/
	lv_obj_t *label = lv_label_create(parent ? parent : lv_scr_act(), NULL);
	lv_obj_set_id(label, bar_id + 1);
	lv_obj_set_style_local_text_font(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_label_set_text_fmt(label, "%02d", vol);
	lv_obj_align(label, left_obj, LV_ALIGN_IN_LEFT_MID, -40, 0);
	lv_obj_set_auto_realign(label, true);

	/*****  icon *****/
	lv_obj_t *icon = lv_obj_create(parent ? parent : lv_scr_act(), NULL);
	lv_obj_set_click(icon, false);
	lv_obj_set_size(icon, 54, 54);
	lv_obj_align(icon, left_obj, LV_ALIGN_IN_LEFT_MID, -120, 0);

	if (flg)
	{
		static rom_bin_info bri_img = rom_bin_info_get(ROM_UI_71_BRIGHTNESS_PNG);
		static rom_bin_info cont_img = rom_bin_info_get(ROM_UI_72_CONTRASST_PNG);
		static rom_bin_info color_img = rom_bin_info_get(ROM_UI_73_SATURATION_PNG);
		lv_obj_set_style_local_pattern_image(icon, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, flg == 0x01 ? &bri_img : flg == 0x02 ? &cont_img
																															: &color_img);
	}
}

/***
** 日期: 2022-05-17 09:12
** 作者: leo.liu
** 函数作用：恢复调整
** 返回参数说明：
***/
static void layout_monitor_adj_reset_up(lv_obj_t *obj)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_ADJUST_CONT_ID);

	int voice = user_data_get()->audio.door_ring_volume;
	int mic = user_data_get()->audio.door_talk_volume;
	int brightness = monitor_display_brightness_vol_get();
	int cost = monitor_display_cont_vol_get();
	int color = monitor_display_color_vol_get();

	if (voice != 2)
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_VOICE_ID);
		lv_obj_t *label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_VOICE_LABEL_ID);

		lv_slider_set_value(obj, 2, true);
		lv_label_set_text(label, "2");
		user_data_get()->audio.door_ring_volume = 2;
	}

	if (mic != 2)
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_MIC_ID);
		lv_obj_t *label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_MIC_LABEL_ID);

		lv_slider_set_value(obj, 2, true);
		lv_label_set_text(label, "2");
		user_data_get()->audio.door_talk_volume = 2;
	}

	if (brightness != 10)
	{
		lv_obj_t *bar = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_BRIGHT_ID);
		lv_obj_t *label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_BRIGHT_LABEL_ID);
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
		lv_obj_t *bar = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_CONTRAST_ID);
		lv_obj_t *label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_CONTRAST_LABEL_ID);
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
		lv_obj_t *bar = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_COLOR_ID);
		lv_obj_t *label = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_SLIDER_COLOR_LABEL_ID);
		if (bar && label)
		{
			int vol = 10;
			lv_bar_set_value(bar, vol, true);
			lv_label_set_text_fmt(label, "%d", vol);
			monitor_display_color_vol_set(vol);
			display_color_adj(vol, INVALID_FORMAT);
		}
	}

	user_data_save();
}

static void layout_monitor_adj_reset_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(layout_monitor_adj_reset_up);
	static rom_bin_info png = rom_bin_info_get(ROM_UI_MONITOR_REFRESH_PNG);

	lv_obj_t *btn = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(btn, LAYOUT_MONITOR_ADJUST_RESET_ID);
	lv_obj_set_size(btn, 54, 54);
	lv_obj_align(btn, lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_ADJUST_BTN_ID), LV_ALIGN_OUT_RIGHT_MID, 8, 0);
	lv_obj_set_style_local_pattern_image(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &png);

	obj_click_event_listen(btn, &click_data);
	lv_obj_set_hidden(btn, true);
}

/*************************************************************************
 * @brief  调整参数按钮执行的函数，根据状态 显示/隐藏那五个滑块
 * @date   2022-09-02 14:11
 * @author xiaoele
 **************************************************************************/
static void layout_adjust_cont_show_ctrl_btn_click_up(lv_obj_t *obj)
{
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_ADJUST_CONT_ID);

	/*
	TODO 重新获取当前频道的视屏参数

	monitor_display_brightness_vol_get
	monitor_display_cont_vol_get
	monitor_display_color_vol_get

	然后更新到滑块上

	*/
	if (lv_obj_get_hidden(cont) == true)
	{
		layout_monitor_adjust_cont_hide(false);
	}
	else
	{
		layout_monitor_adjust_cont_hide(true);
	}
}

static void layout_adjust_cont_show_ctrl_btn(void)
{
	lv_obj_t *head = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_HEAD_CONT);

	lv_obj_t *btn = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(btn, LAYOUT_MONITOR_ADJUST_BTN_ID);
	lv_obj_set_size(btn, 54, 54);
	lv_obj_align(btn, head, LV_ALIGN_CENTER, 155, 4);
	lv_obj_set_hidden(btn, true);

	static rom_bin_info png_show = rom_bin_info_get(ROM_UI_MONITOR_SETTING_PNG);
	static obj_click_data click_data = obj_click_data_up_create(layout_adjust_cont_show_ctrl_btn_click_up);
	obj_click_event_listen(btn, &click_data);

	lv_obj_set_style_local_pattern_image(btn, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &png_show);
}

static void layout_monitor_slider_voice_create(lv_obj_t *parent)
{
	static rom_bin_info png = rom_bin_info_get(ROM_UI_MONITOR_VOICE_PNG);
	layout_monitor_slider_base_create(parent, 0, 12, 4, LAYOUT_MONITOR_SLIDER_VOICE_ID, user_data_get()->audio.door_ring_volume, &png);
}

static void layout_monitor_slider_mic_create(lv_obj_t *parent)
{
	static rom_bin_info png = rom_bin_info_get(ROM_UI_MONITOR_MIC_PNG);
	layout_monitor_slider_base_create(parent, 0, 70, 4, LAYOUT_MONITOR_SLIDER_MIC_ID, user_data_get()->audio.door_talk_volume, &png);
}

static void layout_monitor_slider_bright_create(lv_obj_t *parent)
{
	static rom_bin_info png = rom_bin_info_get(ROM_UI_MONITOR_BRIGHT_PNG);
	layout_monitor_slider_base_create(parent, 0, 136, 20, LAYOUT_MONITOR_SLIDER_BRIGHT_ID, monitor_display_brightness_vol_get(), &png);
}

static void layout_monitor_slider_contrast_create(lv_obj_t *parent)
{
	static rom_bin_info png = rom_bin_info_get(ROM_UI_MONITOR_CONTRAST_PNG);
	layout_monitor_slider_base_create(parent, 0, 202, 20, LAYOUT_MONITOR_SLIDER_CONTRAST_ID, monitor_display_cont_vol_get(), &png);
}

static void layout_monitor_slider_color_create(lv_obj_t *parent)
{
	static rom_bin_info png = rom_bin_info_get(ROM_UI_MONITOR_COLOR_PNG);
	layout_monitor_slider_base_create(parent, 0, 268, 20, LAYOUT_MONITOR_SLIDER_COLOR_ID, monitor_display_color_vol_get(), &png);
}

/***
** 日期: 2022-04-28 09:53
** 作者: leo.liu
** 函数作用：监控被按下执行的回调函数
** 返回参数说明：
***/
void layout_monitor_click_down_func(lv_obj_t *obj)
{
	//***** 控制声音流向 *****/
	touch_sound_play(ringplay_keysound_start_default_func, NULL);
}

static void monitor_call_snap_delay_task(lv_task_t *task)
{
	if (video_input_state_get() == false)
		return;

	int mode = REC_MODE_TUYA_CALL;
	if (user_data_get()->auto_record_mode != 0)
		mode = REC_MODE_TUYA_CALL | REC_MODE_AUTO;

	if (layout_monitor_snap_process(mode) == false)
	{
		LOG_RED("monitor snap false\n");
		return;
	}

	lv_task_del(task);
	layout_monitor_call_snap_task = NULL;
}

/***
**   日期:2022-06-08 11:09:15
**   作者: leo.liu
**   函数作用：call机参考任务
**   参数说明:
***/
static void monitor_call_record_delay_task(lv_task_t *task)
{
	if (ringplay_ing_check() == true)
		return;
	if (video_input_state_get() == false)
		return;

	LOG_CYAN("record delay task running\n");

	/* 自动录像是否开启 */
	if (user_data_get()->auto_record_mode != 0)
	{
		LOG_CYAN("auto record mode is [%s] \n", user_data_get()->auto_record_mode == 1 ? "video" : "photo");
		if ((media_sdcard_insert_check() == true) && (user_data_get()->auto_record_mode == 1))
		{
			if (video_record_status_get() == false)
			{
				layout_monitor_record_process(REC_MODE_AUTO);
			}
		}
	}

	/* 是否为留言模式 */
	if (user_data_get()->home_mode == 1 || no_one_answer_flg == true)
	{
		if (media_sdcard_insert_check() == true)
		{
			if (video_record_status_get() == false)
			{
				layout_monitor_record_process(REC_MODE_AUTO);
			}
		}
	}

	no_one_answer_flg = false;

	// if(layout_monitor_snap_process(mode) == false)
	// {
	// 	LOG_RED("monitor snap false\n");
	// 	return ;
	// }

	lv_task_del(task);
	layout_monitor_call_record_task = NULL;
}

static void monitor_call_busy_task(lv_task_t *task)
{
	intercom_busy_ack_mask_set(0x00);
	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY_NORMAL);
}

static void monitor_screen_click_event(lv_obj_t *obj)
{
	layout_monitor_adjust_cont_hide(true);
}

static unsigned long long frist_down = 0;
static unsigned long long end_down = 0;
static bool call_flag = false;
extern bool call_flag_get();
extern void call_flag_set(bool flag);
static void layout_monitor_button_func(unsigned int key)
{
	end_down = user_timestamp_us_get();
	if (key == KEY_1 && (end_down - frist_down) > 500)
	{
		MON_ENTER_FLG flg = monitor_enter_mask_get();
		if (call_flag || call_flag_get())
		{
			goto_layout(pLAYOUT(home));
		}
		else
		{
			video_display_preview_enable(false); // 防止花屏
			lv_obj_invalidate(lv_scr_act());
			ak_sleep_ms(20);
			layout_monitor_door_swap_btn_up(lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
																							  LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
																	 LAYOUT_MONITOR_OBJ_ID_DOOR_SWAP));
		}
		frist_down = end_down;
	}
	if (key == KEY_3 && (end_down - frist_down) > 500)
	{
		if (video_input_state_get() == false)
		{
			return;
		}
		if (user_data_get()->record_type == 0 && media_sdcard_insert_check() == true)
		{
			layout_montor_rec_btn_up(lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
																					   LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
															  LAYOUT_MONITOR_OBJ_ID_REC));
		}
		else
		{
			layout_monitor_snap_btn_up(lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
																						 LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
																LAYOUT_MONITOR_OBJ_ID_SNAP));
		}
		frist_down = end_down;
	}
	if (key == KEY_2 && (end_down - frist_down) > 500)
	{
		layout_monitor_talk_btn_up(lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
																					 LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
															LAYOUT_MONITOR_OBJ_ID_TALK));
		frist_down = end_down;
	}
	if (key == KEY_4 && (monitor_channel_get() != MON_CH_CCTV1 && monitor_channel_get() != MON_CH_CCTV2) && (end_down - frist_down) > 500)
	{
		layout_monitor_lock_indoor_btn_up(lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
																							LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
																   LAYOUT_MONITOR_OBJ_ID_INDOOR_LOCK));
		frist_down = end_down;
	}
	if (key == KEY_5 && (monitor_channel_get() != MON_CH_CCTV1 && monitor_channel_get() != MON_CH_CCTV2) && (end_down - frist_down) > 500)
	{
		layout_monitor_lock_normal_btn_up(lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
																							LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
																   LAYOUT_MONITOR_OBJ_ID_NORMAL_LOCK));
		frist_down = end_down;
	}
	standby_timer_close();
}

static void LAYOUT_ENTER_FUNC(monitor)
{
	LOG_WHITE("enter\n");
	// backlight_enable(true);
	// fb_gui_layer_rect_fill(0x00, 0, 0, 1024, 600);
	video_display_preview_enable(true);
	// video_input_skip_frame_count_set(15);

	layout_intercom_call_mask_set(0x00);
	layout_monitor_refresh_1();

	/***** 通话状态置位 *****/
	layout_monitor_talk_enable = false;
	layout_monitor_unlock_enable = false;
	layout_monitor_indoor_unlock_enable = false;

	standby_timer_close();

	layout_monitor_channel_label_create(lv_scr_act());
	layout_monitor_time_label_create(lv_scr_act());
	layout_monitor_countdown_label_create(lv_scr_act());
	layout_monitor_sd_icon_create(lv_scr_act());
	layout_monitor_sd_icon_display();
	layout_monitor_head_cont_create();
	// sd_card_display();

	lv_obj_t *cont = layout_monitor_normal_btn_cont_create();
	layout_monitor_cctv_swap_btn_create(cont);
	layout_monitor_photo_btn_create(cont);
	layout_monitor_rec_btn_create(cont);
	layout_monitor_answer_btn_create(cont);
	layout_monitor_unlock_btn_create(cont);
	layout_monitor_indoor_unlock_btn_create(cont);

	layout_monitor_back_btn_create(cont);
	layout_monitor_door_swap_btn_create(cont);

	layout_monitor_unlock_icon_create();

	lv_obj_t *adjust_cont = layout_monitor_adjust_cont_create();
	layout_monitor_slider_voice_create(adjust_cont);
	layout_monitor_slider_mic_create(adjust_cont);
	layout_monitor_slider_bright_create(adjust_cont);
	layout_monitor_slider_contrast_create(adjust_cont);
	layout_monitor_slider_color_create(adjust_cont);

	layout_adjust_cont_show_ctrl_btn(); // 显示/隐藏调整窗口
	layout_monitor_adj_reset_create();	// 参数重置
	adjust_param_reget();

	/***** 开启监控 *****/
	monitor_open(true, 0x03);

	layout_door1_call_callback_register(layout_monitor_door1_call_func);
	layout_door2_call_callback_register(layout_monitor_door2_call_func);

	layout_button_callback_register(layout_monitor_button_func);

	layout_sd_state_callback_register(layout_monitor_sd_icon_display);
	lv_obj_click_down_callback_register(layout_monitor_click_down_func);
	lv_screen_click_up_callback_register(monitor_screen_click_event);

	audio_input_capture_enable(true);

	if (monitor_enter_mask_get() == MON_ENTER_CALL)
	{
		layout_monitor_call_record_task = lv_layout_task_create(monitor_call_record_delay_task, 500, LV_TASK_PRIO_MID, NULL);
		layout_monitor_call_snap_task = lv_layout_task_create(monitor_call_snap_delay_task, 500, LV_TASK_PRIO_MID, NULL);
	}

	lv_layout_task_create(monitor_call_busy_task, 30 * 1000, LV_TASK_PRIO_MID, NULL);
	backlight_enable(true);
}

static void LAYOUT_QUIT_FUNC(monitor)
{
	LOG_WHITE("quit\n");
	/*删除定时器任务*/
	call_flag = false;
	call_flag_set(false);
	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY_NORMAL);

	ringplay_play_stop(); /* tuya接听，室内机退出monitor铃声停止 */
	call_ring_to_outdoor_ctrl(AUDIO_CH_CLOSE, false);

	// hlf: 防止录像未停止退出再进来导致死机
	if (user_data_get()->record_type == 0 && video_record_status_get() == true)
	{
		layout_montor_rec_btn_up(lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
																				   LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
														  LAYOUT_MONITOR_OBJ_ID_REC));
	}
	lv_task_clean();

	/* 数据重置 */
	time_out_delay_cont = 0;
	monitor_time_out = 60;
	no_one_answer_flg = false;

	layout_door1_call_callback_register(layout_door1_call_default);
	layout_door2_call_callback_register(layout_door2_call_default);
	lv_obj_click_down_callback_register(layout_obj_click_down_func);
	lv_screen_click_up_callback_register(NULL);
	layout_sd_state_callback_register(NULL);

	audio_input_capture_enable(false);
	record_jpeg_close();
	record_video_close();
	standby_timer_restart(true);
	// monitor_unlcok_close();  /* 由关锁的任务自己关锁 */
	video_display_preview_enable(false);
	video_input_skip_frame_count_set(1000);
	fb_gui_layer_rect_fill(0x00, 0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	screen_force_refresh();

	layout_monitor_call_record_task = NULL;
	if (countdown_task != NULL)
	{
		lv_task_del(countdown_task);
		countdown_task = NULL;
		countdown = 60;
	}

	/*BUTTON*/
	layout_button_callback_register(NULL);
	countdown = 60; // 倒计时
	frist_down = 0;
	end_down = 0;

	MON_ENTER_FLG flg = monitor_enter_mask_get();
	if ((flg == MON_ENTER_MANUAL_DOOR) || (flg == MON_ENTER_MANUAL_CCTV))
	{
		door_audio_talk(AUDIO_CH_CLOSE);
		monitor_close();

		intercom_data_busy_enbale(false);
		monitor_enter_mask_set(MON_ENTER_NONE);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
	}
	else if (flg == MON_ENTER_CALL)
	{
		door_audio_talk(AUDIO_CH_CLOSE);

		intercom_data_busy_enbale(true);

		if (OWNID == 1)
		{
			MON_CH ch = monitor_channel_get();
			if (ch == MON_CH_DOOR1) // wxj 退出监控会关闭主机到分机的音频通道，导致分机录像没声音，所以在这里打开一下
			{
				intercom_audio_enable(AUDIO_CH_DOOR1);
			}
			else if (ch == MON_CH_DOOR2)
			{
				intercom_audio_enable(AUDIO_CH_DOOR2);
			}

			unsigned int mask = layout_intercom_call_mask_get();
			LOG_WHITE("enter call quit mask:%x \n", mask);
			mask &= 0x0E;
			layout_intercom_call_mask_set(mask);

			if ((mask & 0x0F) == 0x00 && (tuya_api_app_preview_check() == false))
			{
				monitor_close();
				monitor_enter_mask_set(MON_ENTER_NONE);
				intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
			}
			else
			{
				intercom_busy_ack_mask_set(0x00);
				intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY_ACK);
			}
		}
		else
		{
			intercom_busy_ack_mask_set(0x00);
			intercom_cmd_send(1, CMD_DOOR_CALL_QUIT);
			ak_sleep_ms(100);
			intercom_cmd_send(1, CMD_DOOR_CALL_QUIT); // wxj 这里有概率丢包，多发一次

			intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY_ACK);
		}
	}
	else if (flg == MON_ENTER_TALK)
	{

		intercom_data_busy_enbale(true);
		if (layout_monitor_talk_state_get() == true)
		{
			monitor_close();
			door_audio_talk(AUDIO_CH_CLOSE);
			monitor_enter_mask_set(MON_ENTER_NONE);
			intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
		}
	}
}

/***
** 日期: 2022-05-21 08:12
** 作者: leo.liu
** 函数作用：门口机铃声开始
** 返回参数说明：
***/
static void layout_monitor_ringplay_doorcall_start_func(int index)
{
	MON_CH ch = monitor_channel_get();
	call_ring_to_outdoor_ctrl(ch == MON_CH_DOOR1 ? AUDIO_CH_DOOR1 : AUDIO_CH_DOOR2, true);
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
static void layout_monitor_ringplay_doorcall_finish_func(int index)
{
	call_ring_to_outdoor_ctrl(AUDIO_CH_CLOSE, false);
}

/***
**   日期:2022-06-15 17:11:41
**   作者: leo.liu
**   函数作用：重置监控时间
**   参数说明:
***/
static void layout_montior_timeout_reset(int timeout)
{
	LOG_WHITE("time out set :%d\n", timeout);
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_HEAD_CONT);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, LAYOUT_MONITOR_OBJ_ID_HEAD_TIMEOUT);
	int *ptimeout = (int *)obj->user_data;
	*ptimeout = timeout;
}

// hlf
static lv_obj_t *disable_key_display(int x, unsigned int id)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(obj, 116, 116);
	lv_obj_set_pos(obj, x, 444);
	lv_obj_set_id(obj, id);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_90);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x272727));

	return obj;
}

static void layout_monitor_call_when_in_cctv(void)
{
	// disable_key_display(334, LAYOUT_MONITOR_OBJ_ID_DISABLE_ANSWER);
	disable_key_display(650, LAYOUT_MONITOR_OBJ_ID_DISABLE_GATE);
	disable_key_display(836, LAYOUT_MONITOR_OBJ_ID_DISABLE_DOOR);

	lv_obj_t *obj = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
																	  LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
											 LAYOUT_MONITOR_OBJ_ID_TALK);
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LANGUAGE_HANG_UP));
}

static void layout_monitor_call_when_in_door(void)
{
	// lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_DISABLE_ANSWER));
	lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_DISABLE_GATE));
	lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_DISABLE_DOOR));
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(),
																	  LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT),
											 LAYOUT_MONITOR_OBJ_ID_TALK);
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(MONITOR_LANGUAGE_ANSWER));
}

/***
** 日期: 2022-05-16 17:30
** 作者: leo.liu
** 函数作用：监控页内call
** 返回参数说明：
***/
static void layout_monitor_door1_call_func(void)
{
	call_flag = true;
	video_record_stop();
	button_monitor_record_refresh();
	open_reach_door1_power(); // hlf:24/10/30
	MON_CH cur_ch = monitor_channel_get();
	if (cur_ch != MON_CH_DOOR1)
	{
		video_display_preview_enable(false); // 防止花屏
		lv_obj_invalidate(lv_scr_act());
		ak_sleep_ms(20);
	}

	if (countdown_task != NULL)
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_COUNTDOWN); // hlf
		lv_obj_del(obj);
		obj = NULL;
		lv_task_del(countdown_task);
		countdown_task = NULL;
		countdown = 60;
	}

	// MON_CH cur_ch = monitor_channel_get();
	LOG_WHITE("door 1 call when in channel [%d]\n", cur_ch);
	if (monitor_channel_get() >= 3)
	{
		LOG_WHITE("door call while in CCTV\n");
		layout_monitor_call_when_in_door();
	}

	if (OWNID == 1)
	{
		if (monitor_enter_mask_get() == MON_ENTER_MANUAL_DOOR || monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
		{
			intercom_cmd_send(CODE_ALL_ID, CMD_DOOR1_CALL);
		}
		else if (monitor_enter_mask_get() == MON_ENTER_CALL)
		{
			intercom_cmd_send(CODE_ALL_ID, CMD_INDOOR1_CALL);
		}
	}

	MON_CH ch = monitor_channel_get();
	monitor_channel_set(MON_CH_DOOR1);
	monitor_enter_mask_set(layout_monitor_talk_state_get() == false ? MON_ENTER_CALL : MON_ENTER_TALK);
	if (ch != MON_CH_DOOR1)
	{
		// video_record_stop();
		lv_obj_t *obj_1 = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_REC);
		lv_obj_set_state(obj_1, LV_STATE_DEFAULT);

		// layout_montior_normal_cont_visiable();//hlf//

		layout_monitor_door_swap_btn_display();
		layout_monitor_channel_label_display();
		layout_monitor_talk_btn_display();

		layout_monitor_time_label_display(NULL);
		monitor_open(true, 0x03);
		if (layout_monitor_talk_state_get() == true)
		{
			door_audio_talk(AUDIO_CH_DOOR1);
		}

		if (user_data_get()->door1_reach_enable || user_data_get()->door2_reach_enable)
		{
			door_open_reach_count = 0;
			lv_layout_task_create(monitor_monitor_open_reach_task, 100, LV_TASK_PRIO_MID, NULL);
		}

		layout_montior_timeout_reset(60);
	}

	if (layout_monitor_talk_state_get() == false)
	{
		if (alarm_trigger_call_get() == true)
		{
			ringplay_play_form_index(ALARM_MP3, 100, layout_monitor_ringplay_doorcall_start_func, layout_monitor_ringplay_doorcall_finish_func, false, 1);
		}
		else
		{

			if (user_data_get()->home_mode == 2)
			{
				LOG_BLUE("sleep mode \n");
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
				case LANGUAGE_ID_DEYU:
				case LANGUAGE_ID_XIBOLAI:
				case LANGUAGE_ID_PUTAOYA:
				case LANGUAGE_ID_WUKELAN:
					ringplay_play_form_index(LV_MSG_EN_PCM, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, 1);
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

			if (user_data_get()->home_mode == 0)
			{
				LOG_BLUE("at home mode \n");
				ringplay_play_form_index(user_data_get()->audio.door1_tone, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, user_data_get()->audio.door_ring_volume);
			}
		}
	}

	if (layout_monitor_call_record_task != NULL)
	{
		lv_task_del(layout_monitor_call_record_task);
		layout_monitor_call_record_task = NULL;
	}

	if (layout_monitor_call_snap_task != NULL)
	{
		lv_task_del(layout_monitor_call_snap_task);
		layout_monitor_call_snap_task = NULL;
	}

	LOG_CYAN(" ########### task create\n");
	layout_monitor_call_record_task = lv_layout_task_create(monitor_call_record_delay_task, 500, LV_TASK_PRIO_MID, NULL);
	layout_monitor_call_snap_task = lv_layout_task_create(monitor_call_snap_delay_task, 500, LV_TASK_PRIO_MID, NULL);

	// hlf
	lv_obj_t *swap = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_DOOR_SWAP);
	lv_obj_t *back = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_CANCEL);
	lv_obj_set_hidden(swap, true);
	lv_obj_set_hidden(back, false);
}

static void layout_monitor_door2_call_func(void)
{
	call_flag = true;
	video_record_stop();
	button_monitor_record_refresh();
	open_reach_door2_power(); // hlf:24/10/30
	MON_CH cur_ch = monitor_channel_get();
	if (cur_ch != MON_CH_DOOR2)
	{
		video_display_preview_enable(false); // 防止花屏
		lv_obj_invalidate(lv_scr_act());
		ak_sleep_ms(20);
	}

	if (countdown_task != NULL)
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_COUNTDOWN); // hlf
		lv_obj_del(obj);
		obj = NULL;
		lv_task_del(countdown_task);
		countdown_task = NULL;
		countdown = 60;
	}

	// MON_CH cur_ch = monitor_channel_get();
	LOG_WHITE("door 2 call when in channel [%d]\n", cur_ch);
	if (monitor_channel_get() >= 3)
	{
		LOG_WHITE("door call while in CCTV\n");
		layout_monitor_call_when_in_door();
	}

	if (OWNID == 1)
	{
		if (monitor_enter_mask_get() == MON_ENTER_MANUAL_DOOR || monitor_enter_mask_get() == MON_ENTER_MANUAL_CCTV)
		{
			intercom_cmd_send(CODE_ALL_ID, CMD_DOOR2_CALL);
		}
		else if (monitor_enter_mask_get() == MON_ENTER_CALL)
		{
			intercom_cmd_send(CODE_ALL_ID, CMD_INDOOR2_CALL);
		}
	}

	MON_CH ch = monitor_channel_get();
	monitor_channel_set(MON_CH_DOOR2);
	monitor_enter_mask_set(layout_monitor_talk_state_get() == false ? MON_ENTER_CALL : MON_ENTER_TALK);
	if (ch != MON_CH_DOOR2)
	{
		// video_record_stop();
		lv_obj_t *obj_1 = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_REC);
		lv_obj_set_state(obj_1, LV_STATE_DEFAULT);

		// layout_montior_normal_cont_visiable();

		layout_monitor_door_swap_btn_display();
		layout_monitor_channel_label_display();
		layout_monitor_talk_btn_display();

		layout_monitor_time_label_display(NULL);
		monitor_open(true, 0x03);

		if (layout_monitor_talk_state_get() == true)
		{
			door_audio_talk(AUDIO_CH_DOOR2);
		}

		if (user_data_get()->door1_reach_enable || user_data_get()->door2_reach_enable)
		{
			door_open_reach_count = 0;
			lv_layout_task_create(monitor_monitor_open_reach_task, 100, LV_TASK_PRIO_MID, NULL);
		}

		layout_montior_timeout_reset(60);
	}

	if (layout_monitor_talk_state_get() == false)
	{
		if (alarm_trigger_call_get() == true)
		{
			ringplay_play_form_index(ALARM_MP3, 100, layout_monitor_ringplay_doorcall_start_func, layout_monitor_ringplay_doorcall_finish_func, false, 1);
		}
		else
		{

			if (user_data_get()->home_mode == 2)
			{
				LOG_BLUE("sleep mode \n");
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
				ringplay_play_form_index(user_data_get()->audio.door2_tone, 100, ringplay_doorcall_start_default_func, ringplay_doorcall_finish_default_func, false, user_data_get()->audio.door_ring_volume);
			}
		}
	}

	if (layout_monitor_call_record_task != NULL)
	{
		lv_task_del(layout_monitor_call_record_task);
		layout_monitor_call_record_task = NULL;
	}

	if (layout_monitor_call_snap_task != NULL)
	{
		lv_task_del(layout_monitor_call_snap_task);
		layout_monitor_call_snap_task = NULL;
	}

	LOG_CYAN("create new task \n");
	layout_monitor_call_record_task = lv_layout_task_create(monitor_call_record_delay_task, 500, LV_TASK_PRIO_MID, NULL);
	layout_monitor_call_snap_task = lv_layout_task_create(monitor_call_snap_delay_task, 500, LV_TASK_PRIO_MID, NULL);

	// hlf
	lv_obj_t *swap = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_DOOR_SWAP);
	lv_obj_t *back = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_MONITOR_OBJ_ID_NORMAL_CONT), LAYOUT_MONITOR_OBJ_ID_CANCEL);
	lv_obj_set_hidden(swap, true);
	lv_obj_set_hidden(back, false);
}

CREATE_LAYOUT(monitor);