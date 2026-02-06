#include "layout_define.h"
#include "tuya/tuya_uuid_and_key.h"
#include <sys/statfs.h>


typedef enum
{
    SYSTEM_INFO_SDCARD_MEMERY = 0x01,
}SYSTEM_INFO_OBJ_INDEX;

static void system_info_back_func(lv_obj_t *obj)
{
    goto_layout(pLAYOUT(setting_etc));

}


/***
** 日期: 2022-05-04 16:15
** 作者: leo.liu
** 函数作用：版本号显示
** 返回参数说明：
***/
static void setting_etc_version_btn_create(void)
{
	static char sub_string[64] = {0};

	sprintf(sub_string, "%s", SYSTEM_VERSION);
	setting_right_btn_base_create(lv_scr_act(), 56, 75*1, 912, 75,  lang_str_get(SETTING_ETC_LANG_ID_VERSION), sub_string, NULL, 0);

                                                  
}

static void system_info_release_date_create(void)
{
    extern char RELEASE_DATE[24];
    // const char *date = "2022/12/5";
    setting_right_btn_base_create(lv_scr_act(), 56, 75*2, 912, 75, lang_str_get(LAN_RELEASE_DATE), RELEASE_DATE, NULL, 0);
}



static void system_info_sdcard_space_create(void)
{
    lv_obj_t *obj = setting_right_btn_base_create(lv_scr_act(), 56, 75*3, 912, 75, lang_str_get(LAN_SD_REMAIN_SPACE), NULL, NULL, 0);

    lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
    lv_label_set_text_fmt(label, "%s", "0.00G/0.00G");
    lv_label_set_align(label, LV_LABEL_ALIGN_RIGHT);
    lv_label_set_long_mode(label, LV_LABEL_LONG_EXPAND);
	lv_obj_align(label, obj, LV_ALIGN_IN_RIGHT_MID, -48, 0);
	lv_obj_set_auto_realign(label, true);

    lv_obj_set_style_local_text_font( label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(20));
    lv_obj_set_style_local_text_color(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));

    /* 获取内存大小 */
    if (media_sdcard_insert_check() == true)
    {
        int free  = 0;
        int total = 0;
        struct statfs diskInfo;

        if (0 != statfs(SD_BASE_PATH, &diskInfo))
        {
            lv_label_set_text_fmt(label, "%s", "0.00G/0.00G");
            return;
        }

        if (diskInfo.f_bsize >= 1024)
        {
            total = (int)((diskInfo.f_bsize / 1024) * diskInfo.f_blocks);
            free  = (int)((diskInfo.f_bsize / 1024) * diskInfo.f_bavail);
        }
        else
        {
            total = (int)((diskInfo.f_blocks / 1024) * diskInfo.f_bsize);
            free  = (int)((diskInfo.f_bavail / 1024) * diskInfo.f_bsize);
        }
        LOG_WHITE("============= sdcard disk: free:%0.2fG/total:%0.2fG =============\n", free / (1024.0*1000), total / (1024.0*1000));

        char buf[20] = {0};
        memset(buf, 0, sizeof(buf));
        sprintf(buf, "%0.2fG/%0.2fG", free / (1024.0*1000),  total / (1024.0*1000));
        lv_label_set_text(label, buf);
    }
    else
    {
        lv_label_set_text_fmt(label, "%s", "0.00G/0.00G");
    }
}


/*************************************************************************
 * @brief  tuya uuid 创建
 * @date   2022-10-24 10:41
 * @author xiaoele
 **************************************************************************/
static void setting_etc_tuya_uuid_creat(void)
{

	char uuid[64] = {0};
	char key[64]  = {0};
	char serial[64] = {0};
	tuya_serial_number_get(serial);
	tuya_uuid_and_key_read(uuid, key);
	// LOG_WHITE("serial:[%s]  uuid:[%s]  key:[%s]\n", serial, uuid, key);

	lv_obj_t *tuya = setting_right_btn_base_create(lv_scr_act(), 56, 75*4, 912, 75, "uuid", NULL, NULL, 0);

	lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_label_set_text_fmt(label, "%s  %s", serial, uuid);
	lv_obj_set_size(label, 400, 56);
	lv_label_set_align(label, LV_LABEL_ALIGN_RIGHT);
	lv_label_set_long_mode(label, LV_LABEL_LONG_EXPAND);
	lv_obj_align(label, tuya, LV_ALIGN_IN_RIGHT_MID, -48, 0);
	lv_obj_set_auto_realign(label, true);
	lv_obj_set_style_local_text_color(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));

	lv_page_glue_obj(tuya, true);
	
}

static void setting_etc_screen_resolution_creat(void)
{
    lv_obj_t *screen = setting_right_btn_base_create(lv_scr_act(), 56, 75*4, 912, 75, lang_str_get(LAYOUT_SCREEN_RESOLUTION_ID), NULL, NULL, 0);

    lv_obj_t *label = lv_label_create(lv_scr_act(), NULL);
	lv_label_set_text_fmt(label, "1024 X 600");
	lv_obj_set_size(label, 400, 56);
	lv_label_set_align(label, LV_LABEL_ALIGN_RIGHT);
	lv_label_set_long_mode(label, LV_LABEL_LONG_EXPAND);
	lv_obj_align(label, screen, LV_ALIGN_IN_RIGHT_MID, -48, 0);
	lv_obj_set_auto_realign(label, true);
	lv_obj_set_style_local_text_color(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_make(0x97, 0x97, 0x97));

	lv_page_glue_obj(screen, true);
}

static void layout_display_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
        goto_layout(pLAYOUT(setting_etc));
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

static void LAYOUT_ENTER_FUNC(system_info)
{
    LOG_WHITE("enter \n");

    setting_head_label_create(lang_str_get(LAN_SYSTEM));
	setting_cancel_btn_create(system_info_back_func);


    
	setting_etc_version_btn_create();
    system_info_release_date_create();
    system_info_sdcard_space_create();
    setting_etc_screen_resolution_creat();
	
    static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_LEFT_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_RIGHT_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_display_cb);
}



static void LAYOUT_QUIT_FUNC(system_info)
{
    layout_button_callback_register(NULL);
    LOG_WHITE("exit \n");
}

CREATE_LAYOUT(system_info);