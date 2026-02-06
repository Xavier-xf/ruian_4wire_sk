#include "layout_define.h"

// #define SETTING_LANGUAGE_OBJ_ID_PARENT 0X10


typedef enum
{
	// SETTING_LANGUAGE_OBJ_ID_1 = LANGUAGE_ID_ENGLISH,
	// SETTING_LANGUAGE_OBJ_ID_2 = LANGUAGE_ID_KOREAN,
	// SETTING_LANGUAGE_OBJ_ID_3 = LANGUAGE_ID_RUSSIA,
	// SETTING_LANGUAGE_OBJ_ID_4 = LANGUAGE_ID_SPAIN,
	// SETTING_LANGUAGE_OBJ_ID_5 = LANGUAGE_ID_CHINESE,
	// SETTING_LANGUAGE_OBJ_ID_6 = LANGUAGE_ID_TURKEY,
	// SETTING_LANGUAGE_OBJ_ID_7 = LANGUAGE_ID_POLAND,
	// SETTING_LANGUAGE_OBJ_ID_8 = LANGUAGE_ID_JIEKE,
	// SETTING_LANGUAGE_OBJ_ID_9 = LANGUAGE_ID_ARABIC,

	SETTING_LANGUAGE_OBJ_ID_1 = LANGUAGE_ID_ENGLISH,
	SETTING_LANGUAGE_OBJ_ID_2 = LANGUAGE_ID_KOREAN,
	SETTING_LANGUAGE_OBJ_ID_3 = LANGUAGE_ID_RUSSIA,
	SETTING_LANGUAGE_OBJ_ID_4 = LANGUAGE_ID_SPAIN,
	SETTING_LANGUAGE_OBJ_ID_5 = LANGUAGE_ID_CHINESE,
	SETTING_LANGUAGE_OBJ_ID_6 = LANGUAGE_ID_POLAND,
	SETTING_LANGUAGE_OBJ_ID_7 = LANGUAGE_ID_ARABIC,
	SETTING_LANGUAGE_OBJ_ID_8 = LANGUAGE_ID_FAYU,
	SETTING_LANGUAGE_OBJ_ID_9 = LANGUAGE_ID_DEYU,
	SETTING_LANGUAGE_OBJ_ID_10 = LANGUAGE_ID_YIDALI,
	SETTING_LANGUAGE_OBJ_ID_11 = LANGUAGE_ID_XIBOLAI,
	SETTING_LANGUAGE_OBJ_ID_12 = LANGUAGE_ID_PUTAOYA,
	SETTING_LANGUAGE_OBJ_ID_13 = LANGUAGE_ID_WUKELAN,
	SETTING_LANGUAGE_OBJ_ID_14 = LANGUAGE_ID_PERSIAN,
	SETTING_LANGUAGE_OBJ_ID_15= LANGUAGE_ID_ROMANIAN,

	SETTING_LAN_PAGE_ID1,
	SETTING_LAN_PAGE_ID2,

	SETTING_LAN_PAGE_BG1,
	SETTING_LAN_PAGE_BG2,
	SETTING_LAN_PAGE_BG3,
	SETTING_LAN_PAGE_BG4,
	SETTING_LAN_PAGE_BG5,
	SETTING_LAN_PAGE_BG6,
	SETTING_LAN_PAGE_BG7,
	SETTING_LAN_PAGE_BG8,
	SETTING_LAN_PAGE_BG9,
	SETTING_LAN_PAGE_BG10,
	SETTING_LAN_PAGE_BG11,
	SETTING_LAN_PAGE_BG12,
	SETTING_LAN_PAGE_BG13,
	SETTING_LAN_PAGE_BG14,
	SETTING_LAN_PAGE_BG15,
	SETTING_LAN_TITLE_ID,

}SETTING_LAN_OBJ_INDEX;

extern lv_obj_t *btn_bg_create(int x, int y, int w, int h, int id);
static void setting_language_cancel_btn_up(lv_obj_t *obj)
{
	goto_layout(pLAYOUT(setting_etc));
}

// static lv_obj_t *setting_language_list_create(int obj_id)
// {
// 	lv_obj_t *obj = lv_obj_create(lv_scr_act(), NULL);
// 	lv_obj_set_pos(obj, 56, 75);//56
// 	lv_obj_set_size(obj, 912, 517);
// 	lv_obj_set_id(obj, obj_id);
// 	// lv_page_set_scrollable_fit4(obj, LV_FIT_NONE, LV_FIT_NONE, LV_FIT_MAX, LV_FIT_MAX);
// 	return obj;
// }



static void setting_language_btn_up(lv_obj_t *obj)
{

	int befor_lan   = user_data_get()->etc.language;	/* 旧语言 */
	int current_lan = obj->obj_id;						/* 新语言 */
	LOG_WHITE("%d, %d\n", befor_lan, current_lan);


	/* 保存到用户数据 */
	user_data_get()->etc.language = current_lan;
	user_data_save();
	language_id_set(current_lan);


	lv_obj_t *page = obj->parent;
	lv_obj_t *befor_slt   = lv_obj_get_child_form_id(page, befor_lan);
	lv_obj_t *current_slt = lv_obj_get_child_form_id(page, current_lan);
	lv_obj_t *title = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_TITLE_ID);

	/* 刷新旧选项 */
	lv_checkbox_set_checked(befor_slt, false);
	lv_checkbox_set_checked(current_slt, true);

	/* 刷新标题 */
	lv_obj_set_style_local_value_str(title, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lang_str_get(LAN_CONFIGURATION));


	

	// goto_layout(pLAYOUT(setting_language));
}

static void setting_language_btn_create(lv_obj_t *parent, int language, int bg_id)
{
	if(language >= 7)
	{
		if(language >= 14)
		{
			printf("======================yyy:%d\n", (language-14));
			btn_bg_create(56, (60 * (language-14)) + 90, 912, 60, bg_id);
		}
		else
		{
			btn_bg_create(56, (60 * (language-7)) + 90, 912, 60, bg_id);
		}
	}
	else
	{
		btn_bg_create(56, (60 * language) + 90, 912, 60, bg_id);
	}

	bool check = user_data_get()->etc.language == language ? true : false;
	static obj_click_data click_data = obj_click_data_up_create(setting_language_btn_up);

	lv_obj_t *obj = NULL;
	if(language >= 7)
	{
		if(language >= 14)
			obj = setting_sub_btn_base_create(parent, 56+30, 60 * (language-14)+90, 912-30, 60,  language_str_get_by_lan(LAN_LANGUAGE, language), &click_data, check, 2);
		else
			obj = setting_sub_btn_base_create(parent, 56+30, 60 * (language-7)+90, 912-30, 60,  language_str_get_by_lan(LAN_LANGUAGE, language), &click_data, check, 2);
	}
	else
	{
		obj = setting_sub_btn_base_create(parent, 56+30, 60 * language+90, 912-30, 60,  language_str_get_by_lan(LAN_LANGUAGE, language), &click_data, check, 2);
	}
	lv_obj_set_id(obj, language);

	// lv_page_glue_obj(obj, true);
}

static void obj_bg_display(int flag)
{
	lv_obj_t *bg1 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG1);
	lv_obj_t *bg2 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG2);
	lv_obj_t *bg3 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG3);
	lv_obj_t *bg4 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG4);
	lv_obj_t *bg5 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG5);
	lv_obj_t *bg6 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG6);
	lv_obj_t *bg7 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG7);
	lv_obj_t *bg8 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG8);
	lv_obj_t *bg9 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG9);
	lv_obj_t *bg10 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG10);
	lv_obj_t *bg11 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG11);
	lv_obj_t *bg12 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG12);
	lv_obj_t *bg13 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG13);
	lv_obj_t *bg14 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG14);
	lv_obj_t *bg15 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG15);

	lv_obj_t *btn1 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_1);
	lv_obj_t *btn2 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_2);
	lv_obj_t *btn3 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_3);
	lv_obj_t *btn4 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_4);
	lv_obj_t *btn5 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_5);
	lv_obj_t *btn6 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_6);
	lv_obj_t *btn7 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_7);
	lv_obj_t *btn8 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_8);
	lv_obj_t *btn9 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_9);
	lv_obj_t *btn10 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_10);
	lv_obj_t *btn11 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_11);
	lv_obj_t *btn12 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_12);
	lv_obj_t *btn13 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_13);
	lv_obj_t *btn14 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_14);
	lv_obj_t *btn15 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_15);

	if(flag == 0)
	{
		lv_obj_set_hidden(btn1, false);
		lv_obj_set_hidden(btn2, false);
		lv_obj_set_hidden(btn3, false);
		lv_obj_set_hidden(btn4, false);
		lv_obj_set_hidden(btn5, false);
		lv_obj_set_hidden(btn6, false);
		lv_obj_set_hidden(btn7, false);
		lv_obj_set_hidden(btn8, true);
		lv_obj_set_hidden(btn9, true);
		lv_obj_set_hidden(btn10, true);
		lv_obj_set_hidden(btn11, true);
		lv_obj_set_hidden(btn12, true);
		lv_obj_set_hidden(btn13, true);
		lv_obj_set_hidden(btn14, true);
		lv_obj_set_hidden(btn15, true);
		lv_obj_set_hidden(bg6, false);
		lv_obj_set_hidden(bg7, false);

		lv_obj_set_state(bg1, LV_STATE_CHECKED);
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
		lv_obj_set_state(bg15, LV_STATE_DEFAULT);
	}
	else if(flag == 1)
	{
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
		lv_obj_set_state(bg2, LV_STATE_CHECKED);
		lv_obj_set_state(bg3, LV_STATE_DEFAULT);
	}
	else if(flag == 2)
	{
		lv_obj_set_state(bg2, LV_STATE_DEFAULT);
		lv_obj_set_state(bg3, LV_STATE_CHECKED);
		lv_obj_set_state(bg4, LV_STATE_DEFAULT);
	}
	else if(flag == 3)
	{
		lv_obj_set_state(bg3, LV_STATE_DEFAULT);
		lv_obj_set_state(bg4, LV_STATE_CHECKED);
		lv_obj_set_state(bg5, LV_STATE_DEFAULT);
	}
	else if(flag == 4)
	{
		lv_obj_set_state(bg4, LV_STATE_DEFAULT);
		lv_obj_set_state(bg5, LV_STATE_CHECKED);
		lv_obj_set_state(bg6, LV_STATE_DEFAULT);
	}
	else if(flag == 5)
	{
		lv_obj_set_state(bg5, LV_STATE_DEFAULT);
		lv_obj_set_state(bg6, LV_STATE_CHECKED);
		lv_obj_set_state(bg7, LV_STATE_DEFAULT);
	}
	else if(flag == 6)
	{
		lv_obj_set_hidden(btn1, false);
		lv_obj_set_hidden(btn2, false);
		lv_obj_set_hidden(btn3, false);
		lv_obj_set_hidden(btn4, false);
		lv_obj_set_hidden(btn5, false);
		lv_obj_set_hidden(btn6, false);
		lv_obj_set_hidden(btn7, false);
		lv_obj_set_hidden(btn8, true);
		lv_obj_set_hidden(btn9, true);
		lv_obj_set_hidden(btn10, true);
		lv_obj_set_hidden(btn11, true);
		lv_obj_set_hidden(btn12, true);
		lv_obj_set_hidden(btn13, true);
		lv_obj_set_hidden(btn14, true);
		lv_obj_set_hidden(bg6, false);
		lv_obj_set_hidden(bg7, false);
		lv_obj_set_state(bg6, LV_STATE_DEFAULT);
		lv_obj_set_state(bg7, LV_STATE_CHECKED);
		lv_obj_set_state(bg8, LV_STATE_DEFAULT);
	}
	else if(flag == 7)
	{
		lv_obj_set_hidden(btn1, true);
		lv_obj_set_hidden(btn2, true);
		lv_obj_set_hidden(btn3, true);
		lv_obj_set_hidden(btn4, true);
		lv_obj_set_hidden(btn5, true);
		lv_obj_set_hidden(btn6, true);
		lv_obj_set_hidden(btn7, true);
		lv_obj_set_hidden(btn8, false);
		lv_obj_set_hidden(btn9, false);
		lv_obj_set_hidden(btn10, false);
		lv_obj_set_hidden(btn11, false);
		lv_obj_set_hidden(btn12, false);
		lv_obj_set_hidden(btn13, false);
		lv_obj_set_hidden(btn14, false);
		lv_obj_set_hidden(bg6, true);
		lv_obj_set_hidden(bg7, true);
		lv_obj_set_state(bg7, LV_STATE_DEFAULT);
		lv_obj_set_state(bg8, LV_STATE_CHECKED);
		lv_obj_set_state(bg9, LV_STATE_DEFAULT);
	}
	else if(flag == 8)
	{
		lv_obj_set_state(bg8, LV_STATE_DEFAULT);
		lv_obj_set_state(bg9, LV_STATE_CHECKED);
		lv_obj_set_state(bg10, LV_STATE_DEFAULT);
	}
	else if(flag == 9)
	{
		lv_obj_set_state(bg9, LV_STATE_DEFAULT);
		lv_obj_set_state(bg10, LV_STATE_CHECKED);
		lv_obj_set_state(bg11, LV_STATE_DEFAULT);
	}
	else if(flag == 10)
	{
		lv_obj_set_state(bg10, LV_STATE_DEFAULT);
		lv_obj_set_state(bg11, LV_STATE_CHECKED);
		lv_obj_set_state(bg12, LV_STATE_DEFAULT);
	}
	else if(flag == 11)
	{
		lv_obj_set_state(bg11, LV_STATE_DEFAULT);
		lv_obj_set_state(bg12, LV_STATE_CHECKED);
		lv_obj_set_state(bg13, LV_STATE_DEFAULT);
	}
	else if(flag == 12)
	{
		lv_obj_set_hidden(btn1, true);
		lv_obj_set_hidden(btn2, true);
		lv_obj_set_hidden(btn3, true);
		lv_obj_set_hidden(btn4, true);
		lv_obj_set_hidden(btn5, true);
		lv_obj_set_hidden(btn6, true);
		lv_obj_set_hidden(btn7, true);
		lv_obj_set_hidden(btn8, false);
		lv_obj_set_hidden(btn9, false);
		lv_obj_set_hidden(btn10, false);
		lv_obj_set_hidden(btn11, false);
		lv_obj_set_hidden(btn12, false);
		lv_obj_set_hidden(btn13, false);
		lv_obj_set_hidden(bg6, true);
		lv_obj_set_hidden(bg7, true);
		lv_obj_set_state(bg12, LV_STATE_DEFAULT);
		lv_obj_set_state(bg13, LV_STATE_CHECKED);
		lv_obj_set_state(bg14, LV_STATE_DEFAULT);
	}
	else if(flag == 13)
	{
		lv_obj_set_hidden(btn1, true);
		lv_obj_set_hidden(btn2, true);
		lv_obj_set_hidden(btn3, true);
		lv_obj_set_hidden(btn4, true);
		lv_obj_set_hidden(btn5, true);
		lv_obj_set_hidden(btn6, true);
		lv_obj_set_hidden(btn7, true);
		lv_obj_set_hidden(btn15, true);
		lv_obj_set_hidden(btn8, false);
		lv_obj_set_hidden(btn9, false);
		lv_obj_set_hidden(btn10, false);
		lv_obj_set_hidden(btn11, false);
		lv_obj_set_hidden(btn12, false);
		lv_obj_set_hidden(btn13, false);
		lv_obj_set_hidden(btn14, false);
		lv_obj_set_hidden(bg6, true);
		lv_obj_set_hidden(bg7, true);
		lv_obj_set_state(bg13, LV_STATE_DEFAULT);
		lv_obj_set_state(bg14, LV_STATE_CHECKED);
		lv_obj_set_state(bg15, LV_STATE_DEFAULT);
	}
	else if(flag == 14)
	{
		lv_obj_set_hidden(btn1, true);
		lv_obj_set_hidden(btn2, true);
		lv_obj_set_hidden(btn3, true);
		lv_obj_set_hidden(btn4, true);
		lv_obj_set_hidden(btn5, true);
		lv_obj_set_hidden(btn6, true);
		lv_obj_set_hidden(btn7, true);
		lv_obj_set_hidden(btn15, false);
		lv_obj_set_hidden(btn8, true);
		lv_obj_set_hidden(btn9, true);
		lv_obj_set_hidden(btn10, true);
		lv_obj_set_hidden(btn11, true);
		lv_obj_set_hidden(btn12, true);
		lv_obj_set_hidden(btn13, true);
		lv_obj_set_hidden(btn14, true);
		lv_obj_set_state(bg14, LV_STATE_DEFAULT);
		lv_obj_set_state(bg15, LV_STATE_CHECKED);
		lv_obj_set_state(bg1, LV_STATE_DEFAULT);
	}
}

static void obj_btn_up(int flag)
{
	lv_obj_t *btn1 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_1);
	lv_obj_t *btn2 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_2);
	lv_obj_t *btn3 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_3);
	lv_obj_t *btn4 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_4);
	lv_obj_t *btn5 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_5);
	lv_obj_t *btn6 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_6);
	lv_obj_t *btn7 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_7);
	lv_obj_t *btn8 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_8);
	lv_obj_t *btn9 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_9);
	lv_obj_t *btn10 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_10);
	lv_obj_t *btn11 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_11);
	lv_obj_t *btn12 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_12);
	lv_obj_t *btn13 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_13);
	lv_obj_t *btn14 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_14);
	lv_obj_t *btn15 = lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_15);

	lv_obj_set_state(btn1, LV_STATE_DEFAULT);
	lv_obj_set_state(btn2, LV_STATE_DEFAULT);
	lv_obj_set_state(btn3, LV_STATE_DEFAULT);
	lv_obj_set_state(btn4, LV_STATE_DEFAULT);
	lv_obj_set_state(btn5, LV_STATE_DEFAULT);
	lv_obj_set_state(btn6, LV_STATE_DEFAULT);
	lv_obj_set_state(btn7, LV_STATE_DEFAULT);
	lv_obj_set_state(btn8, LV_STATE_DEFAULT);
	lv_obj_set_state(btn9, LV_STATE_DEFAULT);
	lv_obj_set_state(btn10, LV_STATE_DEFAULT);
	lv_obj_set_state(btn11, LV_STATE_DEFAULT);
	lv_obj_set_state(btn12, LV_STATE_DEFAULT);
	lv_obj_set_state(btn13, LV_STATE_DEFAULT);
	lv_obj_set_state(btn14, LV_STATE_DEFAULT);
	lv_obj_set_state(btn15, LV_STATE_DEFAULT);

	if(flag == 0)
	{
		lv_obj_set_state(btn1, LV_STATE_CHECKED);
		setting_language_btn_up(btn1);
	}
	else if(flag == 1)
	{
		lv_obj_set_state(btn2, LV_STATE_CHECKED);
		setting_language_btn_up(btn2);
	}
	else if(flag == 2)
	{
		lv_obj_set_state(btn3, LV_STATE_CHECKED);
		setting_language_btn_up(btn3);
	}
	else if(flag == 3)
	{
		lv_obj_set_state(btn4, LV_STATE_CHECKED);
		setting_language_btn_up(btn4);
	}
	else if(flag == 4)
	{
		lv_obj_set_state(btn5, LV_STATE_CHECKED);
		setting_language_btn_up(btn5);
	}
	else if(flag == 5)
	{
		lv_obj_set_state(btn6, LV_STATE_CHECKED);
		setting_language_btn_up(btn6);
	}
	else if(flag == 6)
	{
		lv_obj_set_state(btn7, LV_STATE_CHECKED);
		setting_language_btn_up(btn7);
	}
	else if(flag == 7)
	{
		lv_obj_set_state(btn8, LV_STATE_CHECKED);
		setting_language_btn_up(btn8);
	}
	else if(flag == 8)
	{
		lv_obj_set_state(btn9, LV_STATE_CHECKED);
		setting_language_btn_up(btn9);
	}
	else if(flag == 9)
	{
		lv_obj_set_state(btn10, LV_STATE_CHECKED);
		setting_language_btn_up(btn10);
	}
	else if(flag == 10)
	{
		lv_obj_set_state(btn11, LV_STATE_CHECKED);
		setting_language_btn_up(btn11);
	}
	else if(flag == 11)
	{
		lv_obj_set_state(btn12, LV_STATE_CHECKED);
		setting_language_btn_up(btn12);
	}
	else if(flag == 12)
	{
		lv_obj_set_state(btn13, LV_STATE_CHECKED);
		setting_language_btn_up(btn13);
	}
	else if(flag == 13)
	{
		lv_obj_set_state(btn14, LV_STATE_CHECKED);
		setting_language_btn_up(btn14);
	}
	else if(flag == 14)
	{
		lv_obj_set_state(btn15, LV_STATE_CHECKED);
		setting_language_btn_up(btn15);
	}
}

static int obj_flag = 0;
static void layout_setting_language_cb(unsigned int key)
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
		 	obj_flag = 14;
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
		if(obj_flag > 14)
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

extern bool botton_line_flag;
static void LAYOUT_ENTER_FUNC(setting_language)
{
	botton_line_flag = false;
	lv_obj_t *title = setting_head_label_create(lang_str_get(LAN_CONFIGURATION));
	lv_obj_set_id(title, SETTING_LAN_TITLE_ID);

	setting_cancel_btn_create(setting_language_cancel_btn_up);

	// lv_obj_t *list1 = setting_language_list_create(SETTING_LAN_PAGE_ID1);
	// lv_obj_t *list2 = setting_language_list_create(SETTING_LAN_PAGE_ID2);
	// lv_obj_set_hidden(list2, true);

	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_1, SETTING_LAN_PAGE_BG1);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_2, SETTING_LAN_PAGE_BG2);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_3, SETTING_LAN_PAGE_BG3);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_4, SETTING_LAN_PAGE_BG4);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_5, SETTING_LAN_PAGE_BG5);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_6, SETTING_LAN_PAGE_BG6);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_7, SETTING_LAN_PAGE_BG7);

	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_8, SETTING_LAN_PAGE_BG8);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_9, SETTING_LAN_PAGE_BG9);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_10, SETTING_LAN_PAGE_BG10);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_11, SETTING_LAN_PAGE_BG11);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_12, SETTING_LAN_PAGE_BG12);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_13, SETTING_LAN_PAGE_BG13);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_14, SETTING_LAN_PAGE_BG14);
	setting_language_btn_create(NULL, SETTING_LANGUAGE_OBJ_ID_15, SETTING_LAN_PAGE_BG15);

	
	lv_obj_set_hidden(lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_8), true);
	lv_obj_set_hidden(lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_9), true);
	lv_obj_set_hidden(lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_10), true);
	lv_obj_set_hidden(lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_11), true);
	lv_obj_set_hidden(lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_12), true);
	lv_obj_set_hidden(lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_13), true);
	lv_obj_set_hidden(lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_14), true);
	lv_obj_set_hidden(lv_obj_get_child_form_id(lv_scr_act(), SETTING_LANGUAGE_OBJ_ID_15), true);

	lv_obj_set_state(lv_obj_get_child_form_id(lv_scr_act(), SETTING_LAN_PAGE_BG1), LV_STATE_CHECKED);

	static rom_bin_info up = rom_bin_info_get(ROM_UI_INTERCOM_UP_PNG);
	static rom_bin_info down = rom_bin_info_get(ROM_UI_INTERCOM_CONFIRM_PNG);
	static rom_bin_info right = rom_bin_info_get(ROM_UI_INTERCOM_DOWN_PNG);
	static rom_bin_info back = rom_bin_info_get(ROM_UI_INTERCOM_BACK_PNG);
	static rom_bin_info home = rom_bin_info_get(ROM_UI_INTERCOM_HOME_PNG);
	button_tips_display(&up, &down, &right, &back, &home);

	layout_button_callback_register(layout_setting_language_cb);
}

static void LAYOUT_QUIT_FUNC(setting_language)
{
	botton_line_flag = true;
	obj_flag = 0;
	layout_button_callback_register(NULL);
}

CREATE_LAYOUT(setting_language);