#include "layout_define.h"

extern lv_obj_t *layout_monitor_btn_base_create(lv_obj_t *parent, int x, int y, int w, int h, const char *text, obj_click_data *click_data, rom_bin_info *img_1, rom_bin_info *img_2, int btn_id);

static void layout_always_monitor_open(void);
static void layout_always_record_stop(void);
static void layout_always_record_delay_task(lv_task_t *task);
typedef enum
{
	always_record_scr_act_obj_id_head_cont,
	always_record_scr_act_obj_id_loop_obj,
	always_record_scr_act_obj_id_record_obj,
} always_record_scr_act_obj_id;

typedef enum
{
	always_record_head_cont_obj_id_cancel_obj,
	always_record_head_cont_obj_id_channel_label,
	always_record_head_cont_obj_id_time_label,
	always_record_head_cont_obj_id_motion_img,
	always_record_head_cont_obj_id_auto_img,
	always_record_head_cont_obj_id_sd_img,
	always_record_head_cont_obj_id_timeout_label
} always_record_head_cont_obj_id;
/***
**   日期:2022-06-20 14:42:46
**   作者: leo.liu
**   函数作用：记录时长
**   参数说明:
***/
static int always_record_time = 10;
void always_record_time_set(int sec)
{
	always_record_time = sec;
}
/***
**   日期:2022-06-20 15:42:08
**   作者: leo.liu
**   函数作用：当前是循环还是单曲
**   参数说明:
***/
static bool always_record_loop = true;
/***
**   日期:2022-06-20 16:42:25
**   作者: leo.liu
**   函数作用：刷新任务
**   参数说明:
***/
static lv_task_t *always_record_task = NULL;

static int door_open_reach_count = 0;

/***
**   日期:2022-06-20 15:33:20
**   作者: leo.liu
**   函数作用：设置刷新区域
**   参数说明:
***/
static void always_record_refresh_area(void)
{
	refresh_area_t area[] = {
		{0, 0, 1024, 93},
		{0, 507, 1024, 93}};
	gui_refresh_area(area, sizeof(area) / sizeof(refresh_area_t));
}

static void always_record_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(home));
}

/***
**   日期:2022-06-20 15:03:16
**   作者: leo.liu
**   函数作用：返回按钮显示
**   参数说明:
***/
static void always_record_cancel_btn_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), always_record_scr_act_obj_id_head_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, always_record_head_cont_obj_id_cancel_obj);
	if (obj == NULL)
	{
		obj = lv_obj_create(parent, NULL);
		lv_obj_set_id(obj, always_record_head_cont_obj_id_cancel_obj);
		lv_obj_set_pos(obj, 32, 15);
		lv_obj_set_size(obj, 43, 43);
		static rom_bin_info img = rom_bin_info_get(ROM_UI_02_BTN_BTN_TITLE_BACK_PNG);
		lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
		static obj_click_data click_data = obj_click_data_up_create(always_record_cancel_btn_up);
		obj_click_event_listen(obj, &click_data);
	}
	lv_obj_set_hidden(obj, true);
}

/***
**   日期:2022-06-20 14:58:42
**   作者: leo.liu
**   函数作用：创建通道显示
**   参数说明:
***/
static void always_record_channel_label_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), always_record_scr_act_obj_id_head_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, always_record_head_cont_obj_id_channel_label);
	if (obj == NULL)
	{
		obj = lv_label_create(parent, NULL);
		lv_obj_set_id(obj, always_record_head_cont_obj_id_channel_label);
		lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
		lv_obj_set_size(obj, 80, 35);
		lv_obj_align(obj, parent, LV_ALIGN_CENTER, 0, 0);
		lv_label_set_align(obj, LV_LABEL_ALIGN_CENTER);
		lv_obj_set_style_local_text_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	}
	lv_label_set_text(obj, lang_str_get(LAN_DOOR1 + monitor_channel_get() - MON_CH_DOOR1));
}

/***
**   日期:2022-06-20 15:06:25
**   作者: leo.liu
**   函数作用：时间显示
**   参数说明:
***/
static void always_record_time_label_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), always_record_scr_act_obj_id_head_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, always_record_head_cont_obj_id_time_label);
	if (obj == NULL)
	{
		obj = lv_label_create(parent, NULL);
		lv_obj_set_id(obj, always_record_head_cont_obj_id_time_label);
		lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
		lv_obj_set_size(obj, 240, 35);
		lv_label_set_align(obj, LV_LABEL_ALIGN_LEFT);
		lv_obj_align(obj, parent, LV_ALIGN_IN_LEFT_MID, 30, 0);
		lv_obj_set_style_local_text_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	}
	static struct tm tm;
	user_time_read(&tm);
	lv_label_set_text_fmt(obj, "%04d-%02d-%02d %02d:%02d", tm.tm_year, tm.tm_mon, tm.tm_mday, tm.tm_hour, tm.tm_min);
}

/***
**   日期:2022-06-20 14:54:24
**   作者: leo.liu
**   函数作用：创建顶部从其
**   参数说明:
***/
static lv_obj_t *always_record_head_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, always_record_scr_act_obj_id_head_cont);
	lv_obj_set_pos(cont, 0, 0);
	lv_obj_set_size(cont, LV_HOR_RES_MAX, 93);
	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_60);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x161616));

	always_record_cancel_btn_display();
	always_record_time_label_display();
	always_record_channel_label_display();

	return cont;
}

/***
**   日期:2022-06-20 15:08:56
**   作者: leo.liu
**   函数作用：移动侦测
**   参数说明:
***/
static void always_record_motion_icon_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), always_record_scr_act_obj_id_head_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, always_record_head_cont_obj_id_motion_img);
	if (obj == NULL)
	{
		obj = lv_img_create(parent, NULL);
		lv_obj_set_id(obj, always_record_head_cont_obj_id_motion_img);
		lv_obj_set_pos(obj, 726, 30);
		lv_obj_set_size(obj, 42, 32);
		lv_obj_set_click(obj, false);
	}
	lv_obj_set_hidden(obj, user_data_get()->motion.enable == false ? true : false);
	rom_bin_info img_img = rom_bin_info_get(ROM_UI_01_IC_IC_LIST_VISITOR_IMG_PNG);
	rom_bin_info video_img = rom_bin_info_get(ROM_UI_01_IC_IC_LIST_VISITOR_VIDEO_PNG);
	lv_img_set_src(obj, user_data_get()->motion.saving_fmt == 0 ? (&img_img) : (&video_img));
	// lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, user_data_get()->motion.saving_fmt == 0 ? (&img_img) : (&video_img));
}
/***
**   日期:2022-06-20 15:18:42
**   作者: leo.liu
**   函数作用：自动或手动
**   参数说明:
***/
static void always_record_auto_icon_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), always_record_scr_act_obj_id_head_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, always_record_head_cont_obj_id_auto_img);
	if (obj == NULL)
	{
		obj = lv_img_create(parent, NULL);
		lv_obj_set_id(obj, always_record_head_cont_obj_id_auto_img);
		lv_obj_set_pos(obj, 800, 27);
		lv_obj_set_size(obj, 40, 34);
		lv_obj_set_click(obj, false);
	}
	rom_bin_info m_img = rom_bin_info_get(ROM_UI_01_IC_IC_MONITORING_MANUAL_PNG);
	rom_bin_info a_img = rom_bin_info_get(ROM_UI_01_IC_IC_MONITORING_AUTO_PNG);
	// lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, user_data_get()->auto_record_mode == 0 ? (&m_img) : (&a_img));
	lv_img_set_src(obj, user_data_get()->auto_record_mode == 0 ? (&m_img) : (&a_img));
}
/***
**   日期:2022-06-20 15:18:42
**   作者: leo.liu
**   函数作用：sd卡
**   参数说明:
***/
static void always_record_sd_icon_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), always_record_scr_act_obj_id_head_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, always_record_head_cont_obj_id_sd_img);
	if (obj == NULL)
	{
		obj = lv_img_create(parent, NULL);
		lv_obj_set_id(obj, always_record_head_cont_obj_id_sd_img);
		lv_obj_set_pos(obj, 872, 32);
		lv_obj_set_size(obj, 25, 28);
		lv_obj_set_click(obj, false);
	}
	lv_obj_set_hidden(obj, media_sdcard_insert_check() == true ? false : true);
	rom_bin_info n_img = rom_bin_info_get(ROM_UI_01_IC_IC_MONITORING_SDCARD_PNG);
	rom_bin_info f_img = rom_bin_info_get(ROM_UI_01_IC_IC_SYSTEM_SDCARD_FULL_PNG);
	// lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, media_sdcard_full_check() == false ? (&n_img) : (&f_img));
	lv_img_set_src(obj, media_sdcard_full_check() == false ? (&n_img) : (&f_img));

	layout_always_record_stop();
}

static void always_record_tiemout_label_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), always_record_scr_act_obj_id_head_cont);
	lv_obj_t *obj = lv_obj_get_child_form_id(parent, always_record_head_cont_obj_id_timeout_label);
	if (obj == NULL)
	{
		obj = lv_label_create(parent, NULL);
		lv_obj_set_id(obj, always_record_head_cont_obj_id_timeout_label);
		lv_label_set_long_mode(obj, LV_LABEL_LONG_CROP);
		lv_obj_set_pos(obj, 880, 30);
		lv_obj_set_size(obj, 100, 35);
		lv_label_set_align(obj, LV_LABEL_ALIGN_RIGHT);
		lv_obj_set_style_local_text_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
		static int timeout = 0;
		timeout = always_record_time;
		obj->user_data = &timeout;
	}
	int *ptimeout = (int *)obj->user_data;
	int timeout = *ptimeout;
	lv_label_set_text_fmt(obj, "%02d:%02d", timeout / 60, timeout % 60);

#if 0
	/* 在没有信号的频道， 倒计时会卡住， 不会切换其他频道 */
	if (video_input_state_get() == false)
	{
		return;
	}
#endif

	if (timeout != 0)
	{
		(*ptimeout)--;
		always_record_refresh_area();

		
	}
	else
	{
		(*ptimeout) = always_record_time;
		layout_always_record_stop();
		usleep(500 * 1000);
		/* if (always_record_loop == true) */
		{
			monitor_close();
		}

		layout_always_monitor_open();
		always_record_channel_label_display();

		if (always_record_task != NULL)
		{
			lv_task_del(always_record_task);
			always_record_task = NULL;
		}
		if (media_sdcard_insert_check() == true)
		{
			lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
			static rom_bin_info no_save = rom_bin_info_get(ROM_UI_INTERCOM_NO_SAVE_PNG);
			lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &no_save);
			always_record_refresh_area();
		}

		always_record_task = lv_layout_task_create(layout_always_record_delay_task, 100, LV_TASK_PRIO_MID, NULL);
	}
}
/***
**   日期:2022-06-20 15:28:20
**   作者: leo.liu
**   函数作用：刷新时间
**   参数说明:
***/
static void always_record_timeout_refresh_task(lv_task_t *task)
{
	always_record_time_label_display();
	always_record_tiemout_label_display();
}

static void always_record_loop_btn_display(void);
static void always_record_loop_btn_up(lv_obj_t *obj)
{
	always_record_loop = always_record_loop ? false : true;
	always_record_loop_btn_display();
}
/***
**   日期:2022-06-20 15:37:11
**   作者: leo.liu
**   函数作用：循环或者单个
**   参数说明:
***/
static void always_record_loop_btn_display(void)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), always_record_scr_act_obj_id_loop_obj);
	if (obj == NULL)
	{
		always_record_loop = true;
		static obj_click_data click_data = obj_click_data_up_create(always_record_loop_btn_up);
		obj = layout_monitor_btn_base_create(NULL, 800, 495, 80, 80, NULL, &click_data, NULL, NULL, always_record_scr_act_obj_id_loop_obj);
	}
	lv_obj_set_state(obj, always_record_loop == false ? LV_STATE_CHECKED : LV_STATE_DEFAULT);

	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_11_MONITORING_REPEAT_PNG);
	static rom_bin_info img2 = rom_bin_info_get(ROM_UI_10_MONITORING_FIXED_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &img1);
	lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_CHECKED, &img2);

	lv_obj_set_hidden(obj, true);
}

static void always_record_record_btn_display(void);
static void always_record_record_btn_up(lv_obj_t *obj)
{
	if (mjpeg_encode_status_get() == true)
	{
		return;
	}
	if (video_record_status_get() == true)
	{
		video_record_stop();
	}
	else if (media_sdcard_insert_check() == true)
	{
		record_video_start(REC_MODE_ALWAYS);
	}
	always_record_record_btn_display();
}

/***
**   日期:2022-06-20 15:43:45
**   作者: leo.liu
**   函数作用：记录按钮
**   参数说明:
***/
static void always_record_record_btn_display(void)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), always_record_scr_act_obj_id_record_obj);
	if (obj == NULL)
	{
		always_record_loop = true;
		static obj_click_data click_data = obj_click_data_up_create(always_record_record_btn_up);
		obj = layout_monitor_btn_base_create(NULL, 896, 495, 80, 80, NULL, &click_data, NULL, NULL, always_record_scr_act_obj_id_record_obj);
		lv_obj_set_hidden(obj, true);
	}

	static rom_bin_info img1 = rom_bin_info_get(ROM_UI_8_CALL_REC_PNG);
	static rom_bin_info img2 = rom_bin_info_get(ROM_UI_9_CALL_REC_ING_PNG);
	static rom_bin_info img3 = rom_bin_info_get(ROM_UI_15_CALL_CAMERA_PNG);
	static rom_bin_info img4 = rom_bin_info_get(ROM_UI_14_CALL_SAVE_PNG);
	if (media_sdcard_insert_check() == true)
	{
		lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &img1);
		lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_CHECKED, &img2);
	}
	else
	{
		lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &img3);
		lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_CHECKED, &img4);
	}

	if ((video_record_status_get() == true) || (mjpeg_encode_status_get() == true))
	{
		lv_obj_set_state(obj, LV_STATE_CHECKED);
	}
	else
	{
		lv_obj_set_state(obj, LV_STATE_DEFAULT);
	}
}

/***
**   日期:2022-06-20 16:12:19
**   作者: leo.liu
**   函数作用：获取通道
**   参数说明:
***/
static MON_CH always_record_channel_get(void)
{

	MON_CH ch = monitor_channel_get();
	if (always_record_loop == false)
	{
		LOG_CYAN("channel [%d]\n", ch);
		return ch;
	}

	if (ch == MON_CH_NONE)
	{
		ch = MON_CH_DOOR1;
		LOG_CYAN("channel DOOR1\n");
		return ch;
	}
	int find = 0;
find_start:
	if (ch == MON_CH_DOOR1)
	{
		ch = MON_CH_DOOR2;
		LOG_CYAN("channel DOOR2\n");
		return ch;
	}
	if (ch == MON_CH_DOOR2)
	{
		ch = MON_CH_CCTV1;
		LOG_CYAN("channel CCTV1\n");
		return ch;
	}
	if (ch == MON_CH_CCTV1)
	{
		ch = MON_CH_CCTV2;
		LOG_CYAN("channel CCTV2\n");
		return ch;
	}
	if (ch == MON_CH_CCTV2)
	{
		ch = MON_CH_DOOR1;
		LOG_CYAN("channel DOOR1\n");
		return ch;
	}

	find++;
	if (find == 2)
	{
		LOG_CYAN("channel NONE\n");
		return MON_CH_NONE;
	}

	goto find_start;
}
static void layout_always_monitor_open(void)
{
	MON_CH ch = always_record_channel_get();
	if (ch != MON_CH_NONE)
	{
		monitor_channel_set(ch);
		monitor_open(true, 0x01);

		//hlf:24/11/01
		if(ch == MON_CH_DOOR1)
		{
			open_reach_door1_power();
			close_reach_door2_power();
		}
		else if(ch == MON_CH_DOOR2)
		{
			open_reach_door2_power();
			close_reach_door1_power();
		}
		else if(ch == MON_CH_CCTV1)
		{
			close_reach_door2_power();
		}
	}
}
static void layout_always_snap_task_wait_finish_task(lv_task_t *task)
{
	static rom_bin_info img3 = rom_bin_info_get(ROM_UI_15_CALL_CAMERA_PNG);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	always_record_refresh_area();
	lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &img3);
	if (mjpeg_encode_status_get() == true)
	{
		return;
	}
	always_record_record_btn_display();
	lv_task_del(task);
}
static void layout_always_record_start(void)
{
	if (video_input_state_get() == false)//hlf
	{
		return;
	}

	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);

	if (mjpeg_encode_status_get() == true)
	{
		return;
	}

	if (video_record_status_get() == true)
	{
		video_record_stop();
	}
	else if (media_sdcard_insert_check() == false)
	{
		static rom_bin_info img4 = rom_bin_info_get(ROM_UI_14_CALL_SAVE_PNG);
		lv_obj_set_style_local_pattern_image(obj2, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img4);
		if (record_jpeg_start(REC_MODE_ALWAYS) == true)
		{
			lv_layout_task_create(layout_always_snap_task_wait_finish_task, 100, LV_TASK_PRIO_MID, NULL);
		}
	}
	else
	{
		static rom_bin_info save = rom_bin_info_get(ROM_UI_INTERCOM_SAVE_PNG);
		lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &save);
		record_video_start(REC_MODE_ALWAYS);
	}
	always_record_refresh_area();
	always_record_record_btn_display();
}
static void layout_always_record_stop(void)
{
	if (video_record_status_get() == true)
	{
		video_record_stop();
	}
	always_record_record_btn_display();
}
/***
**   日期:2022-06-20 16:38:19
**   作者: leo.liu
**   函数作用：创建任务等待录像
**   参数说明:
***/
static void layout_always_record_delay_task(lv_task_t *task)
{
	if (video_input_state_get() == false)
	{
		return;
	}

	layout_always_record_start();
	lv_task_del(always_record_task);
	always_record_task = NULL;
}

static void always_recoed_call_busy_task(lv_task_t *task)
{
	intercom_busy_ack_mask_set(0x00);
	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY_NORMAL);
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

static void layout_always_record_button_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		always_record_loop = !always_record_loop;
		static rom_bin_info loop = rom_bin_info_get(ROM_UI_INTERCOM_MULTI_CH_PNG);
		static rom_bin_info no_loop = rom_bin_info_get(ROM_UI_INTERCOM_SINGLE_CH_PNG);
		if (always_record_loop)
			lv_obj_set_style_local_pattern_image(obj1, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &loop);
		else
			lv_obj_set_style_local_pattern_image(obj1, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &no_loop);
		always_record_refresh_area();
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		static rom_bin_info save = rom_bin_info_get(ROM_UI_INTERCOM_SAVE_PNG);
		static rom_bin_info no_save = rom_bin_info_get(ROM_UI_INTERCOM_NO_SAVE_PNG);

		if (video_record_status_get() == true)
		{
			video_record_stop();
			lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &no_save);
		}
		else if (media_sdcard_insert_check() == true)
		{
			record_video_start(REC_MODE_ALWAYS);
			lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &save);
		}
		always_record_refresh_area();
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(setting_record));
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

static lv_obj_t* button_obj_display2(int x, int w, lv_opa_t opa)
{
	lv_obj_t* obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(obj, w, 70);
	lv_obj_set_pos(obj, x, 530);

	lv_obj_set_style_local_bg_opa(obj, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x00000A));
	lv_obj_set_style_local_bg_opa(obj, LV_CONT_PART_MAIN, LV_STATE_PRESSED, LV_OPA_10);
	lv_obj_set_style_local_bg_color(obj, LV_CONT_PART_MAIN, LV_STATE_PRESSED, lv_color_hex(0xFFFFFF));
	

	return obj;
} 
static void button_tips_display2(rom_bin_info *img1, rom_bin_info *img2, rom_bin_info *img3, rom_bin_info *img4, rom_bin_info *img5)
{
	button_obj_display2(0, 100, LV_OPA_100);
	button_obj_display2(200, 86, LV_OPA_100);
	button_obj_display2(386, 86, LV_OPA_100);
	button_obj_display2(572, 86, LV_OPA_100);
	button_obj_display2(758, 86, LV_OPA_100);
	button_obj_display2(944, 80, LV_OPA_100);

	lv_obj_t* button1 = button_obj_display2(30+70, 100, LV_OPA_100);
	lv_obj_t* button2 = button_obj_display2(246+40, 100, LV_OPA_100);
	lv_obj_t* button3 = button_obj_display2(462+10, 100, LV_OPA_100);
	lv_obj_t* button4 = button_obj_display2(678-20, 100, LV_OPA_100);
	lv_obj_t* button5 = button_obj_display2(894-50, 100, LV_OPA_100);

	lv_obj_set_id(button1, BUTTON_1);
	lv_obj_set_id(button2, BUTTON_2);
	lv_obj_set_id(button3, BUTTON_3);
	lv_obj_set_id(button4, BUTTON_4);
	lv_obj_set_id(button5, BUTTON_5);

	lv_obj_set_style_local_pattern_image(button1, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img1);
	lv_obj_set_style_local_pattern_image(button2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img2);
	lv_obj_set_style_local_pattern_image(button3, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img3);
	lv_obj_set_style_local_pattern_image(button4, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img4);
	lv_obj_set_style_local_pattern_image(button5, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, img5);
}



static void LAYOUT_ENTER_FUNC(always_record)
{

	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);

	always_record_loop = true;
	monitor_channel_set(MON_CH_NONE);
	layout_always_monitor_open();
	

	always_record_head_cont_create();

	always_record_motion_icon_display();
	always_record_auto_icon_display();
	always_record_sd_icon_display();
	always_record_tiemout_label_display();

	always_record_loop_btn_display();
	always_record_record_btn_display();

	layout_sd_state_callback_register(always_record_sd_icon_display);
	lv_layout_task_create(always_record_timeout_refresh_task, 1000, LV_TASK_PRIO_MID, NULL);
	h264_encode_capture_enable(true);
	audio_input_capture_enable(true);

	always_record_task = lv_layout_task_create(layout_always_record_delay_task, 100, LV_TASK_PRIO_MID, NULL);

	lv_layout_task_create(always_recoed_call_busy_task, 30 * 1000, LV_TASK_PRIO_MID, NULL);

	if (user_data_get()->door1_reach_enable || user_data_get()->door2_reach_enable)
	{
		door_open_reach_count = 0;
		lv_layout_task_create(monitor_monitor_open_reach_task, 100, LV_TASK_PRIO_MID, NULL);
	}

	
	static rom_bin_info button = rom_bin_info_get(ROM_UI_INTERCOM_MULTI_CH_PNG);
	static rom_bin_info camera = rom_bin_info_get(ROM_UI_15_CALL_CAMERA_PNG);
	static rom_bin_info no_save = rom_bin_info_get(ROM_UI_INTERCOM_NO_SAVE_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	if (media_sdcard_insert_check() == true)
		button_tips_display2(&button, &no_save, NULL, &back, &home);
	else
		button_tips_display2(&button, &camera, NULL, &back, &home);

	layout_button_callback_register(layout_always_record_button_cb);
	standby_timer_close();

	// refresh_area_t area = {0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX};
	// gui_refresh_area(&area, 1);

	always_record_refresh_area();
}
static void LAYOUT_QUIT_FUNC(always_record)
{
	layout_button_callback_register(NULL);
	if (user_data_get()->door1_reach_enable || user_data_get()->door2_reach_enable)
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

	record_video_close();
	h264_encode_capture_enable(false);
	audio_input_capture_enable(false);
	video_display_preview_enable(false);
	video_input_skip_frame_count_set(1000);
	fb_gui_layer_rect_fill(0x0, 0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	screen_force_refresh();
	monitor_close();

	layout_sd_state_callback_register(NULL);

	standby_timer_restart(true);

	intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
}
CREATE_LAYOUT(always_record);