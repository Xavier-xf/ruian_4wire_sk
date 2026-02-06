#include "layout_define.h"

#include "lvgl/drive/lv_jpg_decode.h"
#include "tuya/tuya_uuid_and_key.h"
#include "media_thumb.h"

/***** 显示时间的文本控件 *****/
typedef enum
{
	/* 日期 */
	LAYOUT_HOME_TIME_1_TEXT_ID = 0x01,
	LAYOUT_HOME_TIME_2_TEXT_ID,
	LAYOUT_HOME_TIME_DOT_ID,
	LAYOUT_HOME_DATE_TEXT_ID,

	/* 按钮上的小图标 */
	LAYOUT_HOME_NEW_OBJ_ID,
	LAYOUT_HOME_BUSY1_OBJ_ID,
	LAYOUT_HOME_BUSY2_OBJ_ID,
	LAYOUT_HOME_BUSY3_OBJ_ID,
	LAYOUT_HOME_BUSY4_OBJ_ID,

	/* 按钮 */
	LAYOUT_HOME_MONITOR_OBJ_ID,
	LAYOUT_HOME_CCTV_OBJ_ID,
	LAYOUT_HOME_INTERCOM_OBJ_ID,
	LAYOUT_HOME_PLAYBACK_OBJ_ID,
	LAYOUT_HOME_GATE_OBJ_ID,
	LAYOUT_HOME_MODE_BTN_ID,

	/* 状态 */
	LAYOUT_HOME_TUYA_LABEL_ID,
	LAYOUT_HOME_NETWORK_ID,
	LAYOUT_HOME_SDCARD_ID,
	LAYOUT_HOME_SECURITY_ICON_ID,
} LAYOUT_HOME_ID;

/*************************************************************************
 * @brief  获取MODE这个按钮的ID,用于TUYA APP 切换状态时,更新这个按钮的显示
 * @date   2022-10-09 08:40
 * @author xiaoele
 **************************************************************************/
int home_mode_btn_id_get(void)
{
	return LAYOUT_HOME_MODE_BTN_ID;
}

/*************************************************************************
 * @brief  状态栏的图标创建通用函数
 * @date   2022-08-25 20:29
 * @author xiaoele
 **************************************************************************/
static lv_obj_t *home_top_statu_icon_create(int x, int y, obj_click_data *click_data, rom_bin_info *image, const char *string, int obj_id)
{
	lv_obj_t *btn = lv_btn_create(lv_scr_act(), NULL);
	if (btn == NULL)
	{
		printf("home btn btn create failed \n");
		return false;
	}

	if (obj_id > 0)
	{
		lv_obj_set_id(btn, obj_id);
	}
	lv_obj_set_size(btn, 22, 26);
	lv_obj_set_pos(btn, x, y);

	lv_obj_set_style_local_bg_opa(btn, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP); // 全透明

	if (image != NULL)
	{
		lv_obj_set_style_local_pattern_image(btn, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, image);
		lv_obj_set_style_local_pattern_align(btn, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	}

	if (string != NULL)
	{
		lv_obj_set_style_local_value_str(btn, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, string);
		lv_obj_set_style_local_value_align(btn, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_IN_BOTTOM_MID);
	}

	if (click_data != NULL)
	{
		obj_click_event_listen(btn, click_data);
	}

	return btn;
}

/*************************************************************************
 * @brief  home页面monitor、cctv等大按钮的创建通用函数
 * @date   2022-08-25 20:29
 * @author xiaoele
 **************************************************************************/
static lv_obj_t *home_btn_base_create(int x, int y, int w, int h, obj_click_data *click_data, rom_bin_info *image, const char *string, int obj_id)
{
	/* 创建容器 */
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	if (cont == NULL)
	{
		printf("button cont create fail...\n");
		return false;
	}
	if (obj_id > 0)
	{
		lv_obj_set_id(cont, obj_id);
	}
	lv_obj_set_pos(cont, x, y - 10);
	lv_obj_set_size(cont, w, h);

	lv_obj_set_style_local_bg_opa(cont, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_70);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x393939));
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_PRESSED, lv_color_hex(0x616161));
	// lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, lv_color_hex(0x808080));

	lv_obj_t *icon = lv_img_create(cont, NULL);
	cont->user_data = icon;

	/* 创建图标 */
	if (image != NULL)
	{
		if (icon == NULL)
		{
			printf("icon creat fail...\n");
			return false;
		}
		lv_obj_set_click(icon, false);
		lv_img_set_src(icon, image);
		lv_obj_align(icon, cont, LV_ALIGN_CENTER, 0, -16);
		lv_obj_set_auto_realign(icon, true);
	}

	/* 创建标签 */
	if (string != NULL)
	{
		lv_obj_set_style_local_value_font(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(20));
		lv_obj_set_style_local_value_str(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string);
		lv_obj_set_style_local_value_ofs_y(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 36);
	}

	/* 回调函数 */
	if (click_data != NULL)
	{
		obj_click_event_listen(cont, click_data);
	}

	return cont;
}

// hlf
static unsigned char *picture_data = NULL;
bool home_bg_display(void)
{
	lv_obj_t *bg_img = lv_obj_create(lv_scr_act(), NULL);
// static rom_bin_info image = rom_bin_info_get(ROM_UI_BACKGROUND_BG1_PNG);
#if HAIWEI_PHOTO
	static rom_bin_info image = rom_bin_info_get(ROM_UI_BACKGROUND_BG1_HAIWEI_PNG);
#else
	static rom_bin_info image = rom_bin_info_get(ROM_UI_BACKGROUND_BG1_PNG);
#endif

	if (bg_img == NULL)
	{
		printf("bg create fail...\n");
		return false;
	}

	lv_obj_set_size(bg_img, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	lv_obj_align(bg_img, NULL, LV_ALIGN_CENTER, 0, 0);

	lv_obj_set_style_local_bg_opa(lv_scr_act(), LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_opa(bg_img, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_pattern_image(bg_img, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &image);
#if 0
	lv_obj_set_style_local_bg_opa(lv_scr_act(), LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_TRANSP);
	lv_obj_set_style_local_pattern_image(lv_scr_act(), LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, NULL);

	if (picture_data != NULL)
	{
		ak_mem_dma_free(picture_data);
		picture_data = NULL;
	}
	if (picture_data == NULL)
	{
		static rom_bin_info bg_img = rom_bin_raw_get();
		picture_data = (unsigned char *)ak_mem_dma_alloc(MODULE_ID_GUI, 1024 * 600 * 4);
		rom_bin_raw_init(bg_img, picture_data, 1024, 600);

		if (lv_jpg_decode_data("/app/app/bg_photo.jpg", &bg_img, 1024, 600))
		{
			printf("image display scuess\n");
		}
		lv_obj_set_style_local_pattern_image(lv_scr_act(), LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &bg_img);

		//获取壁纸解码数据
		// int fd = open("/mnt/tf/decode_img", O_RDWR | O_CREAT);
		// if(fd < 0)
		// {
		// 	printf("open /mnt/tf/decode_img fail\n");
		// }
		// else
		// {
		// 	int i = write(fd, picture_data, bg_img.size);
		// 	printf("====================================write size:%d,bg_img.size:%lu ", i, bg_img.size);
		// 	close(fd);
		// }
	}
#endif

	return true;
}

/***
** 日期: 2022-04-26 09:41
** 作者: leo.liu
** 函数作用：监控按钮被点击
** 返回参数说明：
***/
static void home_monitor_btn_up()
{
	LOG_WHITE("click\n");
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
		open_reach_door1_power();
		goto_layout(pLAYOUT(monitor));
	}
	else
	{
		intercom_cmd_send(1, CMD_DOOR_ENTER);
	}
}

/***
** 日期: 2022-04-26 08:18
** 作者: leo.liu
** 函数作用：主界面监控图标按钮
** 返回参数说明：
***/
static bool home_monitor_btn_display(void)
{
// static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_MONITOR_ICON_PNG);
#if HAIWEI_PHOTO
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_NEW_MONITOR_PNG);
#else
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_MONITOR_ICON_PNG);
#endif
	home_btn_base_create(80, 451, 138, 120, NULL, &image, lang_str_get(LAN_MONITOR), LAYOUT_HOME_MONITOR_OBJ_ID);
	return true;
}

static void home_CCTV_btn_up()
{

	LOG_WHITE("click\n");
	if (intercom_data_busy_get() == true)
	{
		msg_toast(lang_str_get(DEVICE_IS_BUSY), 1, 0, 0);
		return;
	}

	if (OWNID == 1)
	{
		monitor_channel_set(MON_CH_CCTV1);

		intercom_mastar_id_set(OWNID);

		LOG_WHITE("cctv btn up and set intercom to busy...\n");
		intercom_data_busy_enbale(true);
		intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY);
		monitor_enter_mask_set(MON_ENTER_MANUAL_CCTV);
		goto_layout(pLAYOUT(monitor));
	}
	else
	{
		intercom_cmd_send(1, CMD_CCTV_ENTER);
	}
}

/***
** 日期: 2022-04-26 09:42
** 作者: leo.liu
** 函数作用：主界面intercom图标按钮
** 返回参数说明：
***/
static bool home_intercom_btn_display(void)
{
// static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_INTERCON_PNG);
#if HAIWEI_PHOTO
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_NEW_INTERCOM_PNG);
#else
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_INTERCON_PNG);
#endif
	home_btn_base_create(266, 451, 138, 120, NULL, &image, lang_str_get(LAN_INTERCOM), LAYOUT_HOME_CCTV_OBJ_ID);
	return true;
}

/***
**   日期:2022-05-31 14:52:11
**   作者: leo.liu
**   函数作用：防止同时按下进入intercom
**   参数说明:
**
***/
static void home_goto_intercom_task(lv_task_t *task_t)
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

static void home_inter_btn_up()
{

	LOG_WHITE("click\n");
	if (intercom_data_busy_get() == true)
	{
		msg_toast(lang_str_get(DEVICE_IS_BUSY), 1, 0, 0);
		return;
	}
	lv_layout_task_create(home_goto_intercom_task, 100 * (OWNID - 1) + 5, LV_TASK_PRIO_MID, NULL);
}

/***
** 日期: 2022-04-26 09:42
** 作者: leo.liu
** 函数作用：setting图标按钮
** 返回参数说明：
***/
static bool home_setting_btn_display(void)
{
// static rom_bin_info image = rom_bin_info_get(ROM_UI_SMALL_SETTING_PNG);
#if HAIWEI_PHOTO
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_NEW_MENU_PNG);
#else
	static rom_bin_info image = rom_bin_info_get(ROM_UI_SMALL_SETTING_PNG);
#endif
	home_btn_base_create(824, 451, 138, 120, NULL, &image, lang_str_get(LANGUAGE_HOME_SETTING), LAYOUT_HOME_INTERCOM_OBJ_ID);
	return true;
}

static void home_playback_btn_up(lv_obj_t *obj)
{

	LOG_WHITE("click\n");
	layout_playback_parm_init();
	goto_layout(pLAYOUT(playback));
}

/***
** 日期: 2022-04-26 09:42
** 作者: leo.liu
** 函数作用：主界面回放图标按钮
** 返回参数说明：
***/
static bool home_playback_btn_display(void)
{
// static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_MEDIA_ICON_PNG);
#if HAIWEI_PHOTO
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_NEW_PLAYBACK_PNG);
#else
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_MEDIA_ICON_PNG);
#endif
	static obj_click_data click_data = obj_click_data_up_create(home_playback_btn_up);
	home_btn_base_create(452, 451, 138, 120, &click_data, &image, lang_str_get(LAN_PLAYBACK), LAYOUT_HOME_PLAYBACK_OBJ_ID);
	return true;
}

static void home_paly_unlock_media_start_func(int index)
{
	power_amplifier_enable(true);
}

static void home_paly_unlock_media_finish_func(int index)
{
	power_amplifier_enable(false);
}

static bool is_home_lock_open = false;

static void home_gate_close_task(lv_task_t *task)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_GATE_OBJ_ID);
	if (obj == NULL)
	{
		LOG_WHITE("gate not find\n");
	}
	else
	{
		lv_obj_set_state(obj, LV_STATE_DEFAULT);
	}

	is_home_lock_open = false;
	gate_unlock_pin_ctrl(false);
	tuya_api_gate_ctrl_report(false);
	lv_task_del(task);
}

/*************************************************************************
 * @brief  大门按钮点击函数
 * @date   2022-08-26 08:11
 * @author xiaoele
 **************************************************************************/
static void home_gate_btn_up()
{
	LOG_WHITE("click\n");

	// if (obj->state == LV_STATE_CHECKED)
	// {
	// 	return;
	// }

	is_home_lock_open = true;
	gate_unlock_pin_ctrl(true);
	tuya_api_gate_ctrl_report(true);
	ringplay_play_form_index(UNLOCK_MP3, 100, home_paly_unlock_media_start_func, home_paly_unlock_media_finish_func, false, 1);
	// lv_obj_set_state(obj, LV_STATE_CHECKED);

	lv_task_t *task = lv_layout_task_create(home_gate_close_task, user_data_get()->etc.door_1_open_time * 1000, LV_TASK_PRIO_MID, NULL);
	task->clean_lock = 0; /* 防止在开锁后 进入其他界面 导致锁不会关闭的现象出现 */
}

/*************************************************************************
 * @brief  大门按钮
 * @date   2022-08-26 08:11
 * @author xiaoele
 **************************************************************************/
static bool home_gate_btn_display(void)
{
// static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_GATE_ICON_PNG);
#if HAIWEI_PHOTO
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_NEW_GATE_UNLOCK_PNG);
#else
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_GATE_ICON_PNG);
#endif
	lv_obj_t *obj = home_btn_base_create(638, 451, 138, 120, NULL, &image, lang_str_get(LAN_GATE), LAYOUT_HOME_GATE_OBJ_ID);

	if (is_home_lock_open)
	{
		lv_obj_set_state(obj, LV_STATE_CHECKED);
	}

	return true;
}

void home_mode_btn_display(lv_obj_t *obj)
{
	static int home_mode_lan = 0;
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_AT_HOME_PNG);

	uint32_t color = 0xFFFFFF;
	lv_opa_t opa = LV_OPA_100;

	lv_obj_t *icon = lv_obj_get_child(obj, NULL); /* 找子对象 */
	switch (user_data_get()->home_mode)
	{
	case 0:
		LOG_WHITE("at home \n");
		home_mode_lan = LAN_AT_HOME;
		image.offset = ROM_UI_HOME_AT_HOME_PNG;
		image.size = ROM_UI_HOME_AT_HOME_PNG_SIZE;

		opa = LV_OPA_100;
		color = 0x0A84FF;
		break;
	case 1:
		LOG_WHITE("leave home \n");
		home_mode_lan = LAN_LEAVE_HOME;
		image.offset = ROM_UI_HOME_LEAVE_HOME_PNG;
		image.size = ROM_UI_HOME_LEAVE_HOME_PNG_SIZE;

		opa = LV_OPA_50;
		color = 0x404040;
		break;
	case 2:
		LOG_WHITE("dormancy \n");
		home_mode_lan = LAN_DORMANCY;
		image.offset = ROM_UI_HOME_DORMANCY_PNG;
		image.size = ROM_UI_HOME_DORMANCY_PNG_SIZE;

		opa = LV_OPA_100;
		color = 0xB22D00;
		break;
	default:
		break;
	}

	/* 更换图标 */
	if (icon != NULL)
	{
		lv_img_set_src(icon, &image);
	}

	/* 更换文字 */
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(home_mode_lan));
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, opa);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(color));
}

/*************************************************************************
 * @brief  居家模式按钮点击功能
 * @date   2022-08-26 08:10
 * @author xiaoele
 **************************************************************************/
static void home_mode_btn_up()
{
	LOG_WHITE("click\n");
	user_data_get()->home_mode += 1;
	if (user_data_get()->home_mode >= 3)
	{
		user_data_get()->home_mode = 0;
	}
	user_data_save();
	// home_mode_btn_display(obj);
	lv_msg_send_cmd(MSG_EVENT_CMD_TUYA, TUYA_EVENT_CMD_UPDATE_MODE, 0);
}

/*************************************************************************
 * @brief  居家模式
 * @date   2022-08-25 14:54
 * @author xiaoele
 **************************************************************************/
static bool home_mode_btn_create(void)
{
	static rom_bin_info image = rom_bin_info_get(ROM_UI_HOME_AT_HOME_PNG);
	// static obj_click_data click_data = obj_click_data_up_create(home_mode_btn_up);
	lv_obj_t *obj = home_btn_base_create(798, 451, 138, 120, NULL, &image, lang_str_get(LAN_AT_HOME), LAYOUT_HOME_MODE_BTN_ID);
	home_mode_btn_display(obj);

	return true;
}

/***
** 日期: 2022-04-26 09:53
** 作者: leo.liu
** 函数作用：设置按钮点击回调函数
** 返回参数说明：
***/
// static void home_setting_btn_up(lv_obj_t *obj)
// {

// 	LOG_WHITE("click\n");
// 	goto_layout(pLAYOUT(setting_record));
// }

/***
** 日期: 2022-04-26 09:50
** 作者: leo.liu
** 函数作用：主界面设置按钮图标
** 返回参数说明：
***/
// static bool home_setting_btn_display(void)
// {
// 	static rom_bin_info image = rom_bin_info_get(ROM_UI_SMALL_SETTING_PNG);
// 	static obj_click_data click_data = obj_click_data_up_create(home_setting_btn_up);
// 	lv_obj_t *setting = home_top_statu_icon_create(30, 30, &click_data, &image, NULL, 0);
// 	lv_obj_set_ext_click_area(setting, 24, 24, 24, 24);
// 	return true;
// }

/*************************************************************************
 * @brief  根据SD卡的状态显示或隐藏
 * @date   2022-09-05 20:16
 * @author xiaoele
 **************************************************************************/
static void home_sdcard_icon_state_display(void)
{
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_SDCARD_ID);

	if (media_sdcard_insert_check() == false)
	{
		lv_obj_set_state(obj, LV_STATE_CHECKED);
	}
	else
	{
		lv_obj_set_state(obj, LV_STATE_DEFAULT);
	}
}

static void home_sdcard_icon_btn_fun_up(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	goto_layout(pLAYOUT(setting_storage));
}

static bool home_sdcard_icon_display(void)
{
	static obj_click_data click_data = obj_click_data_up_create(home_sdcard_icon_btn_fun_up);
// static rom_bin_info image_on = rom_bin_info_get(ROM_UI_HOME_SDCARD_ON_PNG);
// static rom_bin_info image_off = rom_bin_info_get(ROM_UI_HOME_SDCARD_OFF_PNG);
#if HAIWEI_PHOTO
	static rom_bin_info image_on = rom_bin_info_get(ROM_UI_HOME_NEW_SD_PNG);
	static rom_bin_info image_off = rom_bin_info_get(ROM_UI_HOME_NEW_SD_X_PNG);
#else
	static rom_bin_info image_on = rom_bin_info_get(ROM_UI_HOME_SDCARD_ON_PNG);
	static rom_bin_info image_off = rom_bin_info_get(ROM_UI_HOME_SDCARD_OFF_PNG);
#endif
	lv_obj_t *obj = home_top_statu_icon_create(944, 30, &click_data, &image_on, NULL, LAYOUT_HOME_SDCARD_ID);

	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, &image_off);
	home_sdcard_icon_state_display();
	return true;
}

static void home_security_icon_btn_fun_up(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	security_enter_flag = 0;
	goto_layout(pLAYOUT(security));
}

// static void home_sercurity_icon_display(void)
// {
// 	static obj_click_data click_data = obj_click_data_up_create(home_security_icon_btn_fun_up);
// 	static rom_bin_info image_on = rom_bin_info_get(ROM_UI_HOME_SECURITY_ON_PNG);
// 	static rom_bin_info image_on_line = rom_bin_info_get(ROM_UI_HOME_SECURITY_ONLINE_PNG);
// 	static rom_bin_info image_off_line = rom_bin_info_get(ROM_UI_HOME_SECURITY_OFFLINE_PNG);

// 	lv_obj_t *obj = home_top_statu_icon_create(874, 30, &click_data, &image_on_line, NULL, LAYOUT_HOME_SECURITY_ICON_ID);

// 	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &image_on_line);
// 	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_CHECKED, &image_on);
// 	// lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DISABLED, &image_off_line);

// 	if (OWNID != 1)
// 	{
// 		lv_obj_set_hidden(obj, true);
// 	}

// 	if (user_data_get()->alarm.alarm_1_enable || user_data_get()->alarm.alarm_2_enable)
// 	{
// 		/* sensor 已打开 */
// 		lv_obj_set_state(obj, LV_STATE_CHECKED);
// 	}
// 	else
// 	{
// 		/* sensor 未打开 */
// 		lv_obj_set_state(obj, LV_STATE_DEFAULT);

// 		/* sensor 没有信号 */
// 		if (!sercurity_sensor1_normal_check() && !sercurity_sensor2_normal_check())
// 		{
// 			lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &image_off_line);
// 		}
// 	}
// }

/***
** 日期: 2022-04-26 11:06
** 作者: leo.liu
** 函数作用：创建显示时间的文本
** 返回参数说明：
***/
bool home_time_text_create(lv_obj_t *parent, int x, int y, int w, int h, int hour_id, int min_id, int dot_id)
{
	/***** 创建小时label控件 *****/
	lv_obj_t *label = lv_label_create(parent, NULL);
	if (label == NULL)
	{
		printf("home create time(hour) label failed \n");
		return false;
	}
	/***** 设置ID，定时器需要定时刷新 *****/
	if (hour_id > 0)
	{
		lv_obj_set_id(label, hour_id);
	}

	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);
	/***** 设置控件大小文本信息 *****/
	lv_obj_set_pos(label, x, y);
	lv_obj_set_size(label, (w - 40) / 2, h);
	lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(144));
// lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
#if HAIWEI_PHOTO
	lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xffffff));
#else
	lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
#endif
	lv_label_set_align(label, LV_LABEL_ALIGN_CENTER);

	/***** 创建分钟label控件 *****/
	label = lv_label_create(parent, label);
	if (label == NULL)
	{
		printf("home create time(min) label failed \n");
		return false;
	}
	if (min_id > 0)
	{
		lv_obj_set_id(label, min_id);
	}
	lv_obj_set_x(label, x + w / 2 + 20);

	/***** 创建":"文本控件 *****/
	lv_obj_t *obj = lv_obj_create(parent, NULL);
	if (obj == NULL)
	{
		printf("home create time(:) obj failed \n");
		return false;
	}
	if (dot_id > 0)
	{
		lv_obj_set_id(obj, dot_id);
	}
	lv_obj_set_pos(obj, x + (w - 40) / 2 + 15, y + 40);
	lv_obj_set_size(obj, 10, 70);
	lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(144));
// lv_obj_set_style_local_value_color(obj, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xEDCC8C));
#if HAIWEI_PHOTO
	lv_obj_set_style_local_value_color(obj, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xffffff));
#else
	lv_obj_set_style_local_value_color(obj, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xEDCC8C));
#endif
	static char *dot = ":";
	lv_obj_set_style_local_value_str(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, dot);
	lv_obj_set_style_local_value_align(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_ALIGN_CENTER);
	return true;
}

/***
** 日期: 2022-04-26 11:59
** 作者: leo.liu
** 函数作用：创建显示日期的文本控件
** 返回参数说明：
***/
bool home_date_text_create(lv_obj_t *parent, int x, int y, int w, int h, int obj_id)
{
	lv_obj_t *label = lv_label_create(parent, NULL);
	if (label == NULL)
	{
		printf("home create date label failed \n");
		return false;
	}
	/***** 设置ID，定时器需要定时刷新 *****/
	if (obj_id > 0)
	{
		lv_obj_set_id(label, obj_id);
	}
	lv_label_set_long_mode(label, LV_LABEL_LONG_CROP);

	lv_obj_set_pos(label, x, y);
	lv_obj_set_size(label, w, h);
// lv_obj_align(label, NULL, LV_ALIGN_CENTER, 0, 0);
// lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
#if HAIWEI_PHOTO
	lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xffffff));
#else
	lv_obj_set_style_local_text_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(THEME_COLOR));
#endif
	lv_obj_set_style_local_text_font(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));

	lv_label_set_align(label, LV_LABEL_ALIGN_CENTER);
	return true;
}

/***
** 日期: 2022-05-10 18:00
** 作者: leo.liu
** 函数作用：时间显示
** 返回参数说明：
***/
void home_time_refresh_display(lv_obj_t *parent, struct tm *tm, int hour_id, int min_id, int dot_id, bool blink)
{
	lv_obj_t *label_hour = lv_obj_get_child_form_id(parent, hour_id);
	if (label_hour != NULL)
	{
		lv_label_set_text_fmt(label_hour, "%02d", tm->tm_hour);
	}

	lv_obj_t *label_min = lv_obj_get_child_form_id(parent, min_id);
	if (label_min != NULL)
	{
		lv_label_set_text_fmt(label_min, "%02d", tm->tm_min);
	}

	if (dot_id != 0)
	{
		lv_obj_t *obj = lv_obj_get_child_form_id(parent, dot_id);
		if (obj == NULL)
		{
			return;
		}
		bool state = lv_obj_get_hidden(obj);
		if (blink == true)
		{
			lv_obj_set_hidden(obj, state ? false : true);
		}
		else if (state == true)
		{
			lv_obj_set_hidden(obj, false);
		}
	}
}

/***
** 日期: 2022-05-11 08:07
** 作者: leo.liu
** 函数作用：日期显示
** 返回参数说明：
***/
void home_date_refresh_display(lv_obj_t *parent, struct tm *tm, int date_id)
{
	lv_obj_t *label_date = lv_obj_get_child_form_id(parent, date_id);
	if (label_date == NULL)
	{
		printf("not find child obj date \n");
		return;
	}

	const char *week_str = lang_str_get(HOME_LANG_ID_WEEK_1 + tm->tm_wday - 1);
	const char *mon_str = lang_str_get(HOME_LANG_ID_MONTH_1 + tm->tm_mon - 1);

	LANGUAGE_ID lang = language_id_get();
#if 0
	if (lang == LANGUAGE_ID_ENGLISH)
	{
		// printf("%d %d %d %d\n",tm->tm_wday,tm->tm_mday,tm->tm_mon,tm->tm_year);
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_KOREAN)
	{
		lv_label_set_text_fmt(label_date, "%04d년%d월%d일, %s", tm->tm_year, tm->tm_mon, tm->tm_mday, week_str);
	}
	else if (lang == LANGUAGE_ID_RUSSIA)
	{
		lv_label_set_text_fmt(label_date, "%s, %s, %d,%04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_SPAIN)
	{
		lv_label_set_text_fmt(label_date, "%s, %d-%s-%04d", week_str, tm->tm_mday, mon_str, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_CHINESE)
	{
		lv_label_set_text_fmt(label_date, "%04d年%d月%d日, %s", tm->tm_year, tm->tm_mon, tm->tm_mday, week_str);
	}
	else if (lang == LANGUAGE_ID_TURKEY)
	{
		lv_label_set_text_fmt(label_date, "%d %s %04d, %s", tm->tm_mday, week_str, tm->tm_year, mon_str);
	}
	else if (lang == LANGUAGE_ID_POLAND)
	{
		lv_label_set_text_fmt(label_date, "%s, %d %s %04d", week_str, tm->tm_mday, mon_str, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_JIEKE)
	{
		lv_label_set_text_fmt(label_date, "%s, %d %s %04d", week_str, tm->tm_mday, mon_str, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_ARABIC)
	{
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
#endif
	if (lang == LANGUAGE_ID_ENGLISH)
	{
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_KOREAN)
	{
		lv_label_set_text_fmt(label_date, "%04d년%d월%d일, %s", tm->tm_year, tm->tm_mon, tm->tm_mday, week_str);
	}
	else if (lang == LANGUAGE_ID_RUSSIA)
	{
		lv_label_set_text_fmt(label_date, "%s, %s, %d,%04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_SPAIN)
	{
		lv_label_set_text_fmt(label_date, "%s, %d-%s-%04d", week_str, tm->tm_mday, mon_str, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_CHINESE)
	{
		lv_label_set_text_fmt(label_date, "%04d年%d月%d日, %s", tm->tm_year, tm->tm_mon, tm->tm_mday, week_str);
	}
	else if (lang == LANGUAGE_ID_POLAND)
	{
		lv_label_set_text_fmt(label_date, "%d %s %04d, %s", tm->tm_mday, week_str, tm->tm_year, mon_str);
	}
	else if (lang == LANGUAGE_ID_ARABIC)
	{
		lv_label_set_text_fmt(label_date, "%s, %d %s %04d", week_str, tm->tm_mday, mon_str, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_FAYU)
	{
		lv_label_set_text_fmt(label_date, "%s, %d %s %04d", week_str, tm->tm_mday, mon_str, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_DEYU)
	{
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_YIDALI)
	{
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_XIBOLAI)
	{
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_PUTAOYA)
	{
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_WUKELAN)
	{
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_PERSIAN)
	{
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
	else if (lang == LANGUAGE_ID_ROMANIAN)
	{
		lv_label_set_text_fmt(label_date, "%s, %s %d, %04d", week_str, mon_str, tm->tm_mday, tm->tm_year);
	}
}

/***
** 日期: 2022-04-26 14:26
** 作者: leo.liu
** 函数作用：时间刷新函数
** 返回参数说明：
***/
static void home_date_and_time_refresh_task(lv_task_t *task)
{
	struct tm tm;
	user_time_read(&tm);
	home_time_refresh_display(lv_scr_act(), &tm, LAYOUT_HOME_TIME_1_TEXT_ID, LAYOUT_HOME_TIME_2_TEXT_ID, LAYOUT_HOME_TIME_DOT_ID, true);
	home_date_refresh_display(lv_scr_act(), &tm, LAYOUT_HOME_DATE_TEXT_ID);
}

/***
** 日期: 2022-04-26 10:24
** 作者: leo.liu
** 函数作用：主界面显示时间
** 返回参数说明：
***/
lv_task_t *home_date_display_task = NULL;
static void home_date_and_time_display(void)
{
	struct tm tm;
	user_time_read(&tm);

	home_time_text_create(lv_scr_act(), 325, 133, 374, 176, LAYOUT_HOME_TIME_1_TEXT_ID, LAYOUT_HOME_TIME_2_TEXT_ID, LAYOUT_HOME_TIME_DOT_ID); // 时间
	home_date_text_create(lv_scr_act(), 340, 281, 330, 35, LAYOUT_HOME_DATE_TEXT_ID);														  // 日期

	/***** 一秒钟跑一次 *****/
	home_date_display_task = lv_layout_task_create(home_date_and_time_refresh_task, 1000, LV_TASK_PRIO_MID, NULL);
	home_date_and_time_refresh_task(home_date_display_task);
}

/***
**   日期:2022-05-26 11:48:50
**   作者: leo.liu
**   函数作用：new 图标显示
**   参数说明:
***/
static void home_new_icon_display(void)
{
	int new = 0;
	if (media_sdcard_insert_check() == false)
	{
		media_file_total_get(FILE_TYPE_FLASH_PHOTO, NULL, &new);
	}
	else
	{
		media_file_total_get(FILE_TYPE_VIDEO, NULL, &new);
	}
	lv_obj_t *obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_NEW_OBJ_ID);
	if (obj)
	{
		lv_obj_set_hidden(obj, new ? false : true);
	}
}

/*************************************************************************
 * @brief  检测 新文件 SD卡
 * @date   2022-09-16 14:48
 * @author xiaoele
 **************************************************************************/
static void home_sdcard_state_cb_fun(void)
{
	home_new_icon_display();
	home_sdcard_icon_state_display();
}

static void home_date_btn_up(lv_obj_t *obj)
{

	LOG_WHITE("click\n");
	goto_layout(pLAYOUT(calendar));
}
/***
** 日期: 2022-05-09 16:02
** 作者: leo.liu
** 函数作用：创建点击日期的按钮
** 返回参数说明：
***/
static void home_date_btn_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(obj, 400, 220);
	lv_obj_align(obj, NULL, LV_ALIGN_CENTER, 0, -LV_VER_RES_MAX * 0.15);

	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_0);
	// lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));

	static obj_click_data click_data = obj_click_data_up_create(home_date_btn_up);
	obj_click_event_listen(obj, &click_data);
}

/*************************************************************************
 * @brief  BUSY 图标显示,MONITOR CCTV INTERCOM PLAYBACK按钮启用与禁用
 * @date   2022-09-30 13:35
 * @author xiaoele
 **************************************************************************/
static void home_busy_icon_display(void)
{
	bool busy = false;

	if (intercom_data_busy_get())
	{
		busy = true;
	}

	if (busy == false)
	{
		standby_timer_restart(true);
	}
	else
	{
		standby_timer_close();
	}

	/* busy icon */
	lv_obj_t *monitor_busy = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_BUSY1_OBJ_ID);
	lv_obj_t *cctv_busy = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_BUSY2_OBJ_ID);
	// lv_obj_t *inter_busy = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_BUSY3_OBJ_ID);
	lv_obj_t *playback_busy = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_BUSY4_OBJ_ID);
	lv_obj_set_hidden(playback_busy, busy ? false : true);
	lv_obj_set_hidden(monitor_busy, busy ? false : true);
	lv_obj_set_hidden(cctv_busy, busy ? false : true);
	// lv_obj_set_hidden(inter_busy, busy ? false : true);

	/* btn */
	lv_obj_t *monitor = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_MONITOR_OBJ_ID);
	lv_obj_t *cctv = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_CCTV_OBJ_ID);
	// lv_obj_t *inter = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_INTERCOM_OBJ_ID);
	lv_obj_t *playback = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_PLAYBACK_OBJ_ID);
	lv_obj_set_click(playback, busy ? false : true);
	lv_obj_set_click(monitor, busy ? false : true);
	lv_obj_set_click(cctv, busy ? false : true);
	// lv_obj_set_click(inter, busy ? false : true);
}

/***
**   日期:2022-05-31 14:36:43
**   作者: leo.liu
**   函数作用：busy创建
**   参数说明:
***/
static void home_busy_icon_create(void)
{
	static rom_bin_info img = rom_bin_info_get(ROM_UI_HOME_BUSY_PNG);
	lv_obj_t *monitor = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_MONITOR_OBJ_ID);
	lv_obj_t *cctv = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_CCTV_OBJ_ID);
	// lv_obj_t *intercom = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_INTERCOM_OBJ_ID);
	lv_obj_t *playback = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_PLAYBACK_OBJ_ID);

	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_style_local_pattern_image(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, &img);
	lv_obj_set_click(obj, false);
	lv_obj_set_size(obj, 30, 30);

	lv_obj_set_id(obj, LAYOUT_HOME_BUSY1_OBJ_ID);
	lv_obj_align(obj, monitor, LV_ALIGN_IN_TOP_LEFT, 0, 0);

	obj = lv_obj_create(lv_scr_act(), obj);
	lv_obj_set_id(obj, LAYOUT_HOME_BUSY2_OBJ_ID);
	lv_obj_align(obj, cctv, LV_ALIGN_IN_TOP_LEFT, 0, 0);

	// obj = lv_obj_create(lv_scr_act(), obj);
	// lv_obj_set_id(obj, LAYOUT_HOME_BUSY3_OBJ_ID);
	// lv_obj_align(obj, intercom, LV_ALIGN_IN_TOP_LEFT, 0, 0);

	obj = lv_obj_create(lv_scr_act(), obj);
	lv_obj_set_id(obj, LAYOUT_HOME_BUSY4_OBJ_ID);
	lv_obj_align(obj, playback, LV_ALIGN_IN_TOP_LEFT, 0, 0);
}

/***
**   日期:2022-05-26 11:45:03
**   作者: leo.liu
**   函数作用：创建new图标
**   参数说明:
***/
static void home_new_icon_create(void)
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_id(obj, LAYOUT_HOME_NEW_OBJ_ID);
	lv_obj_set_size(obj, 20, 20);
	lv_obj_align(obj, lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_PLAYBACK_OBJ_ID), LV_ALIGN_IN_TOP_RIGHT, -5, 5);
	lv_obj_set_click(obj, false);

	lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 10);
	lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xDD3D3D));
	home_new_icon_display();
}

/***
**   日期:2022-06-08 09:14:25
**   作者: leo.liu
**   函数作用：tuya文本提示
**   参数说明:
***/
static void home_tuya_lable_create(void)
{
	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_id(label, LAYOUT_HOME_TUYA_LABEL_ID);
	lv_obj_set_style_local_bg_opa(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
	lv_obj_set_style_local_bg_color(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x404040));
	lv_obj_set_style_local_radius(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, 20);
	lv_obj_set_style_local_transform_width(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, 20);
	lv_obj_set_style_local_transform_height(label, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, 8);
	lv_obj_align(label, NULL, LV_ALIGN_IN_TOP_MID, 0, 60);
	lv_obj_set_auto_realign(label, true);
	lv_obj_set_hidden(label, true);
}

static void home_network_icon_display(lv_obj_t *obj)
{
	char *p_state = (char *)obj->user_data;
	if ((*p_state == 0x00) || (user_data_get()->wifi_enable == false))
	{
		lv_obj_set_state(obj, LV_STATE_DEFAULT);
		lv_obj_set_hidden(obj, false);
	}
	else if (*p_state == 0x01)
	{

		lv_obj_set_state(obj, LV_STATE_DISABLED);
	}
	else
	{
		lv_obj_set_state(obj, LV_STATE_CHECKED);
	}

	lv_obj_set_hidden(obj, OWNID == 1 ? false : true);
}

static void home_wifi_icon_btn_fun_up(lv_obj_t *obj)
{
	LOG_WHITE("click\n");
	goto_layout(pLAYOUT(wifi_display));
}

static void home_network_check_task(lv_task_t *task)
{
	lv_obj_t *obj = (lv_obj_t *)task->user_data;

	static char online_state;
	online_state = tuya_api_network_status();

	if (obj->user_data != &online_state)
	{
		obj->user_data = &online_state;
		home_network_icon_display(obj);
	}
}

static void home_mode_imgdisplay()
{
	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(obj, 29, 30);
	lv_obj_align(obj, NULL, LV_ALIGN_IN_TOP_RIGHT, -96, 28);

	// static rom_bin_info image1 = rom_bin_info_get(ROM_UI_HOME_AT_HOME_PNG);
	// static rom_bin_info image2 = rom_bin_info_get(ROM_UI_HOME_LEAVE_HOME_PNG);
	// static rom_bin_info image3 = rom_bin_info_get(ROM_UI_HOME_NIGHT_MODE_PNG);

#if HAIWEI_PHOTO
	static rom_bin_info image1 = rom_bin_info_get(ROM_UI_HOME_NEW_AT_HOME_PNG);
	static rom_bin_info image2 = rom_bin_info_get(ROM_UI_HOME_LEAVE_HOME_PNG);
	static rom_bin_info image3 = rom_bin_info_get(ROM_UI_HOME_NEW_DND_PNG);
#else
	static rom_bin_info image1 = rom_bin_info_get(ROM_UI_HOME_AT_HOME_PNG);
	static rom_bin_info image2 = rom_bin_info_get(ROM_UI_HOME_LEAVE_HOME_PNG);
	static rom_bin_info image3 = rom_bin_info_get(ROM_UI_HOME_NIGHT_MODE_PNG);
#endif

	if (user_data_get()->home_mode == 0)
		lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &image1);
	else if (user_data_get()->home_mode == 1)
		lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &image2);
	else if (user_data_get()->home_mode == 2)
		lv_obj_set_style_local_pattern_image(obj, LV_BTN_PART_MAIN, LV_STATE_DEFAULT, &image3);
}

static void layout_home_button_cb(unsigned int key)
{
	if (key == KEY_1)
	{
		home_monitor_btn_up();
	}
	if (key == KEY_2)
	{
		home_inter_btn_up();
	}
	if (key == KEY_3)
	{
		if (intercom_data_busy_get() == true)
		{
			msg_toast(lang_str_get(DEVICE_IS_BUSY), 1, 0, 0);
			return;
		}
		layout_playback_parm_init();
		goto_layout(pLAYOUT(playback));
	}
	if (key == KEY_4)
	{
		home_gate_btn_up();
		// goto_layout(pLAYOUT(close));
	}
	if (key == KEY_5)
	{
		goto_layout(pLAYOUT(setting_record));
	}
}
static void standby_state_gettask(lv_task_t *task)
{
	standby_timer_restart(true);
	lv_task_del(task);
}

static int busy_countdown = 240; // hlf
extern bool intercom_data_release_receive_event(unsigned int send_id);
static void busy_restart_task(lv_task_t *task)
{
	busy_countdown--;
	// printf("==================busy_countdown:%d\n", busy_countdown);
	lv_obj_t *monitor_busy = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_BUSY1_OBJ_ID);
	lv_obj_t *cctv_busy = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_BUSY2_OBJ_ID);
	lv_obj_t *playback_busy = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_HOME_BUSY4_OBJ_ID);
	if (intercom_data_busy_get() == true)
	{
		standby_timer_restart(true);
		lv_obj_set_hidden(playback_busy, false);
		lv_obj_set_hidden(monitor_busy, false);
		lv_obj_set_hidden(cctv_busy, false);
	}
	else
	{
		lv_obj_set_hidden(playback_busy, true);
		lv_obj_set_hidden(monitor_busy, true);
		lv_obj_set_hidden(cctv_busy, true);
	}
	if (busy_countdown == 0 && intercom_data_busy_get() == true)
	{
		busy_countdown = 240;
		intercom_data_release_receive_event(255);
		intercom_data_busy_enbale(false);
	}
}

static void LAYOUT_ENTER_FUNC(home)
{
	// system("reboot");
	LOG_WHITE("enter home111\n\r");
	if (alarm_trigger_check() == true)
	{
		return;
	}

	extern int setting_modules_flag;
	setting_modules_flag = 0; // 复位设置界面模块选择标志
	home_bg_display();		  /* 背景 */
	home_mode_imgdisplay();
	/* 底部的大图标 */
	home_monitor_btn_display();
	home_intercom_btn_display();
	home_setting_btn_display(); // setting
	home_playback_btn_display();
	home_gate_btn_display();
	// home_mode_btn_create();
	/* 顶部状态栏的小图标 */
	// home_setting_btn_display();	   /* 设置按钮 */
	// home_sercurity_icon_display(); /* 安防 */
	home_sdcard_icon_display(); /* SD卡 */
	home_date_and_time_display();
	home_date_btn_create();
	home_new_icon_create(); /*  */
	home_busy_icon_create();
	home_busy_icon_display();
	home_tuya_lable_create();
	layout_sd_state_callback_register(home_sdcard_state_cb_fun); /* 新媒体文件检测 */
	/* tuya忙碌检测 */
	// if (tuya_uid_auto_burn_state_get() > 0)
	// {
	// 	char buf[64] = {0};
	// 	sprintf(buf, "Automatic burning uuid succeeded [%d]", tuya_uid_auto_burn_state_get());
	// 	msg_toast(buf, 0, 50, 0);
	// 	LOG_WHITE("%s\n", buf);

	// 	tuya_uid_auto_burn_state_set(0);
	// }
	// 监控无图像退出时，延迟2s重新待机计时
	busy_countdown = 240;
	lv_layout_task_create(standby_state_gettask, 2000, LV_TASK_PRIO_LOWEST, NULL);
	lv_layout_task_create(busy_restart_task, 500, LV_TASK_PRIO_MID, NULL);

	layout_button_callback_register(layout_home_button_cb);
}

static void LAYOUT_QUIT_FUNC(home)
{
	busy_countdown = 240;
	tuya_api_network_detect_enable(false);
	layout_sd_state_callback_register(NULL);
	layout_button_callback_register(NULL);

	if (picture_data != NULL)
	{
		ak_mem_dma_free(picture_data);
		picture_data = NULL;
	}
	lv_obj_set_style_local_pattern_image(lv_scr_act(), LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, NULL);
	lv_obj_set_style_local_bg_color(lv_scr_act(), LV_BTN_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
	lv_obj_set_style_local_bg_opa(lv_scr_act(), LV_BTN_PART_MAIN, LV_STATE_DEFAULT, 255);
}

CREATE_LAYOUT(home);