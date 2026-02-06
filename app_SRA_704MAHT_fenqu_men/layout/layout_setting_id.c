#include "layout_define.h"
#include "wifi_api.h"


#define SETTING_ID_OBJ_ID_1 SETTING_ETC_LANG_ID_DEVICE_ID1
#define SETTING_ID_OBJ_ID_2 SETTING_ETC_LANG_ID_DEVICE_ID2
#define SETTING_ID_OBJ_ID_3 SETTING_ETC_LANG_ID_DEVICE_ID3
#define SETTING_ID_OBJ_ID_4 SETTING_ETC_LANG_ID_DEVICE_ID4

#define SETTING_ID_OBJ_ID_BG1 0x01
#define SETTING_ID_OBJ_ID_BG2 0x02
#define SETTING_ID_OBJ_ID_BG3 0x03
#define SETTING_ID_OBJ_ID_BG4 0x04

extern lv_obj_t *btn_bg_create(int x, int y, int w, int h, int id);

static void setting_id_cancel_btn_up(lv_obj_t *obj)
{
    goto_layout(pLAYOUT(setting_etc));
}

#define OBJ_ID_GET(id) SETTING_ID_OBJ_ID_##id
#define OBJ_IS_ID(obj, id) (OBJ_ID_GET(id) == obj->obj_id)

static void setting_id_btn_up(lv_obj_t *obj)
{
    char id = obj->obj_id - SETTING_ID_OBJ_ID_1;
    if(user_data_get()->etc.deive_id != id)
    {
        user_data_get()->etc.deive_id = id;
        user_data_save();
    }
    

    lv_checkbox_set_checked(obj, true);
    if (OBJ_IS_ID(obj, 1) == false)
    {
        lv_obj_t*obj = lv_obj_get_child_form_id(lv_scr_act(), OBJ_ID_GET(1));
        lv_checkbox_set_checked(obj, false);
    }

    if (OBJ_IS_ID(obj, 2) == false)
    {
        lv_obj_t*obj = lv_obj_get_child_form_id(lv_scr_act(), OBJ_ID_GET(2));
        lv_checkbox_set_checked(obj, false);
    }

    if (OBJ_IS_ID(obj, 3) == false)
    {
        lv_obj_t*obj = lv_obj_get_child_form_id(lv_scr_act(), OBJ_ID_GET(3));
        lv_checkbox_set_checked(obj, false);
    }
    if (OBJ_IS_ID(obj, 4) == false)
    {
        lv_obj_t*obj = lv_obj_get_child_form_id(lv_scr_act(), OBJ_ID_GET(4));
        lv_checkbox_set_checked(obj, false);
    }

   
}
/***
** 日期: 2022-05-07 08:31
** 作者: leo.liu
** 函数作用：时间
** 返回参数说明：
***/
static void setting_id_btn_create(int index, int obj_id)
{
    if(index == 0)
        lv_obj_set_state(btn_bg_create(56, 94 + 96 * index, 912, 96, obj_id), LV_STATE_CHECKED);
    else
        btn_bg_create(56, 94 + 96 * index, 912, 96, obj_id);
    static obj_click_data click_data = obj_click_data_up_create(setting_id_btn_up);
    lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56+30, 94 + 96 * index, 912-30, 96,
                                                lang_str_get(index + SETTING_ID_OBJ_ID_1),
                                                &click_data,
                                                user_data_get()->etc.deive_id == index ? true : false,
                                                2);

    lv_obj_set_id(obj, index + SETTING_ID_OBJ_ID_1);
}


static void obj_bg_display(int flag)
{
    lv_obj_t *bg1 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_ID_OBJ_ID_BG1);
    lv_obj_t *bg2 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_ID_OBJ_ID_BG2);
    lv_obj_t *bg3 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_ID_OBJ_ID_BG3);
    lv_obj_t *bg4 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_ID_OBJ_ID_BG4);

    lv_obj_set_state(bg1, LV_STATE_DEFAULT);
    lv_obj_set_state(bg2, LV_STATE_DEFAULT);
    lv_obj_set_state(bg3, LV_STATE_DEFAULT);
    lv_obj_set_state(bg4, LV_STATE_DEFAULT);

    if(flag == 0)
        lv_obj_set_state(bg1, LV_STATE_CHECKED);
    else if(flag == 1)
        lv_obj_set_state(bg2, LV_STATE_CHECKED);
    else if(flag == 2)
        lv_obj_set_state(bg3, LV_STATE_CHECKED);
    else if(flag == 3)
        lv_obj_set_state(bg4, LV_STATE_CHECKED);
}

static void obj_btn_up(int flag)
{
    lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_ID_OBJ_ID_1);
    lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_ID_OBJ_ID_1+1);
    lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_ID_OBJ_ID_1+2);
    lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_ID_OBJ_ID_1+3);

    if(flag == 0)
    {
        setting_id_btn_up(obj1);
        // lv_obj_set_state(obj1, LV_STATE_CHECKED);
    }
    else if(flag == 1)
    {
        setting_id_btn_up(obj2);
        // lv_obj_set_state(obj2, LV_STATE_CHECKED);
    }
    else if(flag == 2)
    {
        setting_id_btn_up(obj3);
        // lv_obj_set_state(obj3, LV_STATE_CHECKED);
    }
    else if(flag == 3)
    {
        setting_id_btn_up(obj4);
        // lv_obj_set_state(obj4, LV_STATE_CHECKED);
    }
}

static int obj_flag = 0;
static void layout_setting_id_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
        obj_flag--;
        if(obj_flag < 0)
            obj_flag = 3;
        obj_bg_display(obj_flag);
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
        obj_btn_up(obj_flag);
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
        obj_flag++;
        if(obj_flag > 3)
            obj_flag = 0;
        obj_bg_display(obj_flag);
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

static void LAYOUT_ENTER_FUNC(setting_id)
{

    setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
    setting_cancel_btn_create(setting_id_cancel_btn_up);

    setting_id_btn_create(0, SETTING_ID_OBJ_ID_BG1);
    setting_id_btn_create(1, SETTING_ID_OBJ_ID_BG2);
    setting_id_btn_create(2, SETTING_ID_OBJ_ID_BG3);
    setting_id_btn_create(3, SETTING_ID_OBJ_ID_BG4);

    static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);

	layout_button_callback_register(layout_setting_id_cb);
}

static void LAYOUT_QUIT_FUNC(setting_id)
{
    obj_flag = 0;
    layout_button_callback_register(NULL);

    if (strcmp(VERSION_STAGE, "dev") == 0)
    {
        LOG_WHITE("dev 版本 不关闭wifi \n");
        return;
    }


    if(user_data_get()->etc.deive_id != 0)      /* 不是主机时 关闭wifi */
    {
        user_data_get()->wifi_enable = false;
        user_data_save();
        
        wifi_device_close();
        // user_data_get()->display.door1_fmt_records = 0;
        // user_data_get()->display.door2_fmt_records = 0;
        // user_data_get()->display.cctv1_fmt_records = 0;
        // user_data_get()->display.cctv2_fmt_records = 0;
    }
}

CREATE_LAYOUT(setting_id);