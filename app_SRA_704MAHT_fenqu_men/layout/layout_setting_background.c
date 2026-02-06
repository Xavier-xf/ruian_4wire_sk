#include "layout_define.h"

#define LAYOUT_SETTING_BACKGROUND_OBJ_ID_ON_BACKGROUND 0x01
#define LAYOUT_SETTING_BACKGROUND_OBJ_ID_BACKGROUND 0x02

#define LAYOUT_SETTING_BACKGROUND_OBJ_ID_BG1 0x03
#define LAYOUT_SETTING_BACKGROUND_OBJ_ID_BG2 0x04

extern lv_obj_t *btn_bg_create(int x, int y, int w, int h, int id);
static void setting_background_cancel_btn_up(lv_obj_t* obj)
{
    goto_layout(pLAYOUT(setting_frame));
}



static void setting_background_off_btn_up(lv_obj_t* obj)
{
    lv_checkbox_set_checked(obj, true);
    obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_BACKGROUND_OBJ_ID_BACKGROUND);
    lv_checkbox_set_checked(obj, false);

    user_data_get()->display.frame_background = false;
    user_data_save();
}
/***
** 日期: 2022-05-06 15:39
** 作者: leo.liu
** 函数作用：创建backgounrd off
** 返回参数说明：
***/

static void setting_background_off_btn_create(void)
{
    lv_obj_set_state(btn_bg_create(56, 75, 912, 72, LAYOUT_SETTING_BACKGROUND_OBJ_ID_BG1), LV_STATE_CHECKED);
    static obj_click_data click_data = obj_click_data_up_create(setting_background_off_btn_up);
    lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56+30, 75, 912-30, 72,
                                                lang_str_get(SETTING_FRAME_LANG_ID_NO_BACKGROUND_IMAGE),
                                                &click_data,
                                                user_data_get()->display.frame_background == 0 ? true : false,
                                                2);
    lv_obj_set_id(obj, LAYOUT_SETTING_BACKGROUND_OBJ_ID_ON_BACKGROUND);
}


static void setting_background_on_btn_up(lv_obj_t* obj)
{
    lv_checkbox_set_checked(obj, true);
    obj = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_BACKGROUND_OBJ_ID_ON_BACKGROUND);
    lv_checkbox_set_checked(obj, false);

    user_data_get()->display.frame_background = true;
    user_data_save();
}
/***
** 日期: 2022-05-06 15:39
** 作者: leo.liu
** 函数作用：创建backgounrd on
** 返回参数说明：
***/

static void setting_background_on_btn_create(void)
{
    btn_bg_create(56, 150, 912, 72, LAYOUT_SETTING_BACKGROUND_OBJ_ID_BG2);
    static obj_click_data click_data = obj_click_data_up_create(setting_background_on_btn_up);
    lv_obj_t *obj = setting_sub_btn_base_create(NULL, 56+30, 150, 912-30, 72,
                                                lang_str_get(SETTING_FRAME_LANG_ID_BASIC_IMAGE),
                                                &click_data,
                                                user_data_get()->display.frame_background,
                                                2);
    lv_obj_set_id(obj, LAYOUT_SETTING_BACKGROUND_OBJ_ID_BACKGROUND);
}


static bool obj_flag = false;
static void layout_setting_background_cb(unsigned int key)
{
	lv_obj_t *obj1 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_1);
	lv_obj_t *obj2 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_2);
	lv_obj_t *obj3 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_3);
	lv_obj_t *obj4 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_4);
	lv_obj_t *obj5 = lv_obj_get_child_form_id(lv_scr_act(), BUTTON_5);

    lv_obj_t *bg1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_BACKGROUND_OBJ_ID_BG1);
    lv_obj_t *bg2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_BACKGROUND_OBJ_ID_BG2);
    lv_obj_t *cb1 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_BACKGROUND_OBJ_ID_ON_BACKGROUND);
    lv_obj_t *cb2 = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_SETTING_BACKGROUND_OBJ_ID_BACKGROUND);
    
	
	if (key == KEY_1)
	{
		lv_obj_set_state(obj1, LV_STATE_PRESSED);
        lv_obj_set_state(bg1, LV_STATE_CHECKED);
        lv_obj_set_state(bg2, LV_STATE_DEFAULT);
        obj_flag = false;
	}
	if (key == KEY_2)
	{
		lv_obj_set_state(obj2, LV_STATE_PRESSED);
        if(obj_flag)
            setting_background_on_btn_up(cb2);
        else
            setting_background_off_btn_up(cb1);
	}
	if (key == KEY_3)
	{
		lv_obj_set_state(obj3, LV_STATE_PRESSED);
        lv_obj_set_state(bg2, LV_STATE_CHECKED);
        lv_obj_set_state(bg1, LV_STATE_DEFAULT);
        obj_flag = true;
	}
	if (key == KEY_4)
	{
		lv_obj_set_state(obj4, LV_STATE_PRESSED);
		goto_layout(pLAYOUT(setting_frame));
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

static void LAYOUT_ENTER_FUNC(setting_background)
{
    LOG_WHITE("enter \n");
    setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
    setting_cancel_btn_create(setting_background_cancel_btn_up);
    
    setting_background_off_btn_create();
    setting_background_on_btn_create();

    static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);
	layout_button_callback_register(layout_setting_background_cb);

}

static void LAYOUT_QUIT_FUNC(setting_background)
{
    obj_flag = false;
    layout_button_callback_register(NULL);
}

CREATE_LAYOUT(setting_background);