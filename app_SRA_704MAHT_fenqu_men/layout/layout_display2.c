#include "layout_define.h"

#define LAYOUT_DISPLAY_OBJ_ID_HEAD_CH 0x01
#define LAYOUT_DISPLAY_ADJUST_CONT_ID 0x02 
#define LAYOUT_DISPLAY_SLIDER_BRIGHT_ID 0x03
#define LAYOUT_DISPLAY_SLIDER_CONTRAST_ID 0x05
#define LAYOUT_DISPLAY_SLIDER_COLOR_ID 0x07

static void layout_monitor_refresh_1(void)
{
    LOG_WHITE("refresh 1\n");
    refresh_area_t area[] = {
        {58, 33, 146, 59},  /* channel */
        {0, 270, LV_HOR_RES_MAX, 330}}; /* 底部的6个大按钮 */

    gui_refresh_area(area, sizeof(area) / sizeof(refresh_area_t));
}

static void layout_monitor_channel_label_display(void)
{
    lv_obj_t *label = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_DISPLAY_OBJ_ID_HEAD_CH);
    MON_CH ch = monitor_channel_get();
    const char *string = lang_str_get(LAN_DOOR1 + ch - 1);
    lv_obj_set_style_local_value_str(label, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, string);
}

static void layout_monitor_channel_label_create(lv_obj_t *parent)
{
    lv_obj_t *obj = lv_obj_create(parent, NULL);
    lv_obj_set_id(obj, LAYOUT_DISPLAY_OBJ_ID_HEAD_CH);
    lv_obj_set_size(obj, 146, 59);
    lv_obj_align(obj, parent, LV_ALIGN_IN_TOP_LEFT, 58, 33);
    lv_obj_set_style_local_bg_opa(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_60);
    lv_obj_set_style_local_bg_color(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x393939));
    lv_obj_set_style_local_radius(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 42);
    lv_obj_set_style_local_value_font(obj, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));

    layout_monitor_channel_label_display();
}

static void layout_monitor_slider_base_create(lv_obj_t *parent, int x, int y, int max, int id, int value, const char *str)
{
	lv_obj_t *slider = lv_slider_create(parent, NULL);
	lv_obj_set_id(slider, id);
	lv_obj_set_size(slider, 480, 22);
	lv_obj_align(slider, parent, LV_ALIGN_IN_TOP_LEFT, x, y);
	lv_slider_set_range(slider, 0, max);
	lv_slider_set_value(slider, value, false);
	lv_obj_set_style_local_bg_opa(slider, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(slider, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0x818181));//0xdeb87b
    lv_obj_set_style_local_bg_opa(slider, LV_SLIDER_PART_BG, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(slider, LV_SLIDER_PART_BG, LV_STATE_DEFAULT, lv_color_hex(0x272727));

    lv_obj_t *left_text = lv_label_create(parent, NULL);
	lv_label_set_long_mode(left_text, LV_LABEL_LONG_CROP);
	lv_label_set_align(left_text, LV_LABEL_ALIGN_CENTER);
    lv_label_set_align(left_text, LV_LABEL_ALIGN_RIGHT);
	lv_obj_set_size(left_text, 168, 35);
	lv_obj_align(left_text, slider, LV_ALIGN_OUT_LEFT_MID, -20, 0);
    lv_label_set_text(left_text, str);
     lv_obj_set_style_local_text_font(left_text, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, FONT_SIZE(31));

	// lv_obj_set_event_cb(slider, layout_monitor_slider_event);

	lv_obj_t *text = lv_label_create(parent, NULL);
	lv_label_set_long_mode(text, LV_LABEL_LONG_CROP);
	lv_label_set_align(text, LV_LABEL_ALIGN_CENTER);
	lv_obj_set_id(text, id + 1);
	lv_obj_set_size(text, 35, 35);
	lv_obj_align(text, slider, LV_ALIGN_OUT_RIGHT_MID, 20, 0);
	lv_label_set_text_fmt(text, "%d", lv_slider_get_value(slider));
}

static void layout_monitor_slider_bright_create(lv_obj_t *parent)
{
	// static rom_bin_info png = rom_bin_info_get(ROM_UI_MONITOR_BRIGHT_PNG);
	layout_monitor_slider_base_create(parent, 318, 45, 20, LAYOUT_DISPLAY_SLIDER_BRIGHT_ID, monitor_display_brightness_vol_get(), lang_str_get(LAN_BRIGHTNESS));

    lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_DISPLAY_ADJUST_CONT_ID);
    lv_obj_t *slider1 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_BRIGHT_ID);
    lv_obj_set_style_local_bg_opa(slider1, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(slider1, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0xdeb87b));
}

static void layout_monitor_slider_contrast_create(lv_obj_t *parent)
{
	// static rom_bin_info png = rom_bin_info_get(ROM_UI_MONITOR_CONTRAST_PNG);
	layout_monitor_slider_base_create(parent, 318, 179, 20, LAYOUT_DISPLAY_SLIDER_CONTRAST_ID, monitor_display_cont_vol_get(), lang_str_get(LAN_CONTRAST));
}

static void layout_monitor_slider_color_create(lv_obj_t *parent)
{
	// static rom_bin_info png = rom_bin_info_get(ROM_UI_MONITOR_COLOR_PNG);
	layout_monitor_slider_base_create(parent, 318, 112, 20, LAYOUT_DISPLAY_SLIDER_COLOR_ID, monitor_display_color_vol_get(),  lang_str_get(LAN_COLOR_SATURATION));
}


static lv_obj_t *layout_monitor_adjust_cont_create(void)
{
	lv_obj_t *cont = lv_cont_create(lv_scr_act(), NULL);
	lv_obj_set_id(cont, LAYOUT_DISPLAY_ADJUST_CONT_ID);
	lv_obj_set_pos(cont, 0, 284);
	lv_obj_set_size(cont, 1024, 330);

	lv_obj_set_style_local_bg_opa(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_OPA_30);
	lv_obj_set_style_local_bg_color(cont, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0xc9c9c9));

	return cont;
}

static void switch_monitor_channel()
{
    char channel = monitor_channel_get();
	if (OWNID != 1)
	{
		channel = monitor_channel_get();
		if (channel == MON_CH_DOOR1)
		{
			intercom_cmd_send(1, CMD_SWITCH_DOOR2);
		}
        else if (channel == MON_CH_DOOR2)
		{
			intercom_cmd_send(1, CMD_SWITCH_CCTV1);
			monitor_channel_set(MON_CH_CCTV1);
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
		}
	}
	else if (OWNID == 1)
	{
		if ((channel == MON_CH_DOOR1))
		{
			monitor_channel_set(MON_CH_DOOR2);
		}
        else if ((channel == MON_CH_DOOR2))
		{
			monitor_channel_set(MON_CH_CCTV1);
		}
		else if ((channel == MON_CH_CCTV1))
		{
			monitor_channel_set(MON_CH_CCTV2);
		}
        else if ((channel == MON_CH_CCTV2))
		{
			monitor_channel_set(MON_CH_DOOR1);
		}
		else
		{
			msg_toast(lang_str_get(OTHER_DEVICE_NOT_FOUND), 2, 0, 0);
			return;
		}
	}
    layout_monitor_channel_label_display();
    monitor_open(true, 0x03);

    lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_DISPLAY_ADJUST_CONT_ID);
    lv_obj_t *slider1 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_BRIGHT_ID);
    lv_obj_t *slider2 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_COLOR_ID);
    lv_obj_t *slider3 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_CONTRAST_ID);
    lv_obj_t *label1 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_BRIGHT_ID+1);
    lv_obj_t *label2 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_COLOR_ID+1);
    lv_obj_t *label3 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_CONTRAST_ID+1);

    channel = monitor_channel_get();
    if ((channel == MON_CH_CCTV1))
    {
        lv_slider_set_value(slider1, user_data_get()->display.cctv1.bright, LV_ANIM_OFF);
        lv_slider_set_value(slider2, user_data_get()->display.cctv1.color, LV_ANIM_OFF);
        lv_slider_set_value(slider3, user_data_get()->display.cctv1.cont, LV_ANIM_OFF);
        lv_label_set_text_fmt(label1, "%d", user_data_get()->display.cctv1.bright);
        lv_label_set_text_fmt(label2, "%d", user_data_get()->display.cctv1.color);
        lv_label_set_text_fmt(label3, "%d", user_data_get()->display.cctv1.cont);
    }
    else if (channel == MON_CH_CCTV2)
    {
        lv_slider_set_value(slider1, user_data_get()->display.cctv2.bright, LV_ANIM_OFF);
        lv_slider_set_value(slider2, user_data_get()->display.cctv2.color, LV_ANIM_OFF);
        lv_slider_set_value(slider3, user_data_get()->display.cctv2.cont, LV_ANIM_OFF);
        lv_label_set_text_fmt(label1, "%d", user_data_get()->display.cctv2.bright);
        lv_label_set_text_fmt(label2, "%d", user_data_get()->display.cctv2.color);
        lv_label_set_text_fmt(label3, "%d", user_data_get()->display.cctv2.cont);
    }
    else if ((channel == MON_CH_DOOR1))
    {
        lv_slider_set_value(slider1, user_data_get()->display.door1.bright, LV_ANIM_OFF);
        lv_slider_set_value(slider2, user_data_get()->display.door1.color, LV_ANIM_OFF);
        lv_slider_set_value(slider3, user_data_get()->display.door1.cont, LV_ANIM_OFF);
        lv_label_set_text_fmt(label1, "%d", user_data_get()->display.door1.bright);
        lv_label_set_text_fmt(label2, "%d", user_data_get()->display.door1.color);
        lv_label_set_text_fmt(label3, "%d", user_data_get()->display.door1.cont);
    }
    else if ((channel == MON_CH_DOOR2))
    {
        lv_slider_set_value(slider1, user_data_get()->display.door2.bright, LV_ANIM_OFF);
        lv_slider_set_value(slider2, user_data_get()->display.door2.color, LV_ANIM_OFF);
        lv_slider_set_value(slider3, user_data_get()->display.door2.cont, LV_ANIM_OFF);
        lv_label_set_text_fmt(label1, "%d", user_data_get()->display.door2.bright);
        lv_label_set_text_fmt(label2, "%d", user_data_get()->display.door2.color);
        lv_label_set_text_fmt(label3, "%d", user_data_get()->display.door2.cont);
    }
}

static void obj_bg_display(int flag)
{
    lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_DISPLAY_ADJUST_CONT_ID);
    lv_obj_t *slider1 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_BRIGHT_ID);
    lv_obj_t *slider2 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_COLOR_ID);
    lv_obj_t *slider3 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_CONTRAST_ID);

    lv_obj_set_style_local_bg_opa(slider1, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(slider1, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0x818181));//0xdeb87b
    lv_obj_set_style_local_bg_opa(slider2, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(slider2, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0x818181));
    lv_obj_set_style_local_bg_opa(slider3, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_100);
	lv_obj_set_style_local_bg_color(slider3, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0x818181));

    if(flag == 0)
    {
        lv_obj_set_style_local_bg_opa(slider1, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_100);
	    lv_obj_set_style_local_bg_color(slider1, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0xdeb87b));
    }
    else if(flag == 1)
    {
        lv_obj_set_style_local_bg_opa(slider2, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_100);
	    lv_obj_set_style_local_bg_color(slider2, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0xdeb87b));
    }
     else if(flag == 2)
    {
        lv_obj_set_style_local_bg_opa(slider3, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, LV_OPA_100);
	    lv_obj_set_style_local_bg_color(slider3, LV_SLIDER_PART_INDIC, LV_STATE_DEFAULT, lv_color_hex(0xdeb87b));
    }
}

static void slider_ann_reduce(int  flag, bool type)//type: true->add, false->reducs
{
    lv_obj_t *cont = lv_obj_get_child_form_id(lv_scr_act(), LAYOUT_DISPLAY_ADJUST_CONT_ID);
    lv_obj_t *slider1 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_BRIGHT_ID);
    lv_obj_t *slider2 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_COLOR_ID);
    lv_obj_t *slider3 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_CONTRAST_ID);
    lv_obj_t *label1 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_BRIGHT_ID+1);
    lv_obj_t *label2 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_COLOR_ID+1);
    lv_obj_t *label3 = lv_obj_get_child_form_id(cont, LAYOUT_DISPLAY_SLIDER_CONTRAST_ID+1);

    // char channel = monitor_channel_get();
    if(flag == 0 && type == true)
    {
        int value = lv_slider_get_value(slider1) + 4;
        if(value > 20)
            value = 20;
        lv_slider_set_value(slider1, value, LV_ANIM_OFF);
        monitor_display_brightness_vol_set(value);
        display_bright_adj(value, INVALID_FORMAT);
        lv_label_set_text_fmt(label1, "%d", value);
    }
    else if(flag == 0 && type == false)
    {
        int value = lv_slider_get_value(slider1) - 4;
        if(value < 0)
            value = 0;
        lv_slider_set_value(slider1, value, LV_ANIM_OFF);
        monitor_display_brightness_vol_set(value);
        display_bright_adj(value, INVALID_FORMAT);
        lv_label_set_text_fmt(label1, "%d", value);
    }

    else if(flag == 1 && type == true)
    {
        int value = lv_slider_get_value(slider2) + 4;
        if(value > 20)
            value = 20;
        lv_slider_set_value(slider2, value, LV_ANIM_OFF);
        monitor_display_color_vol_set(value);
        display_color_adj(value, INVALID_FORMAT);
        lv_label_set_text_fmt(label2, "%d", value);
    }
    else if(flag == 1 && type == false)
    {
        int value = lv_slider_get_value(slider2) - 4;
        if(value < 0)
            value = 0;
        lv_slider_set_value(slider2, value, LV_ANIM_OFF);
        monitor_display_color_vol_set(value);
        display_color_adj(value, INVALID_FORMAT);
        lv_label_set_text_fmt(label2, "%d", value);
    }

    else if(flag == 2 && type == true)
    {
        int value = lv_slider_get_value(slider3) + 4;
        if(value > 20)
            value = 20;
        lv_slider_set_value(slider3, value, LV_ANIM_OFF);
        monitor_display_cont_vol_set(value);
        display_const_adj(value, INVALID_FORMAT);
        lv_label_set_text_fmt(label3, "%d", value);
    }
    else if(flag == 2 && type == false)
    {
        int value = lv_slider_get_value(slider3) - 4;
        if(value < 0)
            value = 0;
        lv_slider_set_value(slider3, value, LV_ANIM_OFF);
        monitor_display_cont_vol_set(value);
        display_const_adj(value, INVALID_FORMAT);
        lv_label_set_text_fmt(label3, "%d", value);
    }
}

static int obj_flag = 0;
static bool slider_flag = false;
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
        if(!slider_flag)
        {
            obj_flag--;
            if(obj_flag < 0)
                obj_flag = 2;
            obj_bg_display(obj_flag);
        }
          else
        {
            slider_ann_reduce(obj_flag, false);
        }
    }
    if (key == KEY_2)
    {
        lv_obj_set_state(obj2, LV_STATE_PRESSED);
        slider_flag = !slider_flag;
    }
    if (key == KEY_3)
    {
        lv_obj_set_state(obj3, LV_STATE_PRESSED);
        if(!slider_flag)
        {
            obj_flag++;
            if(obj_flag > 2)
                obj_flag = 0;
            obj_bg_display(obj_flag);
        }
        else
        {
            slider_ann_reduce(obj_flag, true);
        }
    }
    if (key == KEY_4)
    {
        lv_obj_set_state(obj4, LV_STATE_PRESSED);
        video_display_preview_enable(false); // 防止花屏
		lv_obj_invalidate(lv_scr_act());
		ak_sleep_ms(20);
        switch_monitor_channel();
    }
    if (key == KEY_5)
    {
        lv_obj_set_state(obj5, LV_STATE_PRESSED);
        goto_layout(pLAYOUT(setting_display));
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

static void LAYOUT_ENTER_FUNC(display2)
{
    video_display_preview_enable(true);
    layout_intercom_call_mask_set(0x00);
    layout_monitor_refresh_1();

    lv_obj_t *adjust_cont = layout_monitor_adjust_cont_create();
	layout_monitor_slider_bright_create(adjust_cont);
	layout_monitor_slider_contrast_create(adjust_cont);
	layout_monitor_slider_color_create(adjust_cont);

    layout_monitor_channel_label_create(lv_scr_act());
    monitor_open(true, 0x03);

    static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_LEFT_PNG);
    static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
    static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_RIGHT_PNG);
    static rom_bin_info back = rom_bin_info_get(ROM_UI_MONITOR_SWAP_MONITOR_PNG);
    static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
    button_tips_display(&up, &down, &right, &back, &home);
    layout_button_callback_register(layout_display_cb);
}

static void LAYOUT_QUIT_FUNC(display2)
{
    intercom_cmd_send(CODE_ALL_ID, CMD_DATA_BUSY_NORMAL);
    obj_flag = 0;
    slider_flag = false;
    layout_button_callback_register(NULL);

    fb_gui_layer_rect_fill(0x00, 0, 0, LV_HOR_RES_MAX, LV_VER_RES_MAX);
	screen_force_refresh();

    monitor_close();
    intercom_data_busy_enbale(false);
    video_display_preview_enable(false);
	video_input_skip_frame_count_set(1000);
    monitor_enter_mask_set(MON_ENTER_NONE);
    intercom_cmd_send(CODE_ALL_ID, CMD_DATA_RELEASE);
}

CREATE_LAYOUT(display2);