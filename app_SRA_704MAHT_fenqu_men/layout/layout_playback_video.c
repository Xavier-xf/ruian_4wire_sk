#include "layout_define.h"
#include "layout_setting_common.h"
#include "media_thumb.h"
#include "layout_playback.h"

lv_obj_t *layout_media_head_count_create(int obj_id, lv_opa_t);
void layout_media_cancel_btn_create(lv_obj_t *parent, void (*callback)(lv_obj_t *obj));
void layout_media_info_label_create(lv_obj_t *parent, int obj_id);

static void layout_video_full_load(void);
typedef enum
{
	video_scr_act_obj_id_head_cont,
	video_scr_act_obj_id_head_info_label,
	video_scr_act_obj_id_left_btn,
	video_scr_act_obj_id_right_btn,
	video_scr_act_obj_id_buttom_name,
	video_scr_act_obj_id_timeout_label,
	video_scr_act_obj_id_play,
	video_scr_act_obj_id_bar,
	video_scr_act_obj_id_msg_dialog,
} video_scr_act_obj_id;

#define LAYOUT_PLAYBACK_VIDEO_DELETE_ID 10

static void layout_video_play_btn_up(lv_obj_t *obj);
/***
** 日期: 2022-05-13 10:02
** 作者: leo.liu
** 函数作用：状态栏 进度条 文件信息 等...
** 返回参数说明：
***/
static void layout_video_full_refresh(void)
{
	refresh_area_t area[] = {
		{0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX}, /* 状态栏 */
		// {0, 500, LV_HOR_RES_MAX, 524},
	};								 /* 进度条和文件信息 */

	gui_refresh_area(area, sizeof(area) / sizeof(refresh_area_t));
	// fb_gui_layer_rect_fill(0x00, 0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX);
}

/***
**   日期:2022-05-24 14:08:52
**   作者: leo.liu
**   函数作用：返回
**   参数说明:
***/
static void layout_video_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(playback));
}

/***
**   日期:2022-05-24 11:12:09
**   作者: leo.liu
**   函数作用：取消删除
**   参数说明:
***/
static void layout_video_delete_msg_cancel_btn_up(lv_obj_t *obj)
{
	setting_msgdialog_msg_bg_delete(video_scr_act_obj_id_msg_dialog);
}

/***
**   日期:2022-05-24 11:12:54
**   作者: leo.liu
**   函数作用：确认删除
**   参数说明:
***/
static void layout_video_delete_msg_confirm_btn_up(lv_obj_t *obj)
{
	video_play_stop();

	file_type type = playback_pview_type_get();
	int item = playback_pview_item_get();
	media_file_delete(type, item);

	int total;
	media_file_total_get(type, &total, NULL);

	if (total < 1)
	{
		goto_layout(pLAYOUT(home));
		return;
	}

	playback_media_total_set(total);
	if (item >= total)
	{
		playback_pview_item_set(total - 1);
	}

	int top = playback_media_top_get();
	if (top == 0)
	{
		top = (total > 5) ? 5 : (total - 1);
	}
	else
	{
		top -= 1;
	}
	playback_media_top_set(top);

	setting_msgdialog_msg_bg_delete(video_scr_act_obj_id_msg_dialog);

	const file_info *info = playback_media_info_get();
	if (info->type != FILE_TYPE_VIDEO)
	{
		goto_layout(pLAYOUT(playback_photo));
	}
	else
	{
		layout_video_full_load();
	}
}

static void layout_video_delete_btn_up(lv_obj_t *obj)
{
}

/***
**   日期:2022-05-24 14:12:15
**   作者: leo.liu
**   函数作用：删除按钮创建
**   参数说明:
***/
static void layout_video_delete_btn_up_2()
{
	VIDEO_PLAY_STATUS state = video_play_status_get();
	if (state == VIDEO_PLAY_STATE_PLAY)
	{
		video_play_pause();
	}

	if (setting_msgdialog_msg_bg_delete(video_scr_act_obj_id_msg_dialog) == true)
	{
		return;
	}
	lv_obj_t *dialog = setting_msgdialog_msg_bg_create(video_scr_act_obj_id_msg_dialog);
	setting_msgdialog_msg_confirm_and_cancel_btn_create(dialog, layout_video_delete_msg_cancel_btn_up, layout_video_delete_msg_confirm_btn_up);
	setting_msgdialog_msg_create(dialog, lang_str_get(PLAYBACK_LANG_ID_DELETE_VIDEO));
}

/*************************************************************************
 * @brief  删除按钮
 * @date   2022-08-31 14:01
 * @author xiaoele
 **************************************************************************/
static void layout_video_delete_btn_create(lv_obj_t *parent)
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	// lv_obj_set_pos(obj, 1186, 18);
	lv_obj_set_size(obj, 58, 58);
	lv_obj_align(obj, parent, LV_ALIGN_IN_TOP_RIGHT, -12, 16);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_60_FULL_DELETE_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	static obj_click_data click_data = obj_click_data_up_create(layout_video_delete_btn_up);
	obj_click_event_listen(obj, &click_data);
	lv_obj_set_hidden(obj, true);
	lv_obj_set_id(obj, LAYOUT_PLAYBACK_VIDEO_DELETE_ID);
}

/***
**   日期:2022-05-24 14:14:30
**   作者: leo.liu
**   函数作用：信息显示
**   参数说明:
***/
static void layout_video_info_label_display(void)
{
	lv_obj_t *parent = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_head_cont);
	lv_obj_t *label = lv_obj_get_child_form_id(parent, video_scr_act_obj_id_head_info_label);
	const file_info *pinfo = playback_media_info_get();
	const char *ch = lang_str_get(pinfo->ch + LAN_DOOR1 - 1);
	lv_label_set_text_fmt(label, "%s[%05d/%05d]", ch, playback_pview_item_get() + 1, playback_media_total_get());
}

static void layout_video_left_btn_up(lv_obj_t *obj)
{

}

/***
**   日期:2022-05-24 14:09:10
**   作者: leo.liu
**   函数作用：上一个视频
**   参数说明:
***/
static void layout_video_left_btn_up_2()
{
	// VIDEO_PLAY_STATUS status = video_play_status_get();
	// if (status == VIDEO_PLAY_STATE_PLAY)
	// {
	// 	video_play_pause();
	// }

	video_play_stop();

	int item = playback_pview_item_get();
	item++;
	if (item >= playback_media_total_get())
	{
		item = 0;
	}
	playback_pview_item_set(item);
	const file_info *info = playback_media_info_get();
	if (info->type != FILE_TYPE_VIDEO)
	{
		goto_layout(pLAYOUT(playback_photo));
	}
	else
	{
		setting_msgdialog_msg_bg_delete(video_scr_act_obj_id_msg_dialog);
		layout_video_full_load();
	}
}

static void layout_video_right_btn_up(lv_obj_t *obj)
{
}
/***
**   日期:2022-05-24 14:09:32
**   作者: leo.liu
**   函数作用：下一个视频
**   参数说明:
***/
static void layout_video_right_btn_up_2()
{
	// VIDEO_PLAY_STATUS status = video_play_status_get();
	// if (status == VIDEO_PLAY_STATE_PLAY)
	// {
	// 	video_play_pause();
	// }

	video_play_stop();

	int item = playback_pview_item_get();
	item--;
	if (item < 0)
	{
		item = playback_media_total_get() - 1;
	}
	playback_pview_item_set(item);
	const file_info *info = playback_media_info_get();
	if (info->type != FILE_TYPE_VIDEO)
	{
		goto_layout(pLAYOUT(playback_photo));
	}
	else
	{
		setting_msgdialog_msg_bg_delete(video_scr_act_obj_id_msg_dialog);
		layout_video_full_load();
	}
}

/***
**   日期:2022-05-24 14:16:56
**   作者: leo.liu
**   函数作用：时间显示
**   参数说明:
***/
static void layout_video_buttom_name_display(void)
{
	lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_buttom_name);
	const file_info *info = playback_media_info_get();

	char str[128] = {"20"};
	strncpy(&str[2], &info->file_name[0], 2);
	str[4] = '-';
	strncat(&str[5], &info->file_name[2], 2);
	str[7] = '-';
	strncat(&str[8], &info->file_name[4], 2);
	str[10] = ' ';
	str[11] = ' ';

	strncat(&str[12], &info->file_name[7], 2);
	str[14] = ':';
	strncat(&str[15], &info->file_name[9], 2);
	str[17] = ':';
	strncat(&str[18], &info->file_name[11], 2);

	lv_label_set_text(label, str);
}
/***
**   日期:2022-05-24 14:09:55
**   作者: leo.liu
**   函数作用：文件时间创建
**   参数说明:
***/
static void layout_video_buttom_name_create(void)
{
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_id(label, video_scr_act_obj_id_buttom_name);
	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
	lv_obj_set_size(label, 300, 40);
	lv_obj_set_pos(label, 46, 25);
	// lv_obj_align(label, NULL, LV_ALIGN_IN_BOTTOM_LEFT, 24, -34);
	lv_obj_set_style_local_text_font(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_label_set_align(label, LV_LABEL_ALIGN_LEFT);
}

/***
**   日期:2022-05-24 14:10:17
**   作者: leo.liu
**   函数作用：全屏加载
**   参数说明:
***/
static void layout_video_full_load(void)
{
	// thumb_media_buffer_clear();
	const file_info *pinfo = playback_media_info_get();
	char file[128] = {0};
	strcpy(file, playback_pview_path_get());
	strcat(file, pinfo->file_name);
	thumb_media_load(0, 0, 1024, 600, file);
	video_play_start(file);
	lv_obj_invalidate(lv_scr_act());

	layout_video_info_label_display();
	layout_video_buttom_name_display();
	if (pinfo->is_new == true)
	{
		media_file_new_clear(pinfo->type, playback_pview_item_get());
	}
	
}

static void layout_video_play_btn_up(lv_obj_t *obj)
{

}

static void layout_video_play_btn_up_2()
{
	LOG_WHITE("click\n");
	VIDEO_PLAY_STATUS status = video_play_status_get();
	if (status == VIDEO_PLAY_STATE_IDLE)
	{
		layout_video_full_load();
	}
	else
	{
		video_play_pause();
	}
	ring_output_gpio_ctrl_volume(1);//wxj
}

/***
**   日期:2022-05-24 17:07:29
**   作者: leo.liu
**   函数作用：创建播放按钮
**   参数说明:
***/
static void layout_video_play_btn_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, video_scr_act_obj_id_play);
	lv_obj_set_size(obj, 180, 180);
	lv_obj_align(obj, NULL, LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_click(obj, false);
	lv_obj_set_hidden(obj, true);

	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 90);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_30);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));

	static rom_bin_info img_pause = rom_bin_info_get(ROM_UI_MIDDLE_PAUSE_PNG);
	static rom_bin_info img_play = rom_bin_info_get(ROM_UI_MIDDLE_PLAY_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img_play);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, &img_pause);

	static obj_click_data click_data = obj_click_data_up_create(layout_video_play_btn_up);
	obj_click_event_listen(obj, &click_data);
}

/***
**   日期:2022-05-25 18:54:29
**   作者: leo.liu
**   函数作用：任务状态显示
**   参数说明:
***/
static void layout_play_state_task(lv_task_t *task_t)
{
	int cur, total;
	bool reslut = video_play_duration_get(&cur, &total);

	lv_obj_t *head = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_head_cont);
	lv_obj_t *left = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_left_btn);
	lv_obj_t *right = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_right_btn);
	lv_obj_t *play = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_play);
	if (play != NULL)
	{
		VIDEO_PLAY_STATUS status = video_play_status_get();
		lv_state_t state = lv_obj_get_state(play, LV_OBJ_PART_MAIN);
		// lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
		if ((reslut == false) || (cur < 100) || ((status != VIDEO_PLAY_STATE_PLAY) && (state != LV_STATE_DEFAULT)))
		{
			// static rom_bin_info play_video = rom_bin_info_get(ROM_UI_INTERCOM_PLAY_PNG);
			// lv_obj_set_style_local_pattern_image(obj4, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &play_video);
			if (state != LV_STATE_DEFAULT)
			{
				LOG_WHITE("play set def \n");
				lv_obj_set_state(play, LV_STATE_DEFAULT);
				standby_timer_restart(true);

				/* 显示界面 */
				lv_obj_set_hidden(head, false);
				// lv_obj_set_hidden(play, false);
				// lv_obj_set_hidden(left, false);
				// lv_obj_set_hidden(right, false);
			}
		}
		else if ((status == VIDEO_PLAY_STATE_PLAY) && ((state & LV_STATE_CHECKED) == 0))
		{
			LOG_WHITE("video playing...\n");
			lv_obj_set_state(play, LV_STATE_CHECKED);
			standby_timer_close();
			// static rom_bin_info stop = rom_bin_info_get(ROM_UI_INTERCOM_STOP_PNG);
			// lv_obj_set_style_local_pattern_image(obj4, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &stop);

			/* TODO 隐藏界面 */
			lv_obj_set_hidden(head, true);
			lv_obj_set_hidden(play, true);
			lv_obj_set_hidden(left, true);
			lv_obj_set_hidden(right, true);
		}

		lv_obj_t *bar = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_bar);
		if (bar != NULL)
		{
			lv_bar_set_value(bar, cur * 100 / total, false);

			lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_timeout_label);
			lv_label_set_text_fmt(label, "%02d/%02d", cur / 1000, total / 1000);
			if(cur == total)
			{
				lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
				static rom_bin_info play_video = rom_bin_info_get(ROM_UI_INTERCOM_PLAY_PNG);
				lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &play_video);
			}
		}
	}
}

/***
**   日期:2022-05-25 19:18:44
**   作者: leo.liu
**   函数作用：显示进度条
**   参数说明:
***/
static void layout_video_progress_bar_create(void)
{
	lv_obj_t *bar = lv_bar_create(lv_scr_act(), NULL);
	lv_obj_set_id(bar, video_scr_act_obj_id_bar);
	lv_obj_set_size(bar, LV_HOR_RES_MAX, 14);
	lv_obj_align(bar, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -78);

	lv_bar_set_range(bar, 0, 100);
	lv_bar_set_value(bar, 0, false);

	lv_obj_set_style_local_bg_opa(bar, LV_BAR_PART_BG, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(bar, LV_BAR_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0x666666));
	lv_obj_set_style_local_bg_color(bar, LV_BAR_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0x0096ff));
}
/***
**   日期:2022-05-26 08:12:47
**   作者: leo.liu
**   函数作用：显示剩余时间
**   参数说明:
***/
static void layout_video_timeout_label_create(void)
{
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_style_local_text_font(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_id(label, video_scr_act_obj_id_timeout_label);
	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
	// lv_obj_set_pos(label, 1116, 685);
	lv_obj_set_size(label, 104, 41);
	lv_obj_align(label, NULL, LV_ALIGN_IN_BOTTOM_RIGHT, -16, -85);
	lv_label_set_align(label, LV_LABEL_ALIGN_RIGHT);
	lv_label_set_text_fmt(label, "%02d/%0d", 0, 0);
}
/***
**   日期:2022-05-26 08:08:49
**   作者: leo.liu
**   函数作用：左按钮显示
**   参数说明:
***/
static void layout_video_left_enable(bool en)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_left_btn);
	lv_obj_set_hidden(obj, en ? false : true);
	lv_obj_set_hidden(obj, true);
}
/***
**   日期:2022-05-26 08:09:39
**   作者: leo.liu
**   函数作用：右显示
**   参数说明:
***/
static void layout_video_right_enable(bool en)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_right_btn);
	lv_obj_set_hidden(obj, en ? false : true);
	lv_obj_set_hidden(obj, true);
}
/***
** 日期: 2022-04-28 09:53
** 作者: leo.liu
** 函数作用：监控被按下执行的回调函数
** 返回参数说明：
***/
void layout_video_click_down_func(lv_obj_t *obj)
{
	//***** 控制声音流向 *****/
	touch_sound_play(NULL, NULL);
}

/***
**   日期:2022-06-20 09:21:38
**   作者: leo.liu
**   函数作用：创建一个容器，用于全屏显示
**   参数说明:
***/
static void layout_video_screen_full_obj_up(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	lv_obj_t *head = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_head_cont);
	lv_obj_t *play = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_play);
	lv_obj_t *left = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_left_btn);
	lv_obj_t *right = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_right_btn);

	if (lv_obj_get_hidden(play) == true)
	{
		/*************************************************************************
		 * @brief  显示
		 * @date   2022-10-25 09:54
		 * @author xiaoele
		 **************************************************************************/
		lv_obj_set_hidden(head, false);
		// lv_obj_set_hidden(play, false);
		// lv_obj_set_hidden(left, false);
		// lv_obj_set_hidden(right, false);
	}
	else
	{
		/*************************************************************************
		 * @brief  隐藏
		 * @date   2022-10-25 09:54
		 * @author xiaoele
		 **************************************************************************/
		lv_obj_set_hidden(head, true);
		lv_obj_set_hidden(play, true);
		lv_obj_set_hidden(left, true);
		lv_obj_set_hidden(right, true);
	}

	bool *p_is_full = (bool *)obj->user_data;
	bool is_full = *p_is_full;
	if (is_full == false)
	{
		*p_is_full = true;
	}
	else
	{
		*p_is_full = false;
	}
	lv_obj_invalidate(lv_scr_act());
}

static void layout_video_screen_full_obj_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_pos(obj, 0, 0);
	lv_obj_set_size(obj, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);
	static obj_click_data click_data = obj_click_data_up_create(layout_video_screen_full_obj_up);
	obj_click_event_listen(obj, &click_data);
	static bool is_full = false;
	is_full = false;
	obj->user_data = &is_full;
}

static bool layout_playback_back_btn_creat(lv_obj_t *parent, void (*obj_click_up_callback)(lv_obj_t *))
{
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	if (obj == NULL)
	{
		printf("create cancel btn failed \n");
		return false;
	}

	lv_obj_set_size(obj, 36, 36);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_TOP_LEFT, 34, 24);
	lv_obj_set_ext_click_area(obj, 34, 34, 16, 22); // 扩展点击区域
	lv_obj_set_hidden(obj, true);

	static rom_bin_info image = rom_bin_info_get(ROM_UI_SMALL_ARROW_LEFT_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &image);
	lv_obj_set_style_local_pattern_align(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);

	lv_obj_set_style_local_bg_opa(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);

	static obj_click_data click_data = obj_click_data_up_create(NULL);
	click_data.up = obj_click_up_callback;
	obj_click_event_listen(obj, &click_data);

	return true;
}

static unsigned long long frist_down = 0;
static unsigned long long end_down = 0;
static bool msg_flag = false;
static bool x_or_v = true; // true: v, false: x
extern lv_obj_t *playback_cancel_btn;
extern lv_obj_t *playback_confirm_btn;
static void layout_playback_video_button_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	end_down = user_timestamp_us_get();

	if (key == KEY_1) // 切换视频间隔要大于500ms
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if ((end_down - frist_down) > 500)
		{
			if (msg_flag == false)
			{
				static rom_bin_info play_video = rom_bin_info_get(ROM_UI_INTERCOM_PLAY_PNG);
				lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &play_video);
				// lv_obj_t *left = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_left_btn);
				layout_video_left_btn_up_2();
			}
			else
			{
				lv_obj_set_state(playback_cancel_btn, LV_STATE_CHECKED);
				lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
				x_or_v = false;
			}
			frist_down = end_down;
		}
	}

	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		// lv_obj_t *delete = lv_obj_get_child_form_id(lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_head_cont), LAYOUT_PLAYBACK_VIDEO_DELETE_ID);
		if (msg_flag == false)
		{
			layout_video_delete_btn_up_2();
			static rom_bin_info confirm = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
			lv_obj_set_style_local_pattern_image(obj4, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &confirm);
			static rom_bin_info play_video = rom_bin_info_get(ROM_UI_INTERCOM_PLAY_PNG);
			lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &play_video);
			msg_flag = true;
		}
		else
		{
			static rom_bin_info del = rom_bin_info_get(ROM_UI_INTERCOM_DELETE_PNG);
			lv_obj_set_style_local_pattern_image(obj4, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &del);
			if (x_or_v == true)
			{
				layout_video_delete_msg_confirm_btn_up(playback_confirm_btn);
			}
			else
			{
				layout_video_delete_msg_cancel_btn_up(playback_cancel_btn);
			}
			msg_flag = false;
			x_or_v = true;
		}
		frist_down = end_down;
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if ((end_down - frist_down) > 500)
		{
			if (msg_flag == false)
			{
				static rom_bin_info play_video = rom_bin_info_get(ROM_UI_INTERCOM_PLAY_PNG);
				lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &play_video);
				// lv_obj_t *right = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_right_btn);
				layout_video_right_btn_up_2();
			}
			else
			{
				lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
				lv_obj_set_state(playback_confirm_btn, LV_STATE_CHECKED);
				x_or_v = true;
			}
			frist_down = end_down;
		}
	}
	if (key == KEY_2 && (end_down - frist_down) > 500)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if (msg_flag == false)
		{
			VIDEO_PLAY_STATUS status = video_play_status_get();
			if(status != VIDEO_PLAY_STATE_PLAY)
			{
				static rom_bin_info stop = rom_bin_info_get(ROM_UI_INTERCOM_STOP_PNG);
				lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &stop);
			}
			else
			{
				static rom_bin_info play_video = rom_bin_info_get(ROM_UI_INTERCOM_PLAY_PNG);
				lv_obj_set_style_local_pattern_image(obj2, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &play_video);
			}
			// lv_obj_t *play = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_play);
			layout_video_play_btn_up_2();
		}
	}
	if (key == KEY_5)
	{
		lv_obj_set_state(obj5, LV_STATE_PRESSED);
		// 防止退出花屏
		VIDEO_PLAY_STATUS video_state = video_play_status_get();
		if (video_state == VIDEO_PLAY_STATE_PLAY)
		{
			// lv_obj_t *play_btn = lv_obj_get_child_form_id(lv_scr_act(), video_scr_act_obj_id_play);
			layout_video_play_btn_up_2();
		}
		goto_layout(pLAYOUT(playback));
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

static void LAYOUT_ENTER_FUNC(playback_video)
{
	layout_sd_state_callback_register(layout_playback_sdcard_event);

	/***** 必须放在其他的控件的最下面层 *****/
	layout_video_screen_full_obj_create();

	/* 标题栏 */
	lv_obj_t *cont = layout_media_head_count_create(video_scr_act_obj_id_head_cont, LV_OPA_COVER);
	// setting_cancel_btn_create(layout_video_cancel_btn_up);
	layout_playback_back_btn_creat(cont, layout_video_cancel_btn_up);
	layout_media_info_label_create(cont, video_scr_act_obj_id_head_info_label);
	layout_video_delete_btn_create(cont);

	/* LAST & NEXT */
	playbacK_left_btn_create(video_scr_act_obj_id_left_btn, layout_video_left_btn_up, 0, 263, 78, 130);
	playback_right_btn_create(video_scr_act_obj_id_right_btn, layout_video_right_btn_up, 946, 263, 78, 130);

	layout_video_buttom_name_create();	 /* 文件名 */
	layout_video_play_btn_create();		 /* 中间的播放按钮 */
	layout_video_progress_bar_create();	 /* 进度条 */
	layout_video_timeout_label_create(); /* 时长 */

	layout_video_left_enable(true);
	layout_video_right_enable(true);
	layout_video_full_load();
	lv_layout_task_create(layout_play_state_task, 100, LV_TASK_PRIO_MID, NULL);
	lv_obj_click_down_callback_register(layout_video_click_down_func);

	/*button*/
	static rom_bin_info left = rom_bin_info_get(ROM_UI_INTERCOM_LEFT_PNG);
	static rom_bin_info confirm = rom_bin_info_get(ROM_UI_INTERCOM_DELETE_PNG); // ROM_UI_INTERCOM_DELETE_PNG
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_RIGHT_PNG);
	static rom_bin_info play = rom_bin_info_get(ROM_UI_INTERCOM_PLAY_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	button_tips_display(&left, &play, &right, &confirm, &back);
	layout_button_callback_register(layout_playback_video_button_cb);
	layout_video_full_refresh();
}

static void LAYOUT_QUIT_FUNC(playback_video)
{
	lv_obj_click_down_callback_register(layout_obj_click_down_func);
	video_play_stop();

	const layout *cur_layout = cur_layout_get();
	if ((cur_layout != pLAYOUT(playback)) && (cur_layout != pLAYOUT(playback_photo)))
	{
		thumb_media_close();
	}
	else if (cur_layout == pLAYOUT(playback))
	{
		lv_obj_invalidate(lv_scr_act());
	}

	standby_timer_restart(true);

	layout_sd_state_callback_register(NULL);

	layout_button_callback_register(NULL);
	msg_flag = false;
	x_or_v = true;
	frist_down = 0;
	end_down = 0;
}

CREATE_LAYOUT(playback_video);