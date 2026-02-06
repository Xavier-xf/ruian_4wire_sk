#include "layout_define.h"
#include <sys/statfs.h>


#define LAYOUT_SETTING_STORAGE_OBJ_MSG_ID 0X01

#define LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_1_ID 0x03
#define LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_2_ID 0x04

#define LAYOUT_SETTING_STORAGE_OBJ_FORMAT_SD_ID 0x05
#define LAYOUT_SETTING_STORAGE_OBJ_DELETE_ID 0x06
#define LAYOUT_SETTING_STORAGE_OBJ_BG 0x07

extern lv_obj_t* playback_cancel_btn;
extern lv_obj_t* playback_confirm_btn;

static void msg_bg_create()
{
	lv_obj_t *bg = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(bg, 1024, 600);
	lv_obj_set_pos(bg, 0, 0);
	lv_obj_set_id(bg, LAYOUT_SETTING_STORAGE_OBJ_BG);
	lv_obj_set_style_local_bg_color(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x000000));
	lv_obj_set_style_local_bg_opa(bg, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_80);
}
/***
**   日期:2022-05-23 09:57:36
**   作者: leo.liu
**   函数作用：sd卡格式化检测任务
**   参数说明:
***/
static bool media_file_deleting = false;//是否正在删除文件,格式化sd卡
static void setting_format_sd_state_fmat_task(lv_task_t *task)
{
	if (media_format_sd_state() == false)
	{
		// lv_obj_t *parent = (lv_obj_t *)task->user_data;
		setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
		
		msg_toast("", 0, 0, 0);
		media_file_deleting = false;
		lv_task_del(task);
	}
}
/***
**   日期:2022-06-15 11:09:46
**   作者: leo.liu
**   函数作用：删除文件
**   参数说明:
***/
static void setting_delete_media_file_task(lv_task_t *task)
{
	char flag = *((char *)task->user_data);
	file_type type = flag & 0x80 ? FILE_TYPE_VIDEO : FILE_TYPE_FLASH_PHOTO;
	char value = flag & 0x0F;
	if (type == FILE_TYPE_FLASH_PHOTO)
	{
		media_file_delete_all(FILE_TYPE_FLASH_PHOTO, true);
	}
	else if (value == 4)
	{
		media_file_delete_all(FILE_TYPE_VIDEO, true);
	}
	else if (value == 3)
	{
		media_file_delete_all(FILE_TYPE_VIDEO, false);
	}
	else if (value == 2)
	{
		media_file_delete_all(FILE_TYPE_PHOTO, false);
	}
	media_file_deleting = false;
	setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
	
	msg_toast("", 0, 0, 0);
	lv_task_del(task);
}
/***
** 日期: 2022-05-04 08:45
** 作者: leo.liu
** 函数作用：加载动画任务创建
** 返回参数说明：
** type 1：sd format
** type 2:delete photo
** type 3:delete video
** type 4:delete all
***/
static void setting_animation_task_create(lv_obj_t *parent, int type)
{
	int msg_id = 0;
	if (type == 1)
	{
		msg_id = LAN_FMTING_SDCARD;
		media_format_sd();
		lv_layout_task_create(setting_format_sd_state_fmat_task, 1000, LV_TASK_PRIO_MID, parent);
	}
	else if ((type == 2) || (type == 3) || (type == 4))
	{
		msg_id = LAN_DELETE_FILE;
		static char flag = 0x00;
		flag = (type & 0x0F) | (media_sdcard_insert_check() ? 0x80 : 0x00);
		lv_layout_task_create(setting_delete_media_file_task, 2000, LV_TASK_PRIO_MID, &flag);
	}
	else
	{
		return;
	}

	setting_msgdialog_msg_create(parent, lang_str_get(msg_id));

	lv_obj_t *preload = lv_spinner_create(parent, NULL);
	lv_obj_set_size(preload, 80, 80);
	lv_obj_align(preload, NULL, LV_ALIGN_IN_BOTTOM_MID, 0, -30);

	lv_obj_set_style_local_line_color(preload, LV_SPINNER_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0XDBB878));
	lv_obj_set_style_local_line_color(preload, LV_SPINNER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0XFFFFFF));
	lv_obj_set_style_local_line_width(preload, LV_SPINNER_PART_INDIC, LV_STATE_DEFAULT, 12);
	lv_obj_set_style_local_line_width(preload, LV_SPINNER_PART_BG, LV_STATE_DEFAULT, 12);
}

/***
** 日期: 2022-04-29 15:51
** 作者: leo.liu
** 函数作用：格式化SD卡的返回按钮
** 返回参数说明：
***/
static void setting_storage_format_sd_dialog_cancel_btn_up(lv_obj_t *obj)
{
	lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_BG));
	setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
}

/***
** 日期: 2022-04-29 15:52
** 作者: leo.liu
** 函数作用：格式化SD卡的确认按钮
** 返回参数说明：
***/
static void setting_storage_format_sd_dialog_confirm_btn_up(lv_obj_t *obj)
{
	lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_BG));
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
	if (cont == NULL)
	{
		return;
	}
	lv_obj_clean(cont);

	setting_animation_task_create(cont, 1);
}

/***
** 日期: 2022-05-04 08:39
** 作者: leo.liu
** 函数作用：格式化sd卡选项按钮点击事件
** 返回参数说明：
***/
static void setting_storage_format_sd_btn_up(lv_obj_t *obj)
{
	if (media_sdcard_insert_check() == false)
	{
		msg_toast(lang_str_get(SDCARD_NOT_FOUND), 2, 0, 0);
		return;
	}

	msg_bg_create();
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
	if (cont != NULL)
	{
		return;
	}

	cont = setting_msgdialog_msg_bg_create(LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);

	setting_msgdialog_msg_confirm_and_cancel_btn_create(cont, setting_storage_format_sd_dialog_cancel_btn_up, setting_storage_format_sd_dialog_confirm_btn_up);

	setting_msgdialog_msg_create(cont, lang_str_get(LAN_FMT_SDCARD));
}

/***
** 日期: 2022-04-29 15:41
** 作者: leo.liu
** 函数作用：创建格式话SD卡按钮
** 返回参数说明：
***/
static void setting_storage_format_sd_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_storage_format_sd_btn_up);
	lv_obj_t* obj = setting_right_btn_base_create(NULL, 346, 75*1, 622, 75,
								  lang_str_get(LAN_FMT_SDCARD),
								  NULL, &click_data, 0);
	lv_obj_set_id(obj, LAYOUT_SETTING_STORAGE_OBJ_FORMAT_SD_ID);
}

/***
** 日期: 2022-05-04 08:40
** 作者: leo.liu
** 函数作用：删除选项选中框点击事件
** 返回参数说明：
***/
static void setting_storage_delete_chcekbox_up(lv_obj_t *obj)
{
	if ((obj->obj_id == LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_1_ID) && (media_sdcard_insert_check() == false))
	{
		lv_checkbox_set_checked(obj, false);
		msg_toast(lang_str_get(SDCARD_NOT_FOUND), 2, 0, 0);
	}
}

/***
** 日期: 2022-04-29 15:51
** 作者: leo.liu
** 函数作用：文件删除消息框的返回按钮
** 返回参数说明：
***/
static void setting_storage_del_file_dialog_cancel_btn_up(lv_obj_t *obj)
{
	lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_BG));
	setting_msgdialog_msg_bg_delete(LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
}

/***
** 日期: 2022-05-04 09:39
** 作者: leo.liu
** 函数作用：删除消息框选中框类型获取
** 返回参数说明：
***/
static int setting_storage_delete_file_checkbox_select_type_get(void)
{
	lv_obj_t *msg_obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
	if (msg_obj == NULL)
	{
		printf("find LAYOUT_SETTING_STORAGE_OBJ_MSG_ID failed \n");
		return -1;
	}

	lv_obj_t *checkbox_1 = lv_obj_get_child_form_id(msg_obj, LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_1_ID);
	if (checkbox_1 == NULL)
	{
		printf("find LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_1_ID failed \n");
		return -1;
	}

	lv_obj_t *checkbox_2 = lv_obj_get_child_form_id(msg_obj, LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_2_ID);
	if (checkbox_2 == NULL)
	{
		printf("find LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_2_ID failed \n");
		return -1;
	}

	int value = 0;
	if (lv_checkbox_get_state(checkbox_1) == LV_BTN_STATE_CHECKED_RELEASED)
	{
		value = 3;
	}

	if (lv_checkbox_get_state(checkbox_2) == LV_BTN_STATE_CHECKED_RELEASED)
	{
		value = value == 3 ? 4 : 2;
	}

	return value;
}

/***
** 日期: 2022-04-29 17:28
** 作者: leo.liu
** 函数作用：文件删除消息框的确认按钮
** 返回参数说明：
***/
static void setting_storage_del_file_dialog_confirm_btn_up(lv_obj_t *obj)
{
	lv_obj_del(lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_BG));
	lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
	if (cont == NULL)
	{
		return;
	}

	int value = setting_storage_delete_file_checkbox_select_type_get();
	printf("==========value:%d\n", value);
	if (value <= 0)
	{
		return;
	}

	lv_obj_clean(cont);

	setting_animation_task_create(cont, value);
}

/***
** 日期: 2022-04-29 16:49
** 作者: leo.liu
** 函数作用:删除按钮消息框的按键矩阵创建
** 返回参数说明：
***/
#define SETTING_STROAGE_CHECKBOX_CONT1_ID 0X20
#define SETTING_STROAGE_CHECKBOX_CONT2_ID 0X21
static bool setting_storage_delete_chcekbox_create(lv_obj_t *prarent)
{
	lv_obj_t* checkbox_cont1 = lv_obj_create(prarent, NULL);
	lv_obj_set_id(checkbox_cont1, SETTING_STROAGE_CHECKBOX_CONT1_ID);
	lv_obj_set_size(checkbox_cont1, 410, 70);
	lv_obj_align(checkbox_cont1, prarent, LV_ALIGN_IN_TOP_MID, 0, 29);
	lv_obj_set_style_local_bg_color(checkbox_cont1, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0xa0a0a0));
	lv_obj_set_style_local_bg_opa(checkbox_cont1, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_bg_opa(checkbox_cont1, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);
	lv_obj_set_state(checkbox_cont1, LV_STATE_CHECKED);

	lv_obj_t *checkbox = lv_checkbox_create(prarent, NULL);
	if (checkbox == NULL)
	{
		printf("storage recrod create checkbox failed \n");
		return false;
	}
	lv_obj_set_id(checkbox, LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_1_ID);
	lv_obj_set_pos(checkbox, 66, 29);
	lv_obj_set_size(checkbox, 376, 70);

	static rom_bin_info image_off = rom_bin_info_get(ROM_UI_SMALL_CHECKBOX_NO_PNG);
	static rom_bin_info image_on = rom_bin_info_get(ROM_UI_SMALL_CHECKBOX_CK_PNG);
	lv_obj_set_style_local_pattern_image(checkbox, LV_CHECKBOX_PART_BG, LV_STATE_DEFAULT, &image_off);
	lv_obj_set_style_local_pattern_align(checkbox, LV_CHECKBOX_PART_BG, LV_STATE_DEFAULT, LV_ALIGN_IN_LEFT_MID);
	lv_obj_set_style_local_pattern_image(checkbox, LV_CHECKBOX_PART_BG, LV_STATE_CHECKED, &image_on);
	lv_obj_set_style_local_pattern_align(checkbox, LV_CHECKBOX_PART_BG, LV_STATE_CHECKED, LV_ALIGN_IN_LEFT_MID);
	// lv_obj_set_style_local_value_font(checkbox, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));
	lv_obj_set_style_local_text_font(checkbox, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));

	
	static obj_click_data click_data = obj_click_data_up_create(setting_storage_delete_chcekbox_up);
	obj_click_event_listen(checkbox, &click_data);
	lv_checkbox_set_text(checkbox, lang_str_get(LAN_VIDEO));

	lv_obj_t* checkbox_cont2 = lv_obj_create(prarent, NULL);
	lv_obj_set_id(checkbox_cont2, SETTING_STROAGE_CHECKBOX_CONT2_ID);
	lv_obj_set_size(checkbox_cont2, 410, 70);
	lv_obj_align(checkbox_cont2, prarent, LV_ALIGN_IN_TOP_MID, 0, 138);
	lv_obj_set_style_local_bg_color(checkbox_cont2, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0xa0a0a0));
	lv_obj_set_style_local_bg_opa(checkbox_cont2, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);
	lv_obj_set_style_local_bg_opa(checkbox_cont2, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, LV_OPA_100);

	lv_obj_t *checkbox_2 = lv_checkbox_create(prarent, checkbox);
	lv_obj_set_id(checkbox_2, LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_2_ID);
	lv_obj_set_pos(checkbox_2, 66, 138);
	lv_obj_set_size(checkbox_2, 376, 70);
	obj_click_event_listen(checkbox_2, &click_data);
	lv_checkbox_set_text(checkbox_2, lang_str_get(LAN_PHOTO));
	return true;
}

/***
** 日期: 2022-05-04 08:41
** 作者: leo.liu
** 函数作用：删除选项按钮事件
** 返回参数说明：
***/
static void setting_storage_delete_file_btn_up(lv_obj_t *obj)
{
	msg_bg_create();
	/***** 消息框存在，则不再做任何处理 *****/
	lv_obj_t *msg_obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
	if (msg_obj != NULL)
	{
		return;
	}

	msg_obj = setting_msgdialog_msg_bg_create(LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
	setting_msgdialog_msg_confirm_and_cancel_btn_create(msg_obj, setting_storage_del_file_dialog_cancel_btn_up, setting_storage_del_file_dialog_confirm_btn_up);
	lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
	setting_storage_delete_chcekbox_create(msg_obj);
}
/***
** 日期: 2022-04-29 15:45
** 作者: leo.liu
** 函数作用：文件删除按钮创建
** 返回参数说明：
***/
static void setting_storage_delete_file_btn_create(void)
{
	static obj_click_data click_data = obj_click_data_up_create(setting_storage_delete_file_btn_up);
	lv_obj_t* obj = setting_right_btn_base_create(NULL, 346, 75*2, 622, 75,
								  lang_str_get(LAN_DELETE_OPTION),
								  NULL, &click_data, 0);
	lv_obj_set_id(obj, LAYOUT_SETTING_STORAGE_OBJ_DELETE_ID);
} 


static bool x_or_v = true;
static void msg_obj_flag(bool type, int flag)//type: true->format, false->delete
{
	if(type == true)
	{
		if(flag == 0)
		{
			lv_obj_set_state(playback_cancel_btn, LV_STATE_CHECKED);
			lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
			x_or_v = false;
		}
		else if(flag == 1)
		{
			lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
			lv_obj_set_state(playback_confirm_btn, LV_STATE_CHECKED);
			x_or_v = true;
		}
	}
}

static void delete_msg_obj_selete(int delete_msg_obj_flag)
{
	lv_obj_t *msg_obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
	lv_obj_t *checkbox_cont1 = lv_obj_get_child_form_id(msg_obj, SETTING_STROAGE_CHECKBOX_CONT1_ID);
	lv_obj_t *checkbox_cont2 = lv_obj_get_child_form_id(msg_obj, SETTING_STROAGE_CHECKBOX_CONT2_ID);
	
	if(delete_msg_obj_flag == 0)
	{
		lv_obj_set_state(checkbox_cont1, LV_STATE_CHECKED);
		lv_obj_set_state(checkbox_cont2, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
	}
	else if(delete_msg_obj_flag == 1)
	{
		lv_obj_set_state(checkbox_cont1, LV_STATE_DEFAULT);
		lv_obj_set_state(checkbox_cont2, LV_STATE_CHECKED);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
	}
	else if(delete_msg_obj_flag == 2)
	{
		lv_obj_set_state(checkbox_cont1, LV_STATE_DEFAULT);
		lv_obj_set_state(checkbox_cont2, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_CHECKED);
	}
	else if(delete_msg_obj_flag == 3)
	{
		lv_obj_set_state(checkbox_cont1, LV_STATE_DEFAULT);
		lv_obj_set_state(checkbox_cont2, LV_STATE_DEFAULT);
		lv_obj_set_state(playback_cancel_btn, LV_STATE_CHECKED);
		lv_obj_set_state(playback_confirm_btn, LV_STATE_DEFAULT);
	}
}

static bool msg_flag = false;
static int delete_msg_obj_flag = 0;
static void delete_msg_obj_btn_up(int delete_obj_flag)
{
	lv_obj_t *msg_obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_MSG_ID);
	lv_obj_t *checkbox1 = lv_obj_get_child_form_id(msg_obj, LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_1_ID);
	lv_obj_t *checkbox2 = lv_obj_get_child_form_id(msg_obj, LAYOUT_SETTING_STORAGE_OBJ_CHCKBOX_2_ID);
	
	if(delete_obj_flag == 0)
	{
		// setting_storage_delete_chcekbox_up(checkbox1);
		if(lv_checkbox_is_checked(checkbox1) == true)
		{
			lv_checkbox_set_checked(checkbox1, false);
		}
		else
		{
			lv_checkbox_set_checked(checkbox1, true);
		}
	}
	else if(delete_obj_flag == 1)
	{
		// setting_storage_delete_chcekbox_up(checkbox2);
		if(lv_checkbox_is_checked(checkbox2) == true)
		{
			lv_checkbox_set_checked(checkbox2, false);
		}
		else
		{
			lv_checkbox_set_checked(checkbox2, true);
		}
	}
	else if(delete_obj_flag == 2)
	{
		if(lv_checkbox_is_checked(checkbox1) == false && lv_checkbox_is_checked(checkbox2) == false)
		{
			setting_storage_del_file_dialog_cancel_btn_up(playback_cancel_btn);
			msg_flag = false;
			delete_msg_obj_flag = 0;
			return;
		}
		setting_storage_del_file_dialog_confirm_btn_up(playback_confirm_btn);
		msg_flag = false;
		media_file_deleting = true;
	}
	else if(delete_obj_flag == 3)
	{
		setting_storage_del_file_dialog_cancel_btn_up(playback_cancel_btn);
		msg_flag = false;
		delete_msg_obj_flag = 0;
	}
}

static bool selete_right_flag = false;
static bool right_obj_flag = false;
extern int setting_modules_flag;//设置界面模块选择标志
static void layout_setting_storage_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	lv_obj_t *storage1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_FORMAT_SD_ID);
	lv_obj_t *storage2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_STORAGE_OBJ_DELETE_ID);

	if (key == KEY_1 && media_file_deleting == false)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
		if(selete_right_flag == false && msg_flag == false)
		{
			setting_modules_flag--;
			if(setting_modules_flag < 0)
				setting_modules_flag = 5;
			setting_goto_layout(setting_modules_flag);
		}
		else if(selete_right_flag == true && msg_flag == false)
		{
			right_obj_flag = !right_obj_flag;
			if(right_obj_flag)
			{
				lv_obj_set_state(storage2, LV_STATE_CHECKED);
				lv_obj_set_state(storage1, LV_STATE_DEFAULT);
			}
			else
			{
				lv_obj_set_state(storage1, LV_STATE_CHECKED);
				lv_obj_set_state(storage2, LV_STATE_DEFAULT);
			}
		}
		else if(msg_flag == true)
		{
			if(right_obj_flag == false)
			{
				msg_obj_flag(true, 0);
			}
			else if(right_obj_flag == true)
			{
				delete_msg_obj_flag--;
				if(delete_msg_obj_flag < 0)
					delete_msg_obj_flag = 3;
				delete_msg_obj_selete(delete_msg_obj_flag);
			}
		}
	}
	if (key == KEY_2 && media_file_deleting == false)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
		if(selete_right_flag == false && msg_flag == false)
		{
			selete_right_flag = true;
			lv_obj_set_state(storage1, LV_STATE_CHECKED);
		}
		else if(selete_right_flag == true && msg_flag == false)
		{
			if(right_obj_flag)
			{
				setting_storage_delete_file_btn_up(storage2);
				msg_flag = true;
			}
			else
			{
				setting_storage_format_sd_btn_up(storage1);
				if (media_sdcard_insert_check() == true)//插卡才会显示消息框
					msg_flag = true;
			}
		}
		else if(msg_flag == true)
		{
			if(right_obj_flag == false)
			{
				if(x_or_v == true)
				{
					setting_storage_format_sd_dialog_confirm_btn_up(playback_confirm_btn);
					media_file_deleting = true;
				}
				else if(x_or_v == false)
				{
					setting_storage_format_sd_dialog_cancel_btn_up(playback_cancel_btn);
				}
				msg_flag = false;
				x_or_v = true;
			}
			else if(right_obj_flag == true)
			{
				delete_msg_obj_btn_up(delete_msg_obj_flag);
				// delete_msg_obj_flag = 0;
			}
		}
	}
	if (key == KEY_3 && media_file_deleting == false)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
		if(selete_right_flag == false && msg_flag == false)
		{
			setting_modules_flag++;
			if(setting_modules_flag > 5)
				setting_modules_flag = 0;
			setting_goto_layout(setting_modules_flag);
		}
		else if(selete_right_flag == true && msg_flag == false)
		{
			right_obj_flag = !right_obj_flag;
			if(right_obj_flag)
			{
				lv_obj_set_state(storage2, LV_STATE_CHECKED);
				lv_obj_set_state(storage1, LV_STATE_DEFAULT);
			}
			else
			{
				lv_obj_set_state(storage1, LV_STATE_CHECKED);
				lv_obj_set_state(storage2, LV_STATE_DEFAULT);
			}
		}
		else if(msg_flag == true)
		{
			if(right_obj_flag == false)
			{
				msg_obj_flag(true, 1);
			}
			else if(right_obj_flag == true)
			{
				delete_msg_obj_flag++;
				if(delete_msg_obj_flag > 3)
					delete_msg_obj_flag = 0;
				delete_msg_obj_selete(delete_msg_obj_flag);
			}
		}
	}
	if (key == KEY_4 && media_file_deleting == false)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		if(msg_flag == false)
		{
			lv_obj_set_state(storage1, LV_STATE_DEFAULT);
			lv_obj_set_state(storage2, LV_STATE_DEFAULT);
			selete_right_flag = false;
		}
	}
	if (key == KEY_5 && media_file_deleting == false)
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

static void LAYOUT_ENTER_FUNC(setting_storage)
{

	setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	setting_cancel_btn_create(NULL);

	setting_main_btn_create(2);

	setting_storage_format_sd_btn_create();
	setting_storage_delete_file_btn_create();
	// disk_info();

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);

	layout_button_callback_register(layout_setting_storage_cb);
}

static void LAYOUT_QUIT_FUNC(setting_storage)
{
	selete_right_flag = false;
	right_obj_flag = false;
	msg_flag = false;
	x_or_v = true;
	delete_msg_obj_flag = 0;
	media_file_deleting = false;
	layout_button_callback_register(NULL);
}

CREATE_LAYOUT(setting_storage);