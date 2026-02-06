#include "layout_define.h"
#include "media_thumb.h"
/*****  预览的文件类型 *****/
static file_type playback_media_type = FILE_TYPE_NONE;
/*****  总文件数目 *****/
static int playback_media_total = 0;
/*****  当前页面第一个的索引 *****/
static int playback_media_top = 0;
/*****  选中的索引 *****/
static int playback_pview_item = 0;
/*****  媒体文件路径 *****/
static char *playback_media_path = NULL;

typedef enum
{
	playback_scr_act_obj_id_cont_1 = 0x01,
	playback_scr_act_obj_id_cont_2,
	playback_scr_act_obj_id_cont_3,
	playback_scr_act_obj_id_cont_4,
	playback_scr_act_obj_id_cont_5,
	playback_scr_act_obj_id_cont_6,

	playback_scr_act_obj_id_right,
	playback_scr_act_obj_id_left,
	playback_scr_act_obj_id_total_label,
	playback_scr_act_obj_id_index_label,

	playback_scr_act_obj_loading,

	playback_info_cont_obj_id_type_obj,
	playback_info_cont_obj_id_name_label,
	playback_info_cont_obj_id_channel_label,

	playbck_cont_obj_id_new_obj,
	playbck_cont_obj_id_alarm_obj,
	playbck_cont_obj_id_play_obj,
	playbck_cont_obj_id_info_cont,

} playback_scr_act_obj_id;

#define LAYOUT_PLAYBACK_DELETE_OBJ_MSG_ID 18
#define LAYOUT_PLAYBACK_DELETE_ALL_ID 30

static int img_num = 0; // hlf:当前页数显示缩略图数量

static void playback_total_label_display(void);
/***
**   日期:2022-05-23 18:35:40
**   作者: leo.liu
**   函数作用：获取当前选中文件的索引
**   参数说明:
***/
int playback_pview_item_get(void)
{
	return playback_pview_item;
}

void playback_pview_item_set(int item)
{
	playback_pview_item = item;
}

/***
**   日期:2022-05-24 09:56:58
**   作者: leo.liu
**   函数作用：获取预览的类型
**   参数说明:
***/
file_type playback_pview_type_get(void)
{
	return playback_media_type;
}

/***
**   日期:2022-05-24 10:23:22
**   作者: leo.liu
**   函数作用：获取媒体根路径
**   参数说明:
***/
const char *playback_pview_path_get(void)
{
	return playback_media_path;
}

/***
**   日期:2022-05-24 10:51:04
**   作者: leo.liu
**   函数作用：获取媒体总数
**   参数说明:
***/
int playback_media_total_get(void)
{
	return playback_media_total;
}

/***
**   日期:2022-05-24 10:52:06
**   作者: leo.liu
**   函数作用：设置媒体总数
**   参数说明:
***/
void playback_media_total_set(int total)
{
	playback_media_total = total;
}

/***
**   日期:2022-05-24 11:35:47
**   作者: leo.liu
**   函数作用：获取预览页面的第一个索引
**   参数说明:
***/
int playback_media_top_get(void)
{
	return playback_media_top;
}

/***
**   日期:2022-05-24 11:36:23
**   作者: leo.liu
**   函数作用：设置预览页面的第一个索引
**   参数说明:
***/
void playback_media_top_set(int val)
{
	playback_media_top = val;
}

/***
**   日期:2022-05-24 10:55:48
**   作者: leo.liu
**   函数作用：获取当前媒体信息
**   参数说明:
***/
const file_info *playback_media_info_get(void)
{
	return media_file_info_get(playback_media_type, playback_pview_item);
}

/***
**   日期:2022-05-23 11:57:10
**   作者: leo.liu
**   函数作用：缩略图参数初始化
**   参数说明:
***/
void layout_playback_parm_init(void)
{
	if (media_sdcard_insert_check() == true)
	{
		playback_media_type = FILE_TYPE_VIDEO;
		playback_media_path = SD_MEDIA_PATH;
		LOG_WHITE("load sdcard file \n");
	}
	else
	{
		playback_media_type = FILE_TYPE_FLASH_PHOTO;
		playback_media_path = FLASH_PHOTO_PATH;
		LOG_WHITE("load flash file \n");
	}
	media_file_total_get(playback_media_type, &playback_media_total, NULL);
	playback_media_top = playback_media_total - 1;
	playback_pview_item = 0;
}

/***
**   日期:2022-05-23 14:16:47
**   作者: leo.liu
**   函数作用：被按下
**   参数说明:
***/
static void playback_thumb_obj_up(lv_obj_t *obj)
{
	for (int i = 0; i < 6; i++)
	{
		if (obj == lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_1 + i))
		{
			int index = playback_media_top - i;
			if ((index >= 0) && (index < playback_media_total))
			{
				playback_pview_item = index;
				const file_info *info = media_file_info_get(playback_media_type, index);
				if (info->type == FILE_TYPE_VIDEO)
				{
					goto_layout(pLAYOUT(playback_video));
				}
				else
				{
					goto_layout(pLAYOUT(playback_photo));
				}
				return;
			}
		}
	}
}

/***
**   日期:2022-05-23 13:57:17
**   作者: leo.liu
**   函数作用：创建显示容器基础函数
**   参数说明:
***/
static void playback_thumb_obj_base(int x, int y, int w, int h, playback_scr_act_obj_id id)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, id);
	lv_obj_set_pos(cont, x, y);
	lv_obj_set_size(cont, w, h);
	lv_obj_set_hidden(cont, true);
	lv_obj_set_style_local_bg_opa(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);
	lv_obj_set_style_local_border_width(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, 4);
	lv_obj_set_style_local_border_opa(cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_border_opa(cont, LV_CONT_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_style_local_border_color(cont, LV_CONT_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(THEME_COLOR));
	static obj_click_data click_data = obj_click_data_up_create(playback_thumb_obj_up);
	obj_click_event_listen(cont, &click_data);

	/* NEW */
	lv_obj_t *obj = lv_obj_create(cont, NULL);
	lv_obj_set_id(obj, playbck_cont_obj_id_new_obj);
	lv_obj_set_size(obj, 20, 20);
	lv_obj_align(obj, cont, LV_ALIGN_IN_TOP_RIGHT, -4, 4);
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 10);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFF0000));
	lv_obj_set_click(obj, false);

	/* EMERGENCY */
	obj = lv_obj_create(cont, NULL);
	lv_obj_set_id(obj, playbck_cont_obj_id_alarm_obj);
	lv_obj_set_size(obj, 48, 48);
	lv_obj_align(obj, cont, LV_ALIGN_IN_TOP_LEFT, 4, 4);
	lv_obj_set_click(obj, false);
	static rom_bin_info alarm_img = rom_bin_info_get(ROM_UI_25_PLAYBACK_EMERGENCY_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &alarm_img);

	/* THUMB PLAY */
	obj = lv_obj_create(cont, NULL);
	lv_obj_set_id(obj, playbck_cont_obj_id_play_obj);
	lv_obj_set_size(obj, 100, 100);
	lv_obj_align(obj, cont, LV_ALIGN_CENTER, 0, -20);
	lv_obj_set_click(obj, false);
	static rom_bin_info play_img = rom_bin_info_get(ROM_UI_MIDDLE_THUMB_PLAY_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &play_img);
	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 50);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_30);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));

	lv_obj_t *info_cont = lv_cont_create(cont, NULL);
	lv_obj_set_id(info_cont, playbck_cont_obj_id_info_cont);
	lv_obj_set_size(info_cont, w, 50);
	lv_obj_align(info_cont, cont, LV_ALIGN_IN_BOTTOM_MID, 0, 0);

	lv_obj_set_click(info_cont, false);
	lv_obj_set_style_local_bg_color(info_cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x00));
	lv_obj_set_style_local_bg_opa(info_cont, LV_CONT_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_30);

	/* IMG or VIDEO */
	obj = lv_obj_create(info_cont, NULL);
	lv_obj_set_id(obj, playback_info_cont_obj_id_type_obj);
	lv_obj_set_size(obj, 40, 40);
	lv_obj_align(obj, info_cont, LV_ALIGN_IN_LEFT_MID, 4, 0);
	lv_obj_set_click(obj, false);
	static rom_bin_info defaul_img = rom_bin_info_get(ROM_UI_38_LIST_VISITOR_IMG_PNG);
	static rom_bin_info defaul_video = rom_bin_info_get(ROM_UI_37_LIST_VISITOR_VIDEO_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &defaul_img);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, &defaul_video);

	/* NAME */
	lv_obj_t *label = lv_label_create(info_cont, NULL);
	lv_obj_set_id(label, playback_info_cont_obj_id_name_label);
	lv_label_set_long_mode(label, LV_LABEL_LONG_SROLL);
	lv_label_set_align(label, LV_LABEL_ALIGN_CENTER);
	lv_obj_set_size(label, 284, 40);
	lv_obj_align(label, obj, LV_ALIGN_OUT_RIGHT_MID, 4, 4);
	lv_obj_set_click(label, false);
}

/***
**   日期:2022-05-23 14:27:25
**   作者: leo.liu
**   函数作用：创建缩略图
**   参数说明:
***/
static void playback_thumb_obj_create(void)
{
	playback_thumb_obj_base(20, 80, 324, 220, playback_scr_act_obj_id_cont_1);
	playback_thumb_obj_base(350, 80, 324, 220, playback_scr_act_obj_id_cont_2);
	playback_thumb_obj_base(680, 80, 324, 220, playback_scr_act_obj_id_cont_3);
	playback_thumb_obj_base(20, 306, 324, 220, playback_scr_act_obj_id_cont_4);
	playback_thumb_obj_base(350, 306, 324, 220, playback_scr_act_obj_id_cont_5);
	playback_thumb_obj_base(680, 306, 324, 220, playback_scr_act_obj_id_cont_6);

	lv_obj_t *img1 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_1);
	lv_obj_set_state(img1, LV_STATE_CHECKED);
}

/***
**   日期:2022-05-23 14:42:55
**   作者: leo.liu
**   函数作用：文件信息显示
**   参数说明:
***/
static void layout_playback_info_display(lv_obj_t *parent, const file_info *pinfo)
{
	lv_obj_t *new = lv_obj_get_child_form_id(parent, playbck_cont_obj_id_new_obj);
	lv_obj_set_hidden(new, pinfo->is_new == true ? false : true);

	lv_obj_t *alarm = lv_obj_get_child_form_id(parent, playbck_cont_obj_id_alarm_obj);
	lv_obj_set_hidden(alarm, pinfo->mode == REC_MODE_ALARM ? false : true);

	lv_obj_t *play = lv_obj_get_child_form_id(parent, playbck_cont_obj_id_play_obj);
	lv_obj_set_hidden(play, pinfo->type == FILE_TYPE_VIDEO ? false : true);

	lv_obj_t *cont = lv_obj_get_child_form_id(parent, playbck_cont_obj_id_info_cont);
	lv_obj_t *type = lv_obj_get_child_form_id(cont, playback_info_cont_obj_id_type_obj);
	lv_obj_set_state(type, pinfo->type == FILE_TYPE_VIDEO ? LV_STATE_CHECKED : LV_STATE_DEFAULT);

	lv_obj_t *name = lv_obj_get_child_form_id(cont, playback_info_cont_obj_id_name_label);
	lv_label_set_text_fmt(name, "%s %s", (const char *)pinfo->file_name, lang_str_get(pinfo->ch + LAN_DOOR1 - 1));

	// lv_obj_t *ch = lv_obj_get_child_form_id(cont, playback_info_cont_obj_id_channel_label);
	// const char *pch = lang_str_get(pinfo->ch);
	// lv_label_set_text(ch, pch);
}

/***
**   日期:2022-05-23 13:48:09
**   作者: leo.liu
**   函数作用：缩略图显示
**   参数说明:
***/
#if 0
static void layout_playback_thumb_load(lv_task_t *task)
{
	thumb_media_buffer_clear();
	playback_scr_act_obj_id obj_id = playback_scr_act_obj_id_cont_1;
	for (int i = 0; i < 6; i++)
	{
		int index = playback_media_top - i;
		lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), obj_id + i);
		if (index < 0)
		{
			lv_obj_set_hidden(cont, true);
		}
		else
		{
			lv_obj_set_hidden(cont, false);

			const file_info *pinfo = media_file_info_get(playback_media_type, index);

			char file[128] = {0};
			strcpy(file, playback_media_path);

			strcat(file, pinfo->file_name);

			thumb_media_load(lv_obj_get_x(cont), lv_obj_get_y(cont), lv_obj_get_width(cont), lv_obj_get_height(cont), file);

			layout_playback_info_display(cont, pinfo);
		}
	}

	lv_task_del(task);

}
#endif
static void layout_playback_thumb_load(void)
{
	thumb_media_buffer_clear();
	playback_scr_act_obj_id obj_id = playback_scr_act_obj_id_cont_1;
	for (int i = 0; i < 6; i++)
	{
		int index = playback_media_top - i;
		lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), obj_id + i);
		if (index < 0)
		{
			lv_obj_set_hidden(cont, true);
		}
		else
		{
			lv_obj_set_hidden(cont, false);
			img_num++;

			const file_info *pinfo = media_file_info_get(playback_media_type, index);

			char file[128] = {0};
			strcpy(file, playback_media_path);

			strcat(file, pinfo->file_name);

			thumb_media_load(lv_obj_get_x(cont), lv_obj_get_y(cont), lv_obj_get_width(cont), lv_obj_get_height(cont), file);

			layout_playback_info_display(cont, pinfo);
		}
	}
}
/***
**   日期:2022-05-23 16:09:38
**   作者: leo.liu
**   函数作用：创建左右按钮
**   参数说明:
***/
static void playbacK_right_btn_up(lv_obj_t *obj)
{
	if (playback_media_total <= 6)
	{
		return;
	}
	playback_media_top -= 6;
	if (playback_media_top < 0)
	{
		playback_media_top = playback_media_total - 1;
	}
	printf("================%d\n", playback_media_top);
	// lv_task_t *task = lv_layout_task_create(layout_playback_thumb_load, 1000, LV_TASK_PRIO_MID, NULL);
	// lv_task_ready(task);
	img_num = 0;
	layout_playback_thumb_load();

	playback_total_label_display();
}

/***
**   日期:2022-05-24 10:37:20
**   作者: leo.liu
**   函数作用：创建下一个按钮
**   参数说明:
***/
void playback_right_btn_create(int obj_id, void (*callback)(lv_obj_t *), int x, int y, int w, int h)
{
	static obj_click_data click_data = obj_click_data_up_create(playbacK_right_btn_up);
	click_data.up = callback;
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, obj_id);
	lv_obj_set_top(obj, true);

	lv_obj_set_size(obj, w, h);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_RIGHT_MID, 0, 0);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_MIDDLE_THUMB_RIGHT_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	obj_click_event_listen(obj, &click_data);
	lv_obj_set_hidden(obj, playback_media_total > 6 ? false : true);
	lv_obj_set_hidden(obj, true);
}

static void playbacK_left_btn_up(lv_obj_t *obj)
{
	if (playback_media_total <= 6)
	{
		return;
	}
	playback_media_top += 6;
	if (playback_media_top >= playback_media_total)
	{
		playback_media_top = playback_media_total % 6 - 1;
		if (playback_media_top == -1)
		{
			playback_media_top = 5;
		}
	}
	// lv_task_t *task = lv_layout_task_create(layout_playback_thumb_load, 1000, LV_TASK_PRIO_MID, NULL);
	// lv_task_ready(task);
	img_num = 0;
	layout_playback_thumb_load();
	playback_total_label_display();
}

/***
**   日期:2022-05-24 10:36:17
**   作者: leo.liu
**   函数作用：创建上个按钮
**   参数说明:
***/
void playbacK_left_btn_create(int obj_id, void (*callback)(lv_obj_t *), int x, int y, int w, int h)
{
	static obj_click_data click_data = obj_click_data_up_create(playbacK_left_btn_up);
	click_data.up = callback;
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, obj_id);
	lv_obj_set_top(obj, true);

	lv_obj_set_size(obj, w, h);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_LEFT_MID, 0, 0);
	static rom_bin_info img = rom_bin_info_get(ROM_UI_MIDDLE_THUMB_LEFT_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	obj_click_event_listen(obj, &click_data);
	lv_obj_set_hidden(obj, playback_media_total > 6 ? false : true);
	lv_obj_set_hidden(obj, true);
}

/***
**   日期:2022-05-23 16:28:24
**   作者: leo.liu
**   函数作用：页面显示
**   参数说明:
***/
static void playback_total_label_display(void)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_total_label);
	lv_label_set_text(obj, lang_str_get(LAN_PLAYBACK));

	lv_obj_t *indev_label = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_index_label);
	lv_label_set_text_fmt(indev_label, "%04d/%04d", (playback_media_total - playback_media_top) / 6 + 1, (playback_media_total - 1) / 6 + 1);
}
/***
**   日期:2022-05-23 16:25:07
**   作者: leo.liu
**   函数作用：显示页面创建
**   参数说明:
***/
static void playback_total_label_create(void)
{
	lv_obj_t *obj = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, playback_scr_act_obj_id_total_label);
	lv_label_set_long_mode(obj, LV_LABEL_LONG_EXPAND);
	lv_obj_set_size(obj, 122, 35);
	lv_label_set_align(obj, LV_LABEL_ALIGN_CENTER);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_TOP_MID, 0, 24);
	lv_obj_set_auto_realign(obj, true);

	lv_obj_t *index_label = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_id(index_label, playback_scr_act_obj_id_index_label);
	lv_obj_set_size(index_label, 122, 35);
	lv_obj_set_pos(index_label, 873, 38);
	lv_obj_set_style_local_text_color(index_label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));

	lv_obj_set_style_local_text_font(obj, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_text_font(index_label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	playback_total_label_display();
}

static void playback_swap_btn_up(lv_obj_t *obj)
{
	LOG_WHITE("click \n");
	if (playback_media_type == FILE_TYPE_VIDEO)
	{
		LOG_WHITE("swap to flash \n");
		playback_media_type = FILE_TYPE_FLASH_PHOTO;
		playback_media_path = FLASH_PHOTO_PATH;
	}
	else if (playback_media_type == FILE_TYPE_FLASH_PHOTO)
	{
		LOG_WHITE("swap to sdcard \n");
		if (media_sdcard_insert_check() == true)
		{
			playback_media_type = FILE_TYPE_VIDEO;
			playback_media_path = SD_MEDIA_PATH;
		}
		else
		{
			LOG_WHITE("sdcard is not insert \n");

			return;
		}
	}

	thumb_media_close();

	media_file_total_get(playback_media_type, &playback_media_total, NULL);
	playback_media_top = playback_media_total - 1;
	playback_pview_item = 0;

	goto_layout(pLAYOUT(playback));
}

/*************************************************************************
 * @brief  预览界面切换路径(SD卡/FALSH)的按钮
 * @date   2022-10-15 09:08
 * @author xiaoele
 **************************************************************************/
static void playback_swap_btn_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(obj, 58, 58);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_TOP_RIGHT, -80, 16);
	lv_obj_set_hidden(obj, true);

	static obj_click_data click_data = obj_click_data_up_create(playback_swap_btn_up);
	obj_click_event_listen(obj, &click_data);

	static rom_bin_info img = rom_bin_info_get(ROM_UI_MONITOR_REFRESH_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
}

// static void playback_delete_btn_up(lv_obj_t *obj)
// {
// 	// LOG_WHITE("click \n");
// 	if(playback_media_type == FILE_TYPE_VIDEO)
// 	{
// 		media_file_delete_all(FILE_TYPE_VIDEO, true);

// 	}
// 	else if(playback_media_type == FILE_TYPE_FLASH_PHOTO )
// 	{
// 		media_file_delete_all(FILE_TYPE_PHOTO, false);
// 	}

// 	thumb_media_close();

// 	goto_layout(pLAYOUT(playback));

// }

/***
** 日期: 2022-05-04 08:45
** 作者: leo.liu
** 函数作用：加载动画任务创建
** 返回参数说明：
***/
static void setting_animation_task_create(lv_obj_t *parent)
{
	// int msg_id = 0;
	// if (type == 1)
	// {
	// msg_id = LAN_FMTING_SDCARD;
	// 	media_format_sd();
	// 	lv_layout_task_create(setting_format_sd_state_fmat_task, 1000, LV_TASK_PRIO_MID, parent);
	// }
	// else if ((type == 2) || (type == 3) || (type == 4))
	// {
	// msg_id = LAN_DELETE_FILE;
	// 	static char flag = 0x00;
	// 	flag = (type & 0x0F) | (media_sdcard_insert_check() ? 0x80 : 0x00);
	// 	lv_layout_task_create(setting_delete_media_file_task, 2000, LV_TASK_PRIO_MID, &flag);
	// }
	// else
	// {
	// 	return;
	// }
	if (playback_media_type == FILE_TYPE_VIDEO)
	{
		media_file_delete_all(FILE_TYPE_VIDEO, true);
		printf("====================>>>>>>>>>>delete_all_video\n");
	}
	else if (playback_media_type == FILE_TYPE_FLASH_PHOTO)
	{
		media_file_delete_all(FILE_TYPE_FLASH_PHOTO, false);
		printf("====================>>>>>>>>>>delete_all_photo\n");
	}

	thumb_media_close();
	layout_playback_parm_init();
	goto_layout(pLAYOUT(playback));
	// setting_msgdialog_msg_create(parent, lang_str_get(msg_id));

	// lv_obj_t *preload = lv_spinner_create(parent, NULL);
	// lv_obj_set_size(preload, 80, 80);
	// lv_obj_align(preload, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -30);

	// lv_obj_set_style_local_line_color(preload, LV_SPINNER_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0XDBB878));
	// lv_obj_set_style_local_line_color(preload, LV_SPINNER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0XFFFFFF));
	// lv_obj_set_style_local_line_width(preload, LV_SPINNER_PART_INDIC, LV_STATE_DEFAULT, 12);
	// lv_obj_set_style_local_line_width(preload, LV_SPINNER_PART_BG, LV_STATE_DEFAULT, 12);
}

static void setting_storage_format_sd_dialog_cancel_btn_up(lv_obj_t *obj)
{
	setting_msgdialog_msg_bg_delete(LAYOUT_PLAYBACK_DELETE_OBJ_MSG_ID);
}

static void setting_storage_format_sd_dialog_confirm_btn_up(lv_obj_t *obj)
{

	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_PLAYBACK_DELETE_OBJ_MSG_ID);

	if (cont == NULL)
	{
		return;
	}

	// setting_msgdialog_msg_bg_delete(LAYOUT_PLAYBACK_DELETE_OBJ_MSG_ID);
	lv_obj_clean(cont);
	setting_animation_task_create(cont);
}

static void playback_delete_all_btn_up(lv_obj_t *obj)
{

	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_PLAYBACK_DELETE_OBJ_MSG_ID);
	if (cont != NULL)
	{
		return;
	}

	cont = setting_msgdialog_msg_bg_create(LAYOUT_PLAYBACK_DELETE_OBJ_MSG_ID);

	setting_msgdialog_msg_confirm_and_cancel_btn_create(cont, setting_storage_format_sd_dialog_cancel_btn_up, setting_storage_format_sd_dialog_confirm_btn_up);

	setting_msgdialog_msg_create(cont, lang_str_get(PLAYBACK_DELETE_ALL));
}

/*************************************************************************
 * @brief  预览界面删除当前文件夹的文件
 * @date   2023-07-22 09:08
 * @author lfa
 **************************************************************************/
static void playback_delete_btn_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(obj, 58, 58);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_TOP_RIGHT, -12, 16);
	lv_obj_set_hidden(obj, true);
	lv_obj_set_id(obj, LAYOUT_PLAYBACK_DELETE_ALL_ID);

	static obj_click_data click_data = obj_click_data_up_create(playback_delete_all_btn_up);
	obj_click_event_listen(obj, &click_data);

	static rom_bin_info img = rom_bin_info_get(ROM_UI_PLAYPACK_DELETE_PNG);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
}

/*************************************************************************
 * @brief  预览界面SD卡丢失/连接
 * @date   2022-10-17 10:05
 * @author xiaoele
 **************************************************************************/
void layout_playback_sdcard_event(void)
{
	if (media_sdcard_insert_check() == true)
	{
		LOG_WHITE("sdcard insert \n");
	}
	else
	{
		LOG_RED("sdcard disconnect! \n");
	}

	layout_playback_parm_init();
	goto_layout(pLAYOUT(playback));
}

static void selete_img_outline_display(int img_flag)
{
	lv_obj_t *img1 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_1);
	lv_obj_t *img2 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_2);
	lv_obj_t *img3 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_3);
	lv_obj_t *img4 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_4);
	lv_obj_t *img5 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_5);
	lv_obj_t *img6 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_6);

	switch (img_flag)
	{
	case 0:
		lv_obj_set_state(img1, LV_STATE_CHECKED);
		lv_obj_set_state(img2, LV_STATE_DEFAULT);
		lv_obj_set_state(img3, LV_STATE_DEFAULT);
		lv_obj_set_state(img4, LV_STATE_DEFAULT);
		lv_obj_set_state(img5, LV_STATE_DEFAULT);
		lv_obj_set_state(img6, LV_STATE_DEFAULT);
		break;
	case 1:
		lv_obj_set_state(img1, LV_STATE_DEFAULT);
		lv_obj_set_state(img2, LV_STATE_CHECKED);
		lv_obj_set_state(img3, LV_STATE_DEFAULT);
		lv_obj_set_state(img4, LV_STATE_DEFAULT);
		lv_obj_set_state(img5, LV_STATE_DEFAULT);
		lv_obj_set_state(img6, LV_STATE_DEFAULT);
		break;
	case 2:
		lv_obj_set_state(img1, LV_STATE_DEFAULT);
		lv_obj_set_state(img2, LV_STATE_DEFAULT);
		lv_obj_set_state(img3, LV_STATE_CHECKED);
		lv_obj_set_state(img4, LV_STATE_DEFAULT);
		lv_obj_set_state(img5, LV_STATE_DEFAULT);
		lv_obj_set_state(img6, LV_STATE_DEFAULT);
		break;
	case 3:
		lv_obj_set_state(img1, LV_STATE_DEFAULT);
		lv_obj_set_state(img2, LV_STATE_DEFAULT);
		lv_obj_set_state(img3, LV_STATE_DEFAULT);
		lv_obj_set_state(img4, LV_STATE_CHECKED);
		lv_obj_set_state(img5, LV_STATE_DEFAULT);
		lv_obj_set_state(img6, LV_STATE_DEFAULT);
		break;
	case 4:
		lv_obj_set_state(img1, LV_STATE_DEFAULT);
		lv_obj_set_state(img2, LV_STATE_DEFAULT);
		lv_obj_set_state(img3, LV_STATE_DEFAULT);
		lv_obj_set_state(img4, LV_STATE_DEFAULT);
		lv_obj_set_state(img5, LV_STATE_CHECKED);
		lv_obj_set_state(img6, LV_STATE_DEFAULT);
		break;
	case 5:
		lv_obj_set_state(img1, LV_STATE_DEFAULT);
		lv_obj_set_state(img2, LV_STATE_DEFAULT);
		lv_obj_set_state(img3, LV_STATE_DEFAULT);
		lv_obj_set_state(img4, LV_STATE_DEFAULT);
		lv_obj_set_state(img5, LV_STATE_DEFAULT);
		lv_obj_set_state(img6, LV_STATE_CHECKED);
		break;
	default:
		break;
	}
}

static int img_flag = 0;
static bool msg_flag = false;
static bool thumb_create_flag = false;//缩略图创建标志
static bool x_or_v = true; // true: v, false: x
extern lv_obj_t *playback_cancel_btn;
extern lv_obj_t *playback_confirm_btn;
static void layout_playback_button_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	if (key == KEY_1 && thumb_create_flag == true)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if (msg_flag == false)
		{
			img_flag--;
			if (img_flag < 0) // 上一页
			{
				img_flag = 0;
				if (playback_media_total >= 1)
				{
					lv_obj_t *left = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_left);
					playbacK_left_btn_up(left);
				}
			}
			if (playback_media_total >= 1)
				selete_img_outline_display(img_flag);
		}
		else
		{
			lv_obj_set_state(playback_cancel_btn, LV_STATE_CHECKED);
			lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
			x_or_v = false;
		}
	}
	if (key == KEY_2 && thumb_create_flag == true)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if (msg_flag == false)
		{
			if (img_flag == 0)
			{
				lv_obj_t *img1 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_1);
				playback_thumb_obj_up(img1);
			}
			else if (img_flag == 1)
			{
				lv_obj_t *img2 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_2);
				playback_thumb_obj_up(img2);
			}
			else if (img_flag == 2)
			{
				lv_obj_t *img3 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_3);
				playback_thumb_obj_up(img3);
			}
			else if (img_flag == 3)
			{
				lv_obj_t *img4 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_4);
				playback_thumb_obj_up(img4);
			}
			else if (img_flag == 4)
			{
				lv_obj_t *img5 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_5);
				playback_thumb_obj_up(img5);
			}
			else if (img_flag == 5)
			{
				lv_obj_t *img6 = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_cont_6);
				playback_thumb_obj_up(img6);
			}
		}
		else
		{
			if (x_or_v == false)
				setting_storage_format_sd_dialog_cancel_btn_up(playback_cancel_btn);
			else
				setting_storage_format_sd_dialog_confirm_btn_up(playback_confirm_btn);
			msg_flag = false;
			x_or_v = true;
		}
	}
	if (key == KEY_3 && thumb_create_flag == true)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if (msg_flag == false)
		{
			img_flag++;
			if (img_flag > img_num - 1) // 下一页 img_flag:0~5, img_num:1~6
			{
				img_flag = 0;
				if (playback_media_total >= 1)
				{
					lv_obj_t *right = lv_obj_get_child_form_id(lv_scr_act(), playback_scr_act_obj_id_right);
					playbacK_right_btn_up(right);
				}
			}
			if (playback_media_total >= 1)
				selete_img_outline_display(img_flag);
		}
		else
		{
			lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
			lv_obj_set_state(playback_confirm_btn, LV_STATE_CHECKED);
			x_or_v = true;
		}
	}
	if (key == KEY_4 && thumb_create_flag == true)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		playback_delete_btn_create();
		lv_obj_t *delete = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_PLAYBACK_DELETE_ALL_ID);
		playback_delete_all_btn_up(delete);
		msg_flag = true;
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

// static void thumb_media_open_task(lv_task_t *task)
// {
// 	static uint8_t i = 0;
// 	i++;
// 	if(i == 1)
// 	{
// 		thumb_media_open();
// 		playback_thumb_obj_create();
// 		layout_playback_thumb_load();

// 		playbacK_left_btn_create(playback_scr_act_obj_id_left, playbacK_left_btn_up, 0, 263, 78, 130);		/* [←] */
// 		playback_right_btn_create(playback_scr_act_obj_id_right, playbacK_right_btn_up, 946, 263, 78, 130); /* [→] */
// 		thumb_create_flag = true;
// 	}
// 	else
// 	{
// 		i = 0;
// 		backlight_enable(true);
// 		lv_task_del(task);
// 	}
// }

static void LAYOUT_ENTER_FUNC(playback)
{
	LOG_WHITE("enter type:%s \n", playback_media_type == FILE_TYPE_VIDEO ? "VIDEO" : "FLASH PHOTO");
	layout_sd_state_callback_register(layout_playback_sdcard_event);

	fb_gui_layer_rect_fill(0x00, 0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	thumb_media_buffer_clear(); // 列表上方出现马赛克，对比美欧模拟，看看是不是顺序问题

	setting_cancel_btn_create(NULL);
	playback_total_label_create();
	playback_swap_btn_create();
	// playback_delete_btn_create();
	if (playback_media_total >= 1)
	{
		// lv_layout_task_create(thumb_media_open_task, 300, LV_TASK_PRIO_MID, NULL);//
		thumb_media_open();
		playback_thumb_obj_create();
		layout_playback_thumb_load();

		playbacK_left_btn_create(playback_scr_act_obj_id_left, playbacK_left_btn_up, 0, 263, 78, 130);		/* [←] */
		playback_right_btn_create(playback_scr_act_obj_id_right, playbacK_right_btn_up, 946, 263, 78, 130); /* [→] */
		thumb_create_flag = true;
	}
	else
	{
		backlight_enable(true);
	}

	static rom_bin_info left = rom_bin_info_get(ROM_UI_INTERCOM_LEFT_PNG);
	static rom_bin_info confirm = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_RIGHT_PNG);
	static rom_bin_info delete = rom_bin_info_get(ROM_UI_INTERCOM_DELETE_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&left, &confirm, &right, &delete, &back);

	layout_button_callback_register(layout_playback_button_cb);
}

// static void playback_close_media(lv_task_t *task)
// {
// 	LOG_WHITE("close media \n");
// 	thumb_media_close();
// 	lv_task_del(task);
// }

static void LAYOUT_QUIT_FUNC(playback)
{
	const layout *cur_layout = cur_layout_get();
	// if ((cur_layout != pLAYOUT(playback_photo)) && (cur_layout != pLAYOUT(playback_video)) && (cur_layout != pLAYOUT(playback)) )
	// {
	// 	lv_task_t *task = lv_layout_task_create(playback_close_media, 1000, LV_TASK_PRIO_MID, NULL);
	// 	lv_task_ready(task);
	// }
	if ((cur_layout != pLAYOUT(playback_photo)) && (cur_layout != pLAYOUT(playback_video)) && (cur_layout != pLAYOUT(playback)))
	{
		thumb_media_close();
	}
	layout_sd_state_callback_register(NULL);

	layout_button_callback_register(NULL);
	img_flag = 0;
	img_num = 0;
	x_or_v = true;
	msg_flag = false;
	thumb_create_flag = false;
}

CREATE_LAYOUT(playback);