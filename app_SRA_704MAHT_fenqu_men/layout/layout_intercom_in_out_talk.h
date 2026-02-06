#ifndef _LAYOUT_INTERCOM_IN_OUT_TALK_H_
#define _LAYOUT_INTERCOM_IN_OUT_TALK_H_

#include "layout_define.h"

/*************************************************************************
 * @brief  intercom in/out/talk 的公共ID资源
 * @date   2022-09-28 14:03
 * @author xiaoele
 **************************************************************************/
typedef enum
{
	INTERCOM_OBJ_ID_HEAD_CONT = 0x01,
	INTERCOM_OBJ_ID_TIMEOUT_LABEL,

	INTERCOM_OBJ_ID_CENTER_ICON_CONT,
	INTERCOM_OBJ_ID_CALLID_LABEL,

	INTERCOM_OUT_OBJ_ID_HANDUP_BTN,
    INTERCOM_TALK_OBJ_ID_HANDUP_BTN,
	INTERCOM_IN_OBJ_ID_HANDUP_BTN,
	INTERCOM_IN_OBJ_ID_ACCEPT_BTN,
} INTERCOM_PUBLIC_OBJ_ID;


void intercom_head_cont_crate(int obj_id, const char *string);
void intercom_center_icon_create(bool talk);
void intercom_call_id_label_create(int obj_id);
void intercom_call_id_label_display(int find_id);
void intercom_obj_hidden(int vol_id, int talk_id, int hand_up, bool en, int cont_id, void (*vol_other_up)(lv_obj_t *obj));
lv_obj_t* intercom_call_volome_btn_create(void);
lv_obj_t* intercom_call_mic_btn_create(void);

#endif 