#if 0
#include "layout_define.h"
#include "wifi_api.h"
#include "lvgl/drive/lv_qrcode.h"
#include "tuya_ipc_api.h"


extern char * tuya_qrcode_get();

static void layout_wifi_info_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(wifi_display));
}


/*************************************************************************
 * @brief  显示二维码,使用涂鸦智能APP扫码可进行配网连接
 * @date   2022-10-24 13:39
 * @author xiaoele
**************************************************************************/
static void setting_wifi_info_qrcode_display(lv_task_t *task)
{
	

	

	

	// info = 
	char *info = tuya_qrcode_get();

	if(info != NULL)
	{
		
		static rom_bin_info img = rom_bin_raw_get();
		rom_bin_raw_init(img, video_input_resident_buffer_get(NULL), 240, 240);
		lv_obj_t *qr = lv_qrcode_create(lv_scr_act(), &img, 240, lv_color_hex(0x00), lv_color_hex(0xFFFFFF));
		lv_obj_align(qr, NULL, LV_ALIGN_CENTER, 0, 100);
		lv_obj_set_style_local_outline_opa(qr, LV_CANVAS_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_COVER);
		lv_obj_set_style_local_outline_color(qr, LV_CANVAS_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xFFFFFF));
		lv_obj_set_style_local_outline_width(qr, LV_CANVAS_PART_MAIN, LV_STATE_DEFAULT, 10);
		
		lv_qrcode_update(qr, info, strlen(info));

	}

	
	lv_task_del(task);
}

static void LAYOUT_ENTER_FUNC(wifi_info)
{

	static unsigned char user[64] = {0};
	memset(user, 0, sizeof(user));
	static unsigned char flags[64] = {0};
	memset(flags, 0, sizeof(flags));
	static unsigned char ip[64] = {0};
	memset(ip, 0, sizeof(ip));

	wifi_device_connection_stauts(user, NULL, ip, NULL, flags);
	
	setting_head_label_create((char *)user);
	setting_cancel_btn_create(layout_wifi_info_cancel_btn_up);

	setting_right_btn_base_create(NULL, 48, 75*1, LV_HOR_RES_MAX - 48*2, 72,
				      lang_str_get(LAYOUT_WIFI_LANGUAGE_ID_WIFI_SECURITY),
				      (char *)flags,
				      NULL,
				      0);

	setting_right_btn_base_create(NULL, 48, 75*2, LV_HOR_RES_MAX - 48*2, 72,
				      lang_str_get(LAYOUT_WIFI_LANGUAGE_ID_IP_ADDRES),
				      (char *)ip,
				      NULL,
				      0);

	/******************************* <修改内容> *******************************
	 * 1. @brief  根据网络是否流畅来选择是否加载二维码
	 *    @date   2022-10-24 11:11
	 *    @author xiaoele
	 ***************************************************************************/
	lv_task_t *task = lv_layout_task_create(setting_wifi_info_qrcode_display, 2000, LV_TASK_PRIO_MID, NULL);
	lv_task_ready(task);

	
}

static void LAYOUT_QUIT_FUNC(wifi_info)
{
}

CREATE_LAYOUT(wifi_info);
#endif